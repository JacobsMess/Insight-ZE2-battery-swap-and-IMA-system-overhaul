"""gbrall.py addr[,addr] [img]: every @(disp,GBR) access in the image, GBR resolved by walking back to the
nearest ldc in the same function (stops at stc.l gbr prologue / ldc.l restore => 'inherited').
Prints accesses resolving to targets plus all accesses in 'inherited' context (as candidates)."""
import sys
img=sys.argv[2] if len(sys.argv)>2 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); B=0x8000
T=[int(x,16) for x in sys.argv[1].split(',')]
def w16(o): return int.from_bytes(d[o:o+2],'big')
SZ={0:1,1:2,2:4,4:1,5:2,6:4}
cache={}
def gbr_at(o):
    p=o-2
    while p>o-0x1800:
        x=w16(p)
        if x&0xF0FF==0x401E:
            n=(x>>8)&15
            for b in range(p-2,p-14,-2):
                y=w16(b)
                if y>>12==0xD and (y>>8)&15==n:
                    q=((b+4)&~3)+(y&0xff)*4; return int.from_bytes(d[q:q+4],'big')
            return None
        if x in (0x4F17,0x4F13): return 'inh'
        p-=2
    return None
for o in range(0x8000,len(d)-1,2):
    w=w16(o); hb=w>>8
    if hb>>4!=0xC or (hb&15) not in SZ: continue
    g=gbr_at(o)
    if isinstance(g,int):
        a=g+(w&0xff)*SZ[hb&15]
        for t in T:
            if a<=t<a+SZ[hb&15]: print('%06x %04x gbr=%08x -> %08x %s'%(o+B,w,g,a,'W' if (hb&15)<4 else 'R'))
