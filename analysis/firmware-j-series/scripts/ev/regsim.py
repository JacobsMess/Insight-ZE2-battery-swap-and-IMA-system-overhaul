"""regsim.py start end [img]: linear register simulation of an SH-2 code range
(ignores branches) printing call target and r4..r7 at each jsr/bsr (after delay slot)."""
import sys
img=sys.argv[3] if len(sys.argv)>3 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); B=0x8000
a=int(sys.argv[1],16); e=int(sys.argv[2],16)
R=[None]*16
def w16(p): return int.from_bytes(d[p-B:p-B+2],'big')
def step(p):
    w=w16(p); hi=w>>12; n=(w>>8)&15; m=(w>>4)&15; lo=w&15; i8=w&0xff; s8=i8-256 if i8&0x80 else i8
    if hi==0xE: R[n]=s8&0xffffffff
    elif hi==0xD: R[n]=int.from_bytes(d[((p+4)&~3)+i8*4-B:((p+4)&~3)+i8*4-B+4],'big')
    elif hi==9:
        v=w16(p+4+i8*2); R[n]=(v-65536 if v&0x8000 else v)&0xffffffff
    elif hi==7: R[n]=None if R[n] is None else (R[n]+s8)&0xffffffff
    elif hi==6 and lo==3: R[n]=R[m]
    elif hi==6 and lo in (0xc,0xd): R[n]=None if R[m] is None else R[m]&(0xff if lo==0xc else 0xffff)
    elif hi==6 and lo in (0xe,0xf): 
        if R[m] is None: R[n]=None
        else:
            msk=0xff if lo==0xe else 0xffff; v=R[m]&msk; sb=(msk+1)>>1
            R[n]=(v-(msk+1) if v&sb else v)&0xffffffff
    elif hi==4 and lo==8 and m in (0,1,2): 
        if R[n] is not None: R[n]=(R[n]<<{0:2,1:8,2:16}[m])&0xffffffff
    elif hi==4 and lo==0 and m==0:
        if R[n] is not None: R[n]=(R[n]<<1)&0xffffffff
    elif hi==3 and lo==0xc: R[n]=None if R[n] is None or R[m] is None else (R[n]+R[m])&0xffffffff
    elif hi==2 and lo==0xb: R[n]=None if R[n] is None or R[m] is None else R[n]|R[m]
    elif hi==2 and lo==9: R[n]=None if R[n] is None or R[m] is None else R[n]&R[m]
    elif hi==0xC and n==0xB: R[0]=None if R[0] is None else R[0]|i8
    elif hi==6 or hi==5 or (hi==0 and lo in (0xc,0xd,0xe,9,0xa)) or (hi==8 and n in (4,5)) or (hi==0xC and n in (4,5,6,7)):
        tgt=n if hi!=8 and hi!=0xC else 0
        R[tgt]=None
p=a
while p<e:
    w=w16(p)
    if (w&0xF0FF)==0x400B or w>>12==0xB:
        tgt=R[(w>>8)&15] if w>>12==4 else p+4+(((w&0xfff)-4096 if w&0x800 else w&0xfff)*2)
        step(p+2)
        f=lambda x:'?' if x is None else hex(x)
        print('%06x call %s r4=%s r5=%s r6=%s r7=%s'%(p,f(tgt),f(R[4]),f(R[5]),f(R[6]),f(R[7])))
        p+=4; continue
    step(p); p+=2
