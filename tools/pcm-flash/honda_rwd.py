"""Honda RWD (format 0x5A / 'Z') parse, decrypt, re-encrypt and rebuild.

Format (all multi-byte fields big-endian except the trailing file sum):
    0x5A 0x0D 0x0A
    6 header records: count, then count x (len, value)
        h0: indicator    h1: 32-bit tag (meaning unknown, kept verbatim)
        h2: diag address (0x11 PCM, 0x1D CVT)
        h3: software IDs this file may be flashed over
        h4: per-ID 6-byte security data
        h5: 3-byte cipher key
    start (u32) | length (u32) | encrypted image
    u32 little-endian: byte sum of everything before it

The cipher is a byte substitution built from the three key bytes and three of
the ops ^ + -. The image (0x8000 upwards, bootloader excluded) must have a
byte sum of 0 mod 256; byte 0x8400 is Honda's per-version balance byte.
"""
from __future__ import annotations

import argparse
import gzip
import hashlib
import itertools
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

OPS = {"^": lambda a, b: a ^ b, "+": lambda a, b: a + b, "-": lambda a, b: a - b}
BALANCE_ADDR = 0x8400


@dataclass
class Rwd:
    raw: bytes            # whole file, decompressed
    headers: list[list[bytes]]
    body_offset: int      # offset of the start/length words
    start: int
    image: bytes          # decrypted image, mapped at `start`
    cipher: tuple

    @property
    def module(self) -> str:
        return self.headers[3][-1].rstrip(b"\0").decode()[:9]

    @property
    def accepted_ids(self) -> list[str]:
        return [v.rstrip(b"\0").decode() for v in self.headers[3]]

    def word(self, addr: int) -> int:
        o = addr - self.start
        return struct.unpack(">h", self.image[o:o + 2])[0]


def _table(key: bytes, cipher: tuple) -> bytes:
    a, b, c, o1, o2, o3 = cipher
    return bytes(OPS[o3](OPS[o2](OPS[o1](e, key[a]), key[b]), key[c]) & 0xFF for e in range(256))


def _find_cipher(key: bytes, enc: bytes, marker: bytes) -> tuple:
    """Several op orders can decode the marker; only the right one also gives a zero byte sum."""
    fallback = None
    for perm in itertools.permutations(range(3)):
        for ops in itertools.product(OPS, repeat=3):
            cipher = (*perm, *ops)
            tbl = _table(key, cipher)
            if len(set(tbl)) != 256 or marker not in (img := enc.translate(tbl)):
                continue
            if sum(img) & 0xFF == 0:
                return cipher
            fallback = fallback or cipher
    if fallback:
        return fallback
    raise ValueError("cipher not found")


def load(path: str | Path) -> Rwd:
    d = Path(path).read_bytes()
    if d[:2] == b"\x1f\x8b":
        d = gzip.decompress(d)
    if d[0] != 0x5A:
        raise ValueError(f"not a 0x5A RWD (first byte {d[0]:#x})")
    if sum(d[:-4]) & 0xFFFFFFFF != struct.unpack("<I", d[-4:])[0]:
        raise ValueError("RWD file sum mismatch")
    i, headers = 3, []
    for _ in range(6):
        n = d[i]; i += 1; vals = []
        for _ in range(n):
            ln = d[i]; i += 1; vals.append(d[i:i + ln]); i += ln
        headers.append(vals)
    start, length = struct.unpack(">II", d[i:i + 8])
    enc = d[i + 8:-4]
    if len(enc) != length:
        raise ValueError("multi-block RWD not supported")
    marker = headers[3][-1].rstrip(b"\0")[:9]          # e.g. b'37805-RBJ'
    cipher = _find_cipher(headers[5][0], enc, marker)
    img = enc.translate(_table(headers[5][0], cipher))
    return Rwd(d, headers, i, start, img, cipher)


def balance(image: bytearray, start: int, addr: int = BALANCE_ADDR) -> None:
    """Set the balance byte so the image byte sum is 0 mod 256."""
    o = addr - start
    image[o] = 0
    image[o] = (-sum(image)) & 0xFF


def build(src: Rwd, image: bytes) -> bytes:
    """Re-encrypt `image` with src's cipher and rebuild the RWD around src's headers."""
    if len(image) != len(src.image):
        raise ValueError("image size changed")
    if sum(image) & 0xFF:
        raise ValueError("image byte sum is not 0 mod 256; call balance() first")
    tbl = _table(src.headers[5][0], src.cipher)
    inv = bytearray(256)
    for e, p in enumerate(tbl):
        inv[p] = e
    body = struct.pack(">II", src.start, len(image)) + image.translate(bytes(inv))
    out = src.raw[:src.body_offset] + body
    return out + struct.pack("<I", sum(out) & 0xFFFFFFFF)


def info(r: Rwd) -> str:
    return "\n".join([
        f"module      {r.module}  diag addr {r.headers[2][0].hex()}",
        f"accepts     {', '.join(r.accepted_ids)}",
        f"image       {r.start:#x}..{r.start + len(r.image) - 1:#x}  ({len(r.image)} bytes)",
        f"cipher      {r.cipher}",
        f"byte sum    {sum(r.image) & 0xFF:#04x} (must be 0)   balance byte {r.image[BALANCE_ADDR - r.start]:#04x}",
        f"h1 tag      {r.headers[1][0].hex()} (kept verbatim)",
        f"image sha256 {hashlib.sha256(r.image).hexdigest()}",
    ])


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("info"); s.add_argument("rwd")
    s = sub.add_parser("decrypt"); s.add_argument("rwd"); s.add_argument("out")
    a = ap.parse_args(argv)
    r = load(a.rwd)
    if a.cmd == "info":
        print(info(r))
    else:
        Path(a.out).write_bytes(r.image)
        print(f"wrote {a.out} ({len(r.image)} bytes, base {r.start:#x})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
