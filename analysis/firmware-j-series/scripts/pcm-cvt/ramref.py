"""Find code references to RAM addresses in an SH-2 big-endian image.
Tracks a register loaded from a PC-relative literal (mov.l @(disp,PC)) forward
through a short window and reports @Rn / @(disp,Rn) accesses that resolve to the target.
usage: ramref.py image base addr[,addr...] [window]"""
import sys
d=open(sys.argv[1],'rb').read(); base=int(sys.argv[2],16)
T=[int(x,16) for x in sys.argv[3].split(',')]
W=int(sys.argv[4]) if len(sys.argv)>4 else 40
def w16(o): return int.from_bytes(d[o:o+2],'big')
def s8(x): return x-256 if x&0x80 else x
lits={}
for o in range(0,len(d)-2,2):
    w=w16(o)
    if w>>12==0xD:
        q=((o+4)&~3)+(w&0xff)*4
        if q+4<=len(d): lits[o]=(int.from_bytes(d[q:q+4],'big'),(w>>8)&15)
def accesses(o,n):
    """yield (off_from_reg, size, kind, text) of instruction at o using reg n as base"""
    w=w16(o); hi=w>>12; a=(w>>8)&15; b=(w>>4)&15; lo=w&15
    if hi==8 and a in (0,1,4,5) and b==n:
        sz={0:1,1:2,4:1,5:2}[a]; return (lo*sz,sz,'W' if a<2 else 'R')
    if hi==5 and b==n: return (lo*4,4,'R')
    if hi==1 and a==n: return (lo*4,4,'W')
    if hi==6 and lo in (0,1,2) and b==n: return (0,1<<lo,'R')
    if hi==2 and lo in (0,1,2) and a==n: return (0,1<<lo,'W')
    if hi==0xF and lo in (8,9) and b==n: return (0,4,'Rf')
    if hi==0xF and lo in (0xA,0xB) and a==n: return (0,4,'Wf')
    if hi==4 and b==1 and lo==0xB and a==n: return (0,1,'RMW-tas')
    return None
def writes_reg(o,n):
    w=w16(o); hi=w>>12; a=(w>>8)&15; lo=w&15
    if hi in (0xD,0xE,9,5) and a==n: return True
    if hi==6 and a==n: return True
    if hi==3 and a==n: return True
    if hi==2 and a==n and lo in (7,9,0xA,0xB,0xD,0xE,0xF): return True
    if hi==4 and a==n and lo in (0,1,4,5,8,9,0xA,0x6): 
        if lo==0xA or lo==6: return True
        return True
    if hi==0 and a==n and lo in (2,9,0xA,0xC,0xD,0xE,7): return True
    if hi==8 and a in (4,5) and n==0: return True
    if hi==0xC and a in (4,5,6,7,8,9,0xA,0xB,0xC,0xD,0xE,0xF) and n==0: return True
    return False
res=[]
for o,(v,n) in lits.items():
    for t in T:
        if not (0<=t-v<=0x7C or (v>>16)==0xffff and False): continue
        cur=v; p=o+2
        for _ in range(W):
            if p>=len(d): break
            w=w16(p)
            acc=accesses(p,n)
            if acc and cur+acc[0]<=t<cur+acc[0]+acc[1]:
                res.append((p+base,t,acc[2],acc[1],o+base))
            if w>>12==7 and (w>>8)&15==n: cur+=s8(w&0xff); p+=2; continue
            if writes_reg(p,n) and not (acc and acc[2].startswith('R') and False): 
                if not acc: break
                # load into same reg ends tracking
                if acc[2].startswith('R') and ((w>>8)&15)==n and w>>12 in (5,6): break
            if w==0x000B or (w>>12)==0xA: # rts / bra: include delay slot then stop
                acc=accesses(p+2,n)
                if acc and cur+acc[0]<=t<cur+acc[0]+acc[1]: res.append((p+2+base,t,acc[2],acc[1],o+base))
                break
            p+=2
for r in sorted(set(res)): print('%06x %08x %-4s size%d (lit@%06x)'%r)
