#!/usr/bin/env python3
"""dmap.py FILE DESC [DESC...] : dump DMCM (V850, LE) map descriptors.
Descriptor: nx, tx, ny, ty, tz, pad*3, ptr_x, ptr_y, ptr_z  (1-D: nx,tx,ty?,.. ptr_x, ptr_y)
types: 0x66 s16, 0x02 u16, 0x01 u8, 0x06 s8"""
import sys, struct
f = sys.argv[1]; d = open(f, 'rb').read(); B = 0x10000
def rd(a, n, t):
    o = a - B
    if t == 0x01: return list(d[o:o+n])
    if t == 0x06: return [struct.unpack_from('<b', d, o+i)[0] for i in range(n)]
    if t == 0x02: return [struct.unpack_from('<H', d, o+2*i)[0] for i in range(n)]
    return [struct.unpack_from('<h', d, o+2*i)[0] for i in range(n)]
def show(a):
    h = d[a-B:a-B+8]
    nx, tx, ny, ty, tz = h[:5]
    px, py, pz = struct.unpack_from('<III', d, a-B+8)
    if ty in (1, 2, 0x65, 0x66, 6) and 0x10000 <= pz < 0x80000 and ny > 1:
        print('2D @%#x nx=%d tx=%02x ny=%d ty=%02x tz=%02x x@%#x y@%#x z@%#x' % (a, nx, tx, ny, ty, tz, px, py, pz))
        print('  x:', rd(px, nx, tx)); print('  y:', rd(py, ny, ty))
        sz = 1 if tz in (1, 6) else 2
        for r in range(ny):
            print('  %6d |' % rd(py, ny, ty)[r], rd(pz + r*nx*sz, nx, tz))
    else:
        print('1D? @%#x hdr=%s px=%#x py=%#x' % (a, h.hex(), px, py))
        print('  x:', rd(px, nx, tx)); print('  y:', rd(py, nx, ny))
for s in sys.argv[2:]:
    show(int(s, 0))
