"""lits.py lo hi [img]: list every 32-bit literal-pool load (mov.l @(disp,PC)) whose value is in [lo,hi], and GBR loads"""
import sys
img=sys.argv[3] if len(sys.argv)>3 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); B=0x8000
lo=int(sys.argv[1],16); hi=int(sys.argv[2],16)
def w16(o): return int.from_bytes(d[o:o+2],'big')
for o in range(0,len(d)-2,2):
    w=w16(o)
    if w>>12==0xD:
        q=((o+4)&~3)+(w&0xff)*4
        if q+4>len(d): continue
        v=int.from_bytes(d[q:q+4],'big')
        if lo<=v<=hi:
            nx=w16(o+2); g=' GBR' if nx&0xF0FF==0x401E and (nx>>8)&15==(w>>8)&15 else ''
            print('%06x r%d=%08x%s'%(o+B,(w>>8)&15,v,g))
