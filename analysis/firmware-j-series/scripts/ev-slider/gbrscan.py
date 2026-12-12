"""GBR-relative RAM access scan. usage: gbrscan.py image.bin ffffXXXX[,ffffYYYY] (base 0x8000)"""
import sys
d=open(sys.argv[1],'rb').read(); B=0x8000
T=set(int(x,16) for x in sys.argv[2].split(','))
gbr=None; lit={}
for o in range(0,len(d)-1,2):
    w=int.from_bytes(d[o:o+2],'big')
    if w>>12==0xD:
        q=((o+4)&~3)+(w&0xff)*4
        if q+4<=len(d): lit[(w>>8)&15]=int.from_bytes(d[q:q+4],'big')
    if w&0xF0FF==0x401E:
        gbr=lit.get((w>>8)&15)
    if w==0x4F17: gbr=None  # ldc.l @r15+,gbr (restore)
    hi=w>>8
    if gbr is not None and hi in (0xC0,0xC1,0xC2,0xC4,0xC5,0xC6):
        sz={0:1,1:2,2:4,4:1,5:2,6:4}[hi&15]; a=(gbr+(w&0xff)*sz)&0xffffffff
        if a in T: print(hex(o+B),'%s'%('W' if hi<0xC4 else 'R'),hex(a),'gbr',hex(gbr))
