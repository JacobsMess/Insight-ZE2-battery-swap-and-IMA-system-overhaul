"""Apply a calibration patch set to a stock RWD and write a flashable RWD.

Every patch states the stock values it expects. Nothing is written unless all
of them match, every address is inside the calibration area, and the rebuilt
file decrypts back to exactly the patched image.

    python patch_rwd.py patches/motor-first-stage1.json 37805-RBJ-3150-M1.RWD out.RWD

Any other 1 MB J-series version (J510..J680, 3050/3060) is patched by relocation:
each patch is found in the target by its surrounding bytes in a reference RWD the
set was written for, and patches that sit together must move by the same offset.

    python patch_rwd.py --ref 37805-RBJ-3150-M1.RWD patches/canary.json 37805-RBJ-J540-M1.RWD out.RWD
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

import honda_rwd

CAL_START = 0x9000           # keeps patches clear of the header block and the 0x8400 balance byte
CAL_END = 0x20000            # calibration lives below this in every RBJ PCM image
CONTEXT = (64, 32, 16, 8, 4)  # bytes each side of a patch tried when relocating, widest first
CLUSTER_GAP = 0x200          # patches closer than this in the reference must share one offset


def _ref_window(ref: honda_rwd.Rwd, addr: int, n: int, m: int) -> bytes:
    o = addr - ref.start
    return ref.image[o - m:o + 2 * n + m]


def relocate(ref: honda_rwd.Rwd, target: honda_rwd.Rwd, spec: dict) -> tuple[dict, list[str]]:
    """Return `spec` with addresses moved from `ref`'s layout to `target`'s."""
    if ref.accepted_ids[-1] not in spec["base_ids"]:
        raise ValueError(f"reference is {ref.accepted_ids[-1]}, patch set is for {spec['base_ids']}")
    if (target.start, len(target.image)) != (ref.start, len(ref.image)) or target.module != ref.module:
        raise ValueError(f"{target.accepted_ids[-1]} is not the same PCM family as the reference "
                         f"(image {target.start:#x}+{len(target.image):#x}); relocation refused")
    found = []
    for p in spec["patches"]:
        addr, n = int(p["addr"], 16), len(p["old"])
        for m in CONTEXT:
            win = _ref_window(ref, addr, n, m)
            i = target.image.find(win)
            if i >= 0 and target.image.find(win, i + 1) < 0:
                found.append((addr, i + m + target.start, m))
                break
        else:
            raise ValueError(f"{p['name']}: no unique match for {addr:#x} with >= {CONTEXT[-1]} bytes "
                             f"of matching context; this version's table differs, relocation refused")
    order = sorted(range(len(found)), key=lambda k: found[k][0])
    for a, b in zip(order, order[1:]):
        (ra, ta, _), (rb, tb, _) = found[a], found[b]
        if rb - ra < CLUSTER_GAP and tb - rb != ta - ra:
            raise ValueError(f"patches at {ra:#x} and {rb:#x} moved by different offsets "
                             f"({ta - ra:+#x} vs {tb - rb:+#x}); relocation refused")
    out = dict(spec, base_ids=[target.accepted_ids[-1]], patches=[])
    report = []
    for p, (ra, ta, m) in zip(spec["patches"], found):
        out["patches"].append(dict(p, addr=f"{ta:#X}".replace("0X", "0x")))
        report.append(f"relocated {p['name']}: {ra:#07x} -> {ta:#07x} ({ta - ra:+#x}, context +/-{m} B)")
    return out, report


def apply(rwd: honda_rwd.Rwd, spec: dict) -> tuple[bytearray, list[str]]:
    base = rwd.accepted_ids[-1]
    if base not in spec["base_ids"]:
        raise ValueError(f"patch set is for {spec['base_ids']}, RWD is {base}")
    img = bytearray(rwd.image)
    report = []
    for p in spec["patches"]:
        addr = int(p["addr"], 16)
        old, new = p["old"], p["new"]
        if len(old) != len(new):
            raise ValueError(f"{p['name']}: old/new length differ")
        end = addr + 2 * len(old)
        if not (CAL_START <= addr and end <= CAL_END):
            raise ValueError(f"{p['name']}: {addr:#x} outside calibration area")
        o = addr - rwd.start
        cur = list(struct.unpack(f">{len(old)}h", img[o:end - rwd.start]))
        if cur != old:
            raise ValueError(f"{p['name']} @ {addr:#x}: expected {old}, image has {cur}")
        if any(not -32768 <= v <= 32767 for v in new):
            raise ValueError(f"{p['name']}: value out of s16 range")
        img[o:end - rwd.start] = struct.pack(f">{len(new)}h", *new)
        report.append(f"{addr:#07x} {p['name']}: {old} -> {new}")
    honda_rwd.balance(img, rwd.start)
    report.append(f"balance byte {honda_rwd.BALANCE_ADDR:#x}: "
                  f"{rwd.image[honda_rwd.BALANCE_ADDR - rwd.start]:#04x} -> "
                  f"{img[honda_rwd.BALANCE_ADDR - rwd.start]:#04x}")
    return img, report


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--ref", help="stock RWD the patch set was written for; needed when RWD is another version")
    ap.add_argument("patch"); ap.add_argument("rwd"); ap.add_argument("out")
    a = ap.parse_args(argv)
    spec = json.loads(Path(a.patch).read_text())
    src = honda_rwd.load(a.rwd)
    moved = []
    if src.accepted_ids[-1] not in spec["base_ids"]:
        if not a.ref:
            raise SystemExit(f"{src.accepted_ids[-1]} is not in {spec['base_ids']}; "
                             f"pass --ref with one of those stock RWDs to relocate")
        spec, moved = relocate(honda_rwd.load(a.ref), src, spec)
    try:
        report = moved + write(src, spec, a.out)
    except RuntimeError as e:
        raise SystemExit(str(e))
    print("\n".join(report))
    return 0


def write(src: honda_rwd.Rwd, spec: dict, out_path: str | Path) -> list[str]:
    """Apply `spec` to `src` (exact stock-value match), rebuild, write `out_path` and verify by re-decrypting."""
    out_path = Path(out_path)
    img, report = apply(src, spec)
    out_path.write_bytes(honda_rwd.build(src, bytes(img)))
    check = honda_rwd.load(out_path)                  # round trip: must decrypt to what we meant
    if check.image != bytes(img) or check.headers != src.headers:
        out_path.unlink()
        raise RuntimeError("round-trip verification failed; output removed")
    changed = sum(x != y for x, y in zip(src.image, img))
    return report + [f"{changed} bytes changed; wrote {out_path}; verified by re-decrypting"]


if __name__ == "__main__":
    sys.exit(main())
