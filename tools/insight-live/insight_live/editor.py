"""Calibration editor back end: edit the catalog tables of a stock PCM RWD, diff against stock, undo/redo, and
export a flashable RWD.

Every export goes through tools/pcm-flash/patch_rwd.py: the edits become a patch set whose "old" values are the
stock file's own bytes, patch_rwd.apply refuses anything that doesn't match exactly or falls outside the
calibration area, the 0x8400 balance byte is recomputed, and the rebuilt RWD is re-decrypted and compared before
it's kept. The patch set is saved next to the RWD, so it can be reviewed, re-loaded or relocated onto another
version with `patch_rwd.py --ref`.

Nothing here talks to a car. Flashing is done with HondaReflashTool (docs/pcm-flash-guide.md).
"""
from __future__ import annotations

import hashlib
import json
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

from . import calib

PCM_FLASH = Path(__file__).resolve().parents[2] / "pcm-flash"
if str(PCM_FLASH) not in sys.path:
    sys.path.insert(0, str(PCM_FLASH))
import honda_rwd  # noqa: E402
import patch_rwd  # noqa: E402

AXES = ("x", "y", "z")


@dataclass
class Change:
    table: str
    cell: str
    stock: float
    new: float
    unit: str


class Session:
    """One stock RWD open for editing. `ref` (3150/3160) is needed for any other J-series version."""

    def __init__(self, path: str | Path, ref: str | Path | None = None):
        self.path = Path(path)
        self.rwd = honda_rwd.load(self.path)
        self.stock = calib.Image(self.path.name, self.rwd.start, self.rwd.image, self.rwd.accepted_ids)
        self.cur = bytearray(self.rwd.image)
        self.image = calib.Image(self.path.name, self.rwd.start, self.cur, self.rwd.accepted_ids)
        self.ref_path = Path(ref) if ref else None
        ref_img = calib.load_rwd(ref) if ref else None
        self.entries = calib.resolve(self.stock, ref_img)     # (entry at this version's address | None, why)
        self._undo: list[list[tuple[int, bytes, bytes]]] = []
        self._redo: list[list[tuple[int, bytes, bytes]]] = []

    # ---- reading ----
    @property
    def version(self) -> str:
        return self.rwd.accepted_ids[-1]

    def available(self, i: int) -> bool:
        return self.entries[i][0] is not None

    def table(self, i: int) -> calib.Table:
        e, why = self.entries[i]
        if e is None:
            raise ValueError(why)
        return calib.read(self.image, e)

    def stock_table(self, i: int) -> calib.Table:
        e, why = self.entries[i]
        if e is None:
            raise ValueError(why)
        return calib.read(self.stock, e)

    # ---- editing ----
    def _cell(self, t: calib.Table, axis: str, r: int, c: int) -> tuple[int, int, str]:
        """(address, element type, scale key) of one cell."""
        e = t.entry
        if axis not in t.arrays:
            raise ValueError(f"{e.name} has no {axis} axis")
        a = t.arrays[axis]
        if axis == "z":
            n1 = len(t.x) if e.kind == "2d" else a.n
            k = r * n1 + c
            key = e.z
        else:
            k = c if axis == "x" else r
            key = e.x if axis == "x" else e.y
        if not 0 <= k < a.n:
            raise IndexError(f"cell {axis}[{r},{c}] outside {e.name}")
        return a.addr + k * calib.type_size(a.t), a.t, key

    def set(self, i: int, axis: str, r: int, c: int, value: float) -> None:
        """Set one cell (display units). Axes must stay strictly in the same order as stock."""
        t = self.table(i)
        addr, typ, key = self._cell(t, axis, r, c)
        if not patch_rwd.CAL_START <= addr < patch_rwd.CAL_END:
            raise ValueError(f"0x{addr:X} is outside the calibration area")
        raw = calib.to_raw(value, key, typ)
        fmt = calib._TYPES[typ]
        new = struct.pack(fmt, raw)
        o = addr - self.rwd.start
        old = bytes(self.cur[o:o + len(new)])
        if old == new:
            return
        self.cur[o:o + len(new)] = new
        if axis != "z":
            err = self._axis_order(i, axis)
            if err:
                self.cur[o:o + len(new)] = old
                raise ValueError(err)
        self._undo.append([(addr, old, new)])
        self._redo.clear()

    def _axis_order(self, i: int, axis: str) -> str:
        now, was = self.table(i), self.stock_table(i)
        a, b = (now.x, was.x) if axis == "x" else (now.y, was.y)
        sign = 1 if b[-1] >= b[0] else -1
        if any(sign * (q - p) <= 0 for p, q in zip(a, a[1:])):
            return "axis values must stay strictly " + ("increasing" if sign > 0 else "decreasing")
        return ""

    def undo(self) -> bool:
        return self._step(self._undo, self._redo, 1)

    def redo(self) -> bool:
        return self._step(self._redo, self._undo, 2)

    def _step(self, src: list, dst: list, which: int) -> bool:
        if not src:
            return False
        group = src.pop()
        for addr, old, new in (reversed(group) if which == 1 else group):
            o = addr - self.rwd.start
            self.cur[o:o + len(old)] = old if which == 1 else new
        dst.append(group)
        return True

    def revert_all(self) -> None:
        group = []
        for a, b in self._changed_words():
            o = a - self.rwd.start
            group.append((a, bytes(self.cur[o:o + 2]), bytes(self.rwd.image[o:o + 2])))
            self.cur[o:o + 2] = self.rwd.image[o:o + 2]
        if group:
            self._undo.append(group)
            self._redo.clear()

    # ---- patch sets ----
    def load_patch(self, spec: dict, ref: str | Path | None = None) -> list[str]:
        """Apply a patch_rwd JSON set on top of the current edits, as one undo step.

        The set's "old" values must match the current image exactly (so presets apply to stock or to cells you
        haven't touched). Other versions are relocated with `ref`, the stock RWD the set was written for.
        """
        report = []
        if self.version not in spec["base_ids"]:
            r = ref or self.ref_path
            if not r:
                raise ValueError(f"patch set is for {spec['base_ids']}; give the stock RWD it was written for")
            spec, report = patch_rwd.relocate(honda_rwd.load(r), self.rwd, spec)
        group = []
        for p in spec["patches"]:
            addr = int(p["addr"], 16)
            n = len(p["old"])
            if not (patch_rwd.CAL_START <= addr and addr + 2 * n <= patch_rwd.CAL_END):
                raise ValueError(f"{p['name']}: 0x{addr:X} outside calibration area")
            o = addr - self.rwd.start
            cur = list(struct.unpack(f">{n}h", self.cur[o:o + 2 * n]))
            if cur != p["old"]:
                raise ValueError(f"{p['name']} @ 0x{addr:X}: expected {p['old']}, current image has {cur}")
            group.append((addr, bytes(self.cur[o:o + 2 * n]), struct.pack(f">{n}h", *p["new"])))
        for addr, _, new in group:
            o = addr - self.rwd.start
            self.cur[o:o + len(new)] = new
        if group:
            self._undo.append(group)
            self._redo.clear()
        return report + [f"applied {len(group)} patches"]

    def _changed_words(self) -> list[tuple[int, int]]:
        """(address, stock s16) of every changed aligned word."""
        out, seen = [], set()
        for o, (a, b) in enumerate(zip(self.rwd.image, self.cur)):
            if a != b and (o & ~1) not in seen:
                seen.add(o & ~1)
                out.append((self.rwd.start + (o & ~1), struct.unpack_from(">h", self.rwd.image, o & ~1)[0]))
        return out

    def _owner(self, addr: int) -> str:
        if not hasattr(self, "_owners"):
            self._owners = []
            for (e, _), base in zip(self.entries, calib.CATALOG):
                if e is not None:
                    for k, a in calib.read(self.stock, e).arrays.items():
                        what = {"x": "x axis", "y": "y axis", "z": "values"}[k]
                        self._owners.append((a.addr, a.addr + a.n * calib.type_size(a.t), f"{base.name} ({what})"))
        for lo, hi, name in self._owners:
            if lo <= addr < hi:
                return name
        return f"word 0x{addr:X}"

    def patch_spec(self, description: str = "") -> dict:
        """The edits as a patch_rwd set: contiguous changed words, old = this stock file's values."""
        words = self._changed_words()
        patches, run = [], []
        for addr, old in words + [(None, None)]:
            if run and (addr is None or addr != run[-1][0] + 2 or self._owner(addr) != self._owner(run[0][0])):
                a0 = run[0][0]
                o = a0 - self.rwd.start
                n = len(run)
                patches.append({"name": self._owner(a0), "addr": f"0x{a0:X}", "old": [w for _, w in run],
                                "new": list(struct.unpack(f">{n}h", self.cur[o:o + 2 * n]))})
                run = []
            if addr is not None:
                run.append((addr, old))
        return {"description": description or f"Edited in Insight Live from {self.path.name}",
                "base_ids": [self.version], "patches": patches}

    def changes(self) -> list[Change]:
        """Every cell that differs from stock, in display units."""
        out = []
        for i, (e, _) in enumerate(self.entries):
            if e is None:
                continue
            now, was = self.table(i), self.stock_table(i)
            u = calib.unit
            for c, (p, q) in enumerate(zip(was.x, now.x)):
                if p != q:
                    out.append(Change(e.name, f"x axis [{c}]", p, q, u(e.x)))
            for r, (p, q) in enumerate(zip(was.y, now.y)):
                if p != q:
                    out.append(Change(e.name, f"y axis [{r}]", p, q, u(e.y)))
            for r, (rp, rq) in enumerate(zip(was.z, now.z)):
                for c, (p, q) in enumerate(zip(rp, rq)):
                    if p != q:
                        where = (f"{was.y[r]:g} {u(e.y)}, " if was.y else "") + \
                                (was.x_labels[c] + (f" {u(e.x)}" if e.kind != "words" else ""))
                        out.append(Change(e.name, where, p, q, u(e.z)))
        return out

    def warnings(self) -> list[str]:
        """Plain-language flags for edits that need more than the stock MCM."""
        out = []
        for i, (e, _) in enumerate(self.entries):
            if e is None or e.group != "Assist / regen limits" or e.z == "gain":
                continue
            now, was = self.table(i), self.stock_table(i)
            hi_now = max(abs(v) for r in now.z for v in r)
            hi_was = max(abs(v) for r in was.z for v in r)
            if hi_now > hi_was:
                out.append(f"{e.name}: {hi_now:g} {calib.unit(e.z)} is above stock {hi_was:g}. The stock MCM "
                           "won't deliver it; only use this with Open-sight reporting the higher limits (stage 2).")
        return out

    # ---- export ----
    def export(self, out: str | Path, description: str = "") -> list[str]:
        """Write the patched RWD (+ .json patch set). Refuses no-op exports and overwriting the stock file."""
        out = Path(out)
        if out.resolve() == self.path.resolve():
            raise ValueError("refusing to overwrite the stock RWD; choose a new file name")
        spec = self.patch_spec(description)
        if not spec["patches"]:
            raise ValueError("no changes from stock; flash the stock RWD itself instead")
        report = patch_rwd.write(self.rwd, spec, out)
        out.with_suffix(".json").write_text(json.dumps(spec, indent=1) + "\n")
        built = honda_rwd.load(out)
        report.append(f"patch set {out.with_suffix('.json').name}; image sha256 "
                      f"{hashlib.sha256(built.image).hexdigest()}")
        return report
