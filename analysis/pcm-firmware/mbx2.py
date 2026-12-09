import sys
d=open(sys.argv[1],'rb').read(); base=int(sys.argv[2],16); a=int(sys.argv[3],16); e=int(sys.argv[4],16)
R=[None]*16
def s8(x): return x-256 if x&0x80 else x
def step(pc):
    w=int.from_bytes(d[pc-base:pc-base+2],'big'); n=(w>>8)&15; m=(w>>4)&15
    if w>>12==0xE: R[n]=s8(w&0xff)
    elif w>>12==7: R[n]=None if R[n] is None else R[n]+s8(w&0xff)
    elif w>>12==6 and w&15==3: R[n]=R[m]
    elif w&0xF0FF==0x4008: R[n]=None if R[n] is None else (R[n]<<2)&0xffffffff
    elif w&0xF0FF==0x4018: R[n]=None if R[n] is None else (R[n]<<8)&0xffffffff
    elif w&0xF0FF==0x4028: R[n]=None if R[n] is None else (R[n]<<16)&0xffffffff
    elif w&0xF0FF==0x4000: R[n]=None if R[n] is None else (R[n]<<1)&0xffffffff
    elif w>>12==3 and w&15==0xC: R[n]=None if (R[n] is None or R[m] is None) else R[n]+R[m]
    elif w>>12==9: t=pc+4+(w&0xff)*2; R[n]=int.from_bytes(d[t-base:t-base+2],'big')
    elif w>>12==0xD: t=((pc+4)&~3)+(w&0xff)*4; R[n]=int.from_bytes(d[t-base:t-base+4],'big')
    return w
pc=a
while pc<e:
    w=int.from_bytes(d[pc-base:pc-base+2],'big')
    if (w&0xF0FF)==0x400B or (w>>12)==0xB:  # jsr / bsr
        tgt=R[(w>>8)&15] if (w&0xF0FF)==0x400B else pc+4+((w&0xfff)-(0x1000 if w&0x800 else 0))*2
        step(pc+2)
        print('%06x call %s  r4=%s r5=%s r6=%s r7=%s'%(pc, hex(tgt) if tgt is not None else '?', *[hex(R[i]) if R[i] is not None else '?' for i in (4,5,6,7)]))
        for i in (0,1,2,3,4,5,6,7): R[i]=R[i] if i in () else R[i]  # callee-saved assumption off
        pc+=4; continue
    step(pc); pc+=2
