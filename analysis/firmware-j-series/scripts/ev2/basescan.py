"""basescan.py lo hi [img] -- linear constant propagation over the image (incl. GBR).
Reports every STORE-type access whose base register (or GBR) holds a known value in [lo,hi]
(hex RAM addresses) where the final address is unresolved or lands in [lo,hi]. Also block ops
(@-Rn, @Rn+ loops, @(R0,Rn), @(R0,GBR) bit-ops). Heuristic; confirm by hand."""
import sys
img=sys.argv[3] if len(sys.argv)>3 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); B=0x8000; N=len(d)
LO=int(sys.argv[1],16); HI=int(sys.argv[2],16)
MODE=sys.argv[4] if len(sys.argv)>4 else 'W'
def w16(o): return int.from_bytes(d[o:o+2],'big')
R=[None]*16; G=None; pend=None
def rep(p,kind,base,off):
    if base is None: return
    if not (LO-0x100<=base<=HI+0x100): return
    a=None if off is None else (base+off)&0xffffffff
    if a is None or LO<=a<=HI:
        print('%06x %-14s base=%08x %s'%(p+B,kind,base,'addr=%08x'%a if a is not None else 'addr=?'))
for o in range(0x10000-B,N-2,2):
    w=w16(o); hi=w>>12; n=(w>>8)&15; m=(w>>4)&15; lo=w&15; i8=w&0xff; s8=i8-256 if i8&0x80 else i8
    st= MODE in 'WA'; ld = MODE in 'RA'
    if st:
        if hi==2 and lo in (0,1,2): rep(o,'st@Rn',R[n],0)
        if hi==2 and lo in (4,5,6): rep(o,'st@-Rn',R[n],-(1<<(lo-4)))
        if hi==1: rep(o,'st@(d,Rn)',R[n],lo*4)
        if hi==8 and n in (0,1): rep(o,'st@(d,Rn)',R[m],lo*(1 if n==0 else 2))
        if hi==0 and lo in (4,5,6): rep(o,'st@(R0,Rn)',R[n],None if R[0] is None else R[0])
        if hi==0xC and n in (0,1,2): rep(o,'st@(d,GBR)',G,i8*(1<<n))
        if hi==0xC and n in (0xD,0xE,0xF): rep(o,'bitop@(R0,GBR)',G,R[0])
        if hi==4 and lo==0xB and m==1: rep(o,'tas@Rn',R[n],0)
    if ld:
        if hi==6 and lo in (0,1,2,4,5,6): rep(o,'ld@Rn',R[m],0)
        if hi==8 and n in (4,5): rep(o,'ld@(d,Rn)',R[m],lo*(1 if n==4 else 2))
        if hi==5: rep(o,'ld@(d,Rn)',R[m],lo*4)
        if hi==0 and lo in (0xC,0xD,0xE): rep(o,'ld@(R0,Rn)',R[m],R[0])
        if hi==0xC and n in (4,5,6): rep(o,'ld@(d,GBR)',G,i8*(1<<(n-4)))
        if hi==0xC and n==0xC: rep(o,'tst@(R0,GBR)',G,R[0])
    if (w&0xF0FF) in (0x400B,0x402B) or hi==0xB:
        for k in range(16):
            if R[k] is not None and LO-0x10<=R[k]<=HI: print('%06x call/jmp with r%d=%08x'%(o+B,k,R[k]))
    if hi==2 and lo==6 and n==15 and R[m] is not None and LO-0x10<=R[m]<=HI: print('%06x push r%d=%08x'%(o+B,m,R[m]))
    # register updates
    if hi==0xE: R[n]=s8&0xffffffff
    elif hi==0xD:
        q=((o+4)&~3)+i8*4; R[n]=int.from_bytes(d[q:q+4],'big') if q+4<=N else None
    elif hi==9:
        q=o+4+i8*2; v=w16(q) if q+2<=N else 0; R[n]=(v-65536 if v&0x8000 else v)&0xffffffff
    elif hi==7: R[n]=None if R[n] is None else (R[n]+s8)&0xffffffff
    elif hi==6 and lo==3: R[n]=R[m]
    elif hi==6 and lo in (4,5,6): R[n]=None; R[m]=None if R[m] is None else R[m]+(1<<(lo-4))
    elif hi==3 and lo==0xc: R[n]=None if R[n] is None or R[m] is None else (R[n]+R[m])&0xffffffff
    elif hi==2 and lo in (4,5,6): R[n]=None if R[n] is None else R[n]-(1<<(lo-4))
    elif hi==0xC and n==7: R[0]=((o+4)&~3)+i8*4+B
    elif hi==0xC and n in (8,9,0xA,0xB,4,5,6): R[0]=None if n!=8 else R[0]
    elif hi==4 and lo==0xE and m==1: G=R[n]
    elif hi==4 and lo==0x7 and m==1: G=None
    elif hi in (5,6) or (hi==0 and lo in (2,9,0xa,0xc,0xd,0xe)) or (hi==4 and lo in (0,1,4,5,8,9,0xa,6)) or hi==3 or (hi==2 and lo>=7):
        R[n]=None
    if hi==8 and n in (4,5): R[0]=None
    if pend=='all': R=[None]*16
    elif pend=='call':
        for k in range(8): R[k]=None
    pend=None
    if w==0x000B or hi==0xB or (w&0xF0FF) in (0x402B,0x400B,0x0003):
        pend='call' if (w&0xF0FF==0x400B or hi==0xB) else 'all'
