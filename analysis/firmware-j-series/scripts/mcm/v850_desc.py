#!/usr/bin/env python3
"""v850_desc.py FILE : find DMCM 2-D map descriptors (10 02 06 66 66 00 00 00 + 3 LE ptrs) and print axes/tables (s16)."""
import sys,struct
f=sys.argv[1]; d=open(f,'rb').read(); B=0x10000
def s16(a,n): return [struct.unpack_from('<h',d,a-B+2*i)[0] for i in range(n)]
i=-1
import re
# generic: look for pattern of 3 consecutive LE ptrs to 0x18000-0x27000 preceded by 8 bytes header
for m in range(0,len(d)-20,2):
    hdr=d[m:m+8]
    p=struct.unpack_from('<III',d,m+8)
    if all(0x18000<=x<0x28000 for x in p) and hdr[2] in (0x66,0x06,0x02) or False:
        pass
pat=bytes.fromhex('1002066666000000')
while True:
    i=d.find(pat,i+1)
    if i<0: break
    a,v,t=struct.unpack_from('<III',d,i+8)
    print('desc @%#x  xaxis %#x yaxis %#x table %#x'%(i+B,a,v,t))
    print('  x:',s16(a,16)); print('  y:',s16(v,6))
    for r in range(6): print('  ',s16(t+32*r,16))
