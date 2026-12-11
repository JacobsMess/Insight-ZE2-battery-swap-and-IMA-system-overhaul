"""Calibration viewer back end: read a Honda PCM RWD (read-only) and lay out the tables found in the firmware analysis.

Addresses and meanings come from analysis/firmware-j-series (pcm-maps.md, ima-control-overview.md, ev-full.md);
they hold for 37805-RBJ 3090/3150/3160, which share code. Lookup descriptors (pcm-maps.md section 1):
  1D: b0 = n, b1 = type, @4 = x pointer, @8 = y pointer
  2D: b0 = n1, b1 = t1, b2 = n2, b3 = t2, b4 = data type, @8 = x1, @12 = x2, @16 = data, row-major data[i2*n1+i1]
  types: 0x66 s16, 0x02 u16, 0x65 s8, 0x01 u8. Big-endian (SH-2).
Nothing here writes a file or talks to a car.
"""
from __future__ import annotations

import gzip
import itertools
import struct
from dataclasses import dataclass
from pathlib import Path

_OPS = {"^": lambda a, b: a ^ b, "+": lambda a, b: a + b, "-": lambda a, b: a - b}
_TYPES = {0x66: ">h", 0x02: ">H", 0x65: ">b", 0x01: ">B"}


@dataclass
class Image:
    name: str
    start: int
    data: bytes
    accepted: list[str]

    def _o(self, addr: int, n: int = 1) -> int:
        o = addr - self.start
        if o < 0 or o + n > len(self.data):
            raise ValueError(f"0x{addr:X} is outside this image")
        return o

    def u8(self, a: int) -> int:
        return self.data[self._o(a)]

    def u32(self, a: int) -> int:
        return struct.unpack_from(">I", self.data, self._o(a, 4))[0]

    def array(self, a: int, n: int, t: int) -> list[int]:
        fmt = _TYPES.get(t)
        if fmt is None:
            raise ValueError(f"unknown element type 0x{t:02X} at 0x{a:X}")
        size = struct.calcsize(fmt)
        o = self._o(a, n * size)
        return [struct.unpack_from(fmt, self.data, o + i * size)[0] for i in range(n)]


def load_rwd(path: str | Path) -> Image:
    """Parse and decrypt a 0x5A RWD (format notes in analysis/pcm-firmware/rwd.py)."""
    d = Path(path).read_bytes()
    if d[:2] == b"\x1f\x8b":
        d = gzip.decompress(d)
    if not d or d[0] != 0x5A:
        raise ValueError("not a Honda 0x5A RWD file")
    if sum(d[:-4]) & 0xFFFFFFFF != struct.unpack("<I", d[-4:])[0]:
        raise ValueError("RWD file checksum mismatch (truncated or altered file)")
    i, hdr = 3, []
    for _ in range(6):
        n = d[i]; i += 1; vals = []
        for _ in range(n):
            ln = d[i]; i += 1; vals.append(d[i:i + ln]); i += ln
        hdr.append(vals)
    start, length = struct.unpack(">II", d[i:i + 8])
    enc = d[i + 8:-4]
    if len(enc) != length:
        raise ValueError("multi-block RWD not supported")
    key, marker = hdr[5][0], hdr[3][-1].rstrip(b"\0")[:9]
    for a, b, c in itertools.permutations(range(3)):
        for o1, o2, o3 in itertools.product(_OPS, repeat=3):
            tbl = bytes(_OPS[o3](_OPS[o2](_OPS[o1](e, key[a]), key[b]), key[c]) & 0xFF for e in range(256))
            if len(set(tbl)) == 256 and marker in enc.translate(tbl):
                accepted = [v.rstrip(b"\0").decode("ascii", "replace") for v in hdr[3]]
                return Image(Path(path).name, start, enc.translate(tbl), accepted)
    raise ValueError("could not find the RWD cipher")


# ---- the catalog ----

def q15_gain(v: int) -> float:
    """Gain tables: u16 0x8000 (read as s16 -32768) = 1.0."""
    return (v & 0xFFFF) / 32768


SCALES = {
    "W": (1, "W"), "kmh": (1, "km/h"), "rpm": (1, "rpm"), "soc": (0.01, "%"), "nm": (0.02, "Nm"),
    "ticks": (1, "ticks"), "raw": (1, ""), "gain": (None, "x"), "ramp": (1 / 65536, "per step"),
    "vac": (1, "raw vacuum"),
}


@dataclass(frozen=True)
class Entry:
    group: str
    name: str
    kind: str                 # "1d", "2d" or "words"
    addr: int
    x: str = "raw"            # scale keys from SCALES
    y: str = "raw"            # 2D: second axis (rows)
    z: str = "raw"            # values
    count: int = 0            # words: how many
    labels: tuple[str, ...] = ()
    note: str = ""


CATALOG = [
    # EV cruise (ima-control-overview.md section 1, ev-full.md)
    Entry("EV cruise", "EV power budget (main), 1BE6C", "2d", 0x1BE6C, x="kmh", y="soc", z="W",
          note="Demand above this power ends EV. Selected normally; data at 1BD66."),
    Entry("EV cruise", "EV power budget (alternate), 1BE80", "2d", 0x1BE80, x="kmh", y="soc", z="W",
          note="Used when flag 781C is set and 7823 > 8; data at 1BDCA. Which one is live is still open."),
    Entry("EV cruise", "SOC band thresholds, 18286", "words", 0x18286, z="soc", count=8,
          labels=("upper enter", "upper leave", "low enter", "low leave", "EV band 4 enter", "EV band 4 leave",
                  "secondary upper enter", "secondary upper leave"),
          note="EV cruise needs band 4: >= 50 % to enter, < 45 % to leave."),
    Entry("EV cruise", "Speed minimums, DE68", "words", 0xDE68, z="kmh", count=6,
          labels=("enter", "stay", "enter (mode 2)", "stay (mode 2)", "word 5", "word 6"),
          note="Lower limits only (25/22, 18/15, 15/12 by mode); there is no upper speed limit."),
    Entry("EV cruise", "rpm window, DE7C", "words", 0xDE7C, z="rpm", count=10,
          labels=("floor enter", "floor stay", "floor 2 enter", "floor 2 stay", "offset", "offset",
                  "offset", "offset", "offset", "offset"), note="Idle target + offset, with these floors."),
    Entry("EV cruise", "Entry delay and re-entry lockout, DEB0", "words", 0xDEB0, z="ticks", count=2,
          labels=("entry delay", "re-entry lockout")),
    Entry("EV cruise", "Cylinder-idle time limit, DED8", "words", 0xDED8, z="ticks", count=4,
          labels=("limit", "clear below", "decrement while not idling", "increment per tick")),
    Entry("EV cruise", "Pedal-pressed threshold, 16F78", "words", 0x16F78, count=1, labels=("pedal word 4668 >=",)),
    Entry("EV cruise", "0x179 discharge permit, 1BCAE", "words", 0x1BCAE, z="W", count=2,
          labels=("enter above", "stay above"), note="The MCM's 0x179 B2B3 allowance must exceed this."),
    # Assist and regen limits (pcm-maps.md section 5)
    Entry("Assist / regen limits", "Assist power cap vs motor rpm, 18250", "1d", 0x18250, x="rpm", z="W",
          note="Turned into torque by P/n, capped at 100 Nm."),
    Entry("Assist / regen limits", "Regen power floor vs motor rpm, 1825C", "1d", 0x1825C, x="rpm", z="W"),
    Entry("Assist / regen limits", "Torque code cap, 1824C", "words", 0x1824C, z="nm", count=2,
          labels=("max", "min")),
    Entry("Assist / regen limits", "Assist battery power cap, 18338", "words", 0x18338, z="W", count=1,
          labels=("cap",)),
    Entry("Assist / regen limits", "Regen battery power floor, 18372", "words", 0x18372, z="W", count=1,
          labels=("floor",)),
    Entry("Assist / regen limits", "Assist SOC factor above 30 km/h, 18354", "1d", 0x18354, x="soc", z="gain"),
    Entry("Assist / regen limits", "Assist SOC factor below 20 km/h, 18360", "1d", 0x18360, x="soc", z="gain"),
    Entry("Assist / regen limits", "Regen SOC fade, 18380", "1d", 0x18380, x="soc", z="gain"),
    # Assist request and regen targets (pcm-maps.md sections 3-5)
    Entry("Assist / regen maps", "Cruise assist map, 1B2A0", "2d", 0x1B2A0, x="rpm", y="vac", z="nm",
          note="rpm x intake vacuum (4BC0); about 1.5 kW at light load below 1700 rpm, 3 kW otherwise."),
    Entry("Assist / regen maps", "Cruise assist SOC gain, 1B268", "1d", 0x1B268, x="soc", z="gain"),
    Entry("Assist / regen maps", "Coast regen vs speed, 1B644", "1d", 0x1B644, x="kmh", z="W"),
    Entry("Assist / regen maps", "Brake regen vs speed, 1B650", "1d", 0x1B650, x="kmh", z="W"),
    Entry("Assist / regen maps", "Assist ramp gain vs rpm, 19144", "1d", 0x19144, x="rpm", z="ramp"),
]


def scale(values: list[int], key: str) -> list[float]:
    k, _ = SCALES[key]
    if k is None:
        return [round(q15_gain(v), 3) for v in values]
    return [round(v * k, 3) for v in values]


def unit(key: str) -> str:
    return SCALES[key][1]


@dataclass
class Table:
    entry: Entry
    x: list[float]
    y: list[float]            # empty for 1D and words
    z: list[list[float]]      # rows (one row for 1D and words)
    raw: list[list[int]]
    x_labels: list[str]


def read(img: Image, e: Entry) -> Table:
    """Decode one catalog entry; ValueError if the descriptor doesn't make sense in this image."""
    if e.kind == "words":
        raw = img.array(e.addr, e.count, 0x66)
        return Table(e, [], [], [scale(raw, e.z)], [raw], list(e.labels))
    if e.kind == "1d":
        n, t = img.u8(e.addr), img.u8(e.addr + 1)
        if not 1 <= n <= 64:
            raise ValueError(f"no 1D descriptor at 0x{e.addr:X} (n = {n})")
        x = img.array(img.u32(e.addr + 4), n, t)
        y = img.array(img.u32(e.addr + 8), n, t)
        xs = scale(x, e.x)
        return Table(e, xs, [], [scale(y, e.z)], [y], [f"{v:g}" for v in xs])
    n1, t1, n2, t2, dt = (img.u8(e.addr + k) for k in range(5))
    if not (1 <= n1 <= 64 and 1 <= n2 <= 64):
        raise ValueError(f"no 2D descriptor at 0x{e.addr:X} ({n1} x {n2})")
    x = img.array(img.u32(e.addr + 8), n1, t1)
    y = img.array(img.u32(e.addr + 12), n2, t2)
    data = img.array(img.u32(e.addr + 16), n1 * n2, dt)
    rows = [data[i * n1:(i + 1) * n1] for i in range(n2)]
    xs = scale(x, e.x)
    return Table(e, xs, scale(y, e.y), [scale(r, e.z) for r in rows], rows, [f"{v:g}" for v in xs])
