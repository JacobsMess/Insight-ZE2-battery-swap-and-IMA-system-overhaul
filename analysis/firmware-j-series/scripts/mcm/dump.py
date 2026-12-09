#!/usr/bin/env python3
"""dump.py FILE ADDR LEN [fmt] [base] -- dump words. fmt: h (s16 LE), H, i, I, bh/bH/bi/bI (big endian), x"""
import sys,struct
f,a,n=sys.argv[1],int(sys.argv[2],0),int(sys.argv[3],0)
fmt=sys.argv[4] if len(sys.argv)>4 else 'h'
base=int(sys.argv[5],0) if len(sys.argv)>5 else 0x10000
d=open(f,'rb').read()
e='>' if fmt.startswith('b') else '<'
c=fmt[-1]
if c=='x':
    for o in range(a,a+n,16):
        print(hex(o),d[o-base:o-base+16].hex(' '))
    sys.exit()
sz=struct.calcsize(c)
per=16 if sz==2 else 8
vals=[struct.unpack_from(e+c,d,o-base)[0] for o in range(a,a+n,sz)]
for k in range(0,len(vals),per):
    print(hex(a+k*sz), ' '.join('%6d'%v for v in vals[k:k+per]))
