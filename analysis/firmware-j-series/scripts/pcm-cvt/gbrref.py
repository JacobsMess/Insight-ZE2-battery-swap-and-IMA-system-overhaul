"""Find GBR-relative accesses to RAM targets. GBR value taken from 'mov.l @(disp,PC),Rn ; ldc Rn,gbr'.
Scans forward from each ldc up to the next ldc gbr / 'ldc.l @r15+,gbr' (function epilogue).
usage: gbrref.py image base addr[,addr..]"""
import sys
d=open(sys.argv[1],'rb').read(); base=int(sys.argv[2],16)
T=[int(x,16) for x in sys.argv[3].split(',')]
def w16(o): return int.from_bytes(d[o:o+2],'big')
SZ={0xC0:(1,'W'),0xC1:(2,'W'),0xC2:(4,'W'),0xC4:(1,'R'),0xC5:(2,'R'),0xC6:(4,'R'),0xC8:(1,'tst'),0xCC:(1,'tst.b'),0xCD:(1,'and.b'),0xCE:(1,'xor.b'),0xCF:(1,'or.b'),0xC7:None}
for o in range(0,len(d)-2,2):
    w=w16(o)
    if w&0xF0FF!=0x401E: continue
    n=(w>>8)&15; g=None
    for b in range(o-2,o-12,-2):
        x=w16(b)
        if x>>12==0xD and (x>>8)&15==n:
            q=((b+4)&~3)+(x&0xff)*4; g=int.from_bytes(d[q:q+4],'big'); break
    if g is None or g>>16!=0xffff: continue
    if not any(0<=t-g<0x400 for t in T): continue
    p=o+2
    while p<len(d)-2 and p<o+0x3000:
        x=w16(p)
        if x==0x4F17 or (x&0xF0FF)==0x401E: break
        hb=x>>8
        if hb in SZ and SZ[hb]:
            sz,k=SZ[hb]; mul=sz if hb in (0xC0,0xC1,0xC2,0xC4,0xC5,0xC6) else 1
            if hb in (0xCC,0xCD,0xCE,0xCF):
                a=g # @(R0,GBR) - unresolved
            else:
                a=g+(x&0xff)*mul
                for t in T:
                    if a<=t<a+sz: print('%06x %08x %s (GBR=%08x set @%06x)'%(p+base,t,k,g,o+base))
        p+=2
