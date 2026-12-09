"""storescan.py addr[,addr] [img]: linear constant-propagation over the whole image; reports any
store (mov.b/w/l to @Rn, @(disp,Rn), @(R0,Rn), @-Rn) whose address resolves to a target.
Registers reset at rts/jmp/bra and function prologues. Heuristic; confirm hits by hand."""
import sys
img=sys.argv[2] if len(sys.argv)>2 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); B=0x8000; N=len(d)
T=set(int(x,16) for x in sys.argv[1].split(','))
def w16(o): return int.from_bytes(d[o:o+2],'big')
R=[None]*16
def hit(p,a,sz,k):
    if a is None: return
    for t in T:
        if a<=t<a+sz: print('%06x store%s %08x (base %08x)'%(p+B,k,t,a))
for o in range(0x10000-B,N-2,2):
    w=w16(o); hi=w>>12; n=(w>>8)&15; m=(w>>4)&15; lo=w&15; i8=w&0xff; s8=i8-256 if i8&0x80 else i8
    # stores first (use current values)
    if hi==2 and lo in (0,1,2): hit(o,R[n],1<<lo,'@Rn')
    if hi==1: hit(o,None if R[n] is None else (R[n]+lo*4)&0xffffffff,4,'@(d,Rn)')
    if hi==8 and n in (0,1): 
        sz=1 if n==0 else 2; hit(o,None if R[m] is None else (R[m]+lo*sz)&0xffffffff,sz,'@(d,Rn)')
    if hi==0 and lo in (4,5,6) and R[0] is not None and R[n] is not None: hit(o,(R[0]+R[n])&0xffffffff,1<<(lo-4),'@(R0,Rn)')
    # register updates
    if hi==0xE: R[n]=s8&0xffffffff
    elif hi==0xD:
        q=((o+4)&~3)+i8*4; R[n]=int.from_bytes(d[q:q+4],'big') if q+4<=N else None
    elif hi==9: R[n]=None
    elif hi==7: R[n]=None if R[n] is None else (R[n]+s8)&0xffffffff
    elif hi==6 and lo==3: R[n]=R[m]
    elif hi==3 and lo==0xc: R[n]=None if R[n] is None or R[m] is None else (R[n]+R[m])&0xffffffff
    elif hi==0xC and n==7: R[0]=((o+4)&~3)+i8*4+B
    elif hi in (5,6) or (hi==0 and lo in (2,9,0xa,0xc,0xd,0xe)) or (hi==4 and lo in (0,1,4,5,8,9,0xa,6)) or hi==3 or (hi==2 and lo>=7):
        R[n]=None
    if hi==8 and n in (4,5) or hi==0xC and n in (4,5,6,7,9,0xa,0xb): R[0]=None
    if w==0x000B or w==0x4F22 or hi in (0xA,0xB) or (w&0xF0FF) in (0x402B,0x400B,0x0023,0x0003):
        if w&0xF0FF==0x400B or hi==0xB: R[0]=R[1]=R[2]=R[3]=R[4]=R[5]=R[6]=R[7]=None
        else: R=[None]*16
