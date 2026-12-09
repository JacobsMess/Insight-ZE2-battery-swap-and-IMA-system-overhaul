#!/usr/bin/env python3
"""becm_tables.py FILE [start] [end]
Parse the M32R BECM map-descriptor table (big-endian) and print every 1-D / 2-D map.
Descriptor grammar (inferred):
  1-D: n, tx, ty, 0xff, ptr_x(4), ptr_y(4)
  2-D: nx, tx, ny, ty, tz, 0xff, 0xff, 0xff, ptr_x, ptr_y, ptr_z
Type codes: 0x66 s16, 0x02 u16, 0x01 u8, 0x06 s8? , 0x08 ? (printed raw as s16)
"""
import sys, struct
f = sys.argv[1]
d = open(f, 'rb').read()
B = 0x10000
start = int(sys.argv[2], 0) if len(sys.argv) > 2 else 0x100e0
end = int(sys.argv[3], 0) if len(sys.argv) > 3 else 0x10400

def rd(addr, n, t):
    o = addr - B
    if t == 0x01:
        return list(d[o:o + n])
    if t == 0x06:
        return [struct.unpack_from('>b', d, o + i)[0] for i in range(n)]
    if t == 0x02:
        return [struct.unpack_from('>H', d, o + 2 * i)[0] for i in range(n)]
    return [struct.unpack_from('>h', d, o + 2 * i)[0] for i in range(n)]

def isptr(v):
    return 0x10000 <= v < 0x20000

a = start
out = []
while a < end:
    h = d[a - B:a - B + 8]
    if h[3] == 0xff and isptr(struct.unpack_from('>I', d, a - B + 4)[0]) and isptr(struct.unpack_from('>I', d, a - B + 8)[0]):
        n, tx, ty = h[0], h[1], h[2]
        px, py = struct.unpack_from('>II', d, a - B + 4)
        print('1D @%#x n=%d tx=%02x ty=%02x x@%#x y@%#x' % (a, n, tx, ty, px, py))
        print('   x:', rd(px, n, tx))
        print('   y:', rd(py, n, ty))
        a += 12
        continue
    if h[5:8] == b'\xff\xff\xff':
        nx, tx, ny, ty, tz = h[:5]
        px, py, pz = struct.unpack_from('>III', d, a - B + 8)
        print('2D @%#x nx=%d ny=%d tx=%02x ty=%02x tz=%02x x@%#x y@%#x z@%#x' % (a, nx, ny, tx, ty, tz, px, py, pz))
        print('   x:', rd(px, nx, tx))
        print('   y:', rd(py, ny, ty))
        sz = 1 if tz in (1, 6) else 2
        for r in range(ny):
            print('   ', rd(pz + r * nx * sz, nx, tz))
        a += 20
        continue
    print('?? @%#x %s' % (a, h.hex()))
    a += 4
