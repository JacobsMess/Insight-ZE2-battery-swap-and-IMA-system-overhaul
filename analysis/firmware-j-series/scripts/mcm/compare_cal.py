#!/usr/bin/env python3
"""compare_cal.py LABELS.tsv REFERENCE.rwd OTHER.rwd

Find every labelled calibration value and map of REFERENCE in OTHER and print what differs.
LABELS is the tools/ghidra/labels file of REFERENCE. Works for 1K001 (V850) and 1K101 (M32R).
Values are paired by aligning the two calibration areas, maps by their order and size.
"""
import difflib
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[4] / "tools/pcm-flash"))
import honda_rwd  # noqa: E402

BASE = 0x10000
SIZE = {0x01: 1, 0x06: 1, 0x02: 2, 0x66: 2}
CODE = {0x01: "B", 0x06: "b", 0x02: "H", 0x66: "h"}
SCALAR = {"s8": "b", "u8": "B", "s16": "h", "u16": "H", "s32": "i", "u32": "I"}


def maps(d, e):
    """[(address, x axis, y axis or None, rows)] from the descriptor tables."""
    def ptr(a):
        return struct.unpack_from(e + "I", d, a - BASE)[0]

    def read(a, n, t):
        return list(struct.unpack_from(f"{e}{n}{CODE[t]}", d, a - BASE))

    def ok(*ps):
        return all(BASE <= p < 0x28000 for p in ps)

    out, a = [], BASE
    while a < 0x24000:
        nx, tx, ny, ty, tz, *pad = d[a - BASE:a - BASE + 8]
        if 1 < nx <= 32 and tx in SIZE:
            if 1 < ny <= 32 and ty in SIZE and tz in SIZE and pad in ([0] * 3, [255] * 3) \
                    and ok(ptr(a + 8), ptr(a + 12), ptr(a + 16)):
                x, y = read(ptr(a + 8), nx, tx), read(ptr(a + 12), ny, ty)
                if x == sorted(x) and y == sorted(y):
                    z = [read(ptr(a + 16) + r * nx * SIZE[tz], nx, tz) for r in range(ny)]
                    out.append((a, x, y, z))
                    a += 20
                    continue
            if ny in SIZE and ty in (0, 255) and ok(ptr(a + 4), ptr(a + 8)):
                x = read(ptr(a + 4), nx, tx)
                if x == sorted(x):
                    out.append((a, x, None, [read(ptr(a + 8), nx, ny)]))
                    a += 12
                    continue
        a += 4
    return out


def main():
    labels, ref, other = sys.argv[1:4]
    e = "<" if "1K001" in Path(ref).name else ">"
    a, b = (honda_rwd.load(p).image for p in (ref, other))
    names, scalars = {}, []
    for line in open(labels):
        f = line.rstrip("\n").split("\t")
        if line[0] == "#" or len(f[0]) != 5:
            continue
        names[int(f[0], 16)] = f[2]
        m = re.fullmatch(r"([su]\d+)(?:\[(\d+)\])?", f[1])
        if m and int(f[0], 16) >= 0x104b0:
            scalars.append((int(f[0], 16), f[2], f"{e}{m[2] or 1}{SCALAR[m[1]]}"))

    lo, hi = (0x18700, 0x1B000) if e == "<" else (0x104B0, 0x15600)
    wa, wb = ([d[i:i + 2] for i in range(lo - BASE, hi - BASE, 2)] for d in (a, b))
    pair = {}
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, wa, wb, autojunk=False).get_opcodes():
        if op == "equal" or (op == "replace" and i2 - i1 == j2 - j1):
            pair.update(zip(range(i1, i2), range(j1, j2)))
    same = 0
    for addr, name, fmt in scalars:
        if not lo <= addr < hi:
            continue
        old = struct.unpack_from(fmt, a, addr - BASE)
        j = pair.get((addr - lo) // 2)
        if j is None:
            print(f"value {addr:05x} {name} {old}: no match, check by hand")
            continue
        at = lo + 2 * j + (addr & 1)
        new = struct.unpack_from(fmt, b, at - BASE)
        same += old == new
        if old != new:
            print(f"value {addr:05x} -> {at:05x} {name}: {old} -> {new}")

    ma, mb = maps(a, e), maps(b, e)
    size = [[(len(m[1]), len(m[3])) for m in ms] for ms in (ma, mb)]
    same_maps = 0
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, *size, autojunk=False).get_opcodes():
        if op != "equal":
            for side, ms in (("reference", ma[i1:i2]), ("other", mb[j1:j2])):
                for m in ms:
                    print(f"map {m[0]:05x} {names.get(m[0], '') if side == 'reference' else ''}: only in {side}")
            continue
        for m, n in zip(ma[i1:i2], mb[j1:j2]):
            same_maps += m[1:] == n[1:]
            if m[1:] != n[1:]:
                print(f"map {m[0]:05x} -> {n[0]:05x} {names.get(m[0], '')}")
                print("   ", *m[1:], "\n ->", *n[1:])
    print(f"\n{same} labelled values and {same_maps} maps are identical")


if __name__ == "__main__":
    main()
