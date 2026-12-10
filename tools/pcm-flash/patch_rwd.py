"""Apply a calibration patch set to a stock RWD and write a flashable RWD.

Every patch states the stock values it expects. Nothing is written unless all
of them match, every address is inside the calibration area, and the rebuilt
file decrypts back to exactly the patched image.

    python patch_rwd.py patches/motor-first-stage1.json 37805-RBJ-3150-M1.RWD out.RWD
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
    ap.add_argument("patch"); ap.add_argument("rwd"); ap.add_argument("out")
    a = ap.parse_args(argv)
    spec = json.loads(Path(a.patch).read_text())
    src = honda_rwd.load(a.rwd)
    img, report = apply(src, spec)
    out = honda_rwd.build(src, bytes(img))
    Path(a.out).write_bytes(out)
    check = honda_rwd.load(a.out)                     # round trip: must decrypt to what we meant
    if check.image != bytes(img) or check.headers != src.headers:
        Path(a.out).unlink()
        raise SystemExit("round-trip verification failed; output removed")
    changed = sum(x != y for x, y in zip(src.image, img))
    print("\n".join(report))
    print(f"{changed} bytes changed; wrote {a.out}; verified by re-decrypting")
    return 0


if __name__ == "__main__":
    sys.exit(main())
