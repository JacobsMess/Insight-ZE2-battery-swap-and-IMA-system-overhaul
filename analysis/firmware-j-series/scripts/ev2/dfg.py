"""dfg.py: build a coarse whole-image RAM def-use table.
Pass 1: function entries (jsr-literal / bsr targets), linear constant propagation (registers + GBR),
        records resolved loads/stores of RAM (FFFF0000-FFFFFFFF) and the GBR in force at each call site.
Pass 2: functions that never load GBR inherit the GBR of their callers (if unique) and are re-scanned.
Output: /tmp/in2/work_ev2/acc.tsv  (site, func, kind R/W, addr, size)"""
import sys,bisect,collections
img='/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); B=0x8000; N=len(d)
def w16(o): return int.from_bytes(d[o:o+2],'big')
entries=set()
lit={}
for o in range(0,N-2,2):
    w=w16(o)
    if w>>12==0xD:
        q=((o+4)&~3)+(w&0xff)*4
        if q+4<=N: lit[o]=int.from_bytes(d[q:q+4],'big')
    if w>>12==0xB:
        off=w&0xfff; off=off-4096 if off&0x800 else off; entries.add(o+B+4+off*2)
for o,v in lit.items():
    if 0x8000<=v<N+B and v&1==0:
        # literal used by jsr/jmp shortly after?
        n=(w16(o)>>8)&15
        for k in range(1,12):
            x=w16(o+2*k)
            if x&0xF0FF in (0x400B,0x402B) and (x>>8)&15==n: entries.add(v); break
E=sorted(entries)
def func_of(a):
    i=bisect.bisect_right(E,a)-1
    return E[i] if i>=0 else 0
def scan(start,end,G0,acc,callg):
    R=[None]*16; G=G0; pend=False; pendc=False
    def rec(p,a,sz,k):
        if a is None: return
        a&=0xffffffff
        if 0xFFFF0000<=a<=0xFFFFFFFF: acc.append((p+B,k,a,sz))
    o=start
    while o<end:
        w=w16(o); hi=w>>12; n=(w>>8)&15; m=(w>>4)&15; lo=w&15; i8=w&0xff; s8=i8-256 if i8&0x80 else i8
        # accesses
        if hi==2 and lo in (0,1,2): rec(o,R[n],1<<lo,'W')
        if hi==2 and lo in (4,5,6) and R[n] is not None: rec(o,R[n]-(1<<(lo-4)),1<<(lo-4),'W')
        if hi==1 and R[n] is not None: rec(o,R[n]+lo*4,4,'W')
        if hi==8 and n in (0,1) and R[m] is not None: sz=1+n; rec(o,R[m]+lo*sz,sz,'W')
        if hi==8 and n in (4,5) and R[m] is not None: sz=1+(n-4); rec(o,R[m]+lo*sz,sz,'R')
        if hi==5 and R[m] is not None: rec(o,R[m]+lo*4,4,'R')
        if hi==6 and lo in (0,1,2,4,5,6): rec(o,R[m],1<<(lo&3),'R')
        if hi==0 and lo in (4,5,6) and None not in (R[0],R[n]): rec(o,R[0]+R[n],1<<(lo-4),'W')
        if hi==0 and lo in (0xC,0xD,0xE) and None not in (R[0],R[m]): rec(o,R[0]+R[m],1<<(lo-0xC),'R')
        if hi==0xC and G is not None:
            if n in (0,1,2): rec(o,G+i8*(1<<n),1<<n,'W')
            if n in (4,5,6): rec(o,G+i8*(1<<(n-4)),1<<(n-4),'R')
            if n in (0xC,0xD,0xE,0xF) and R[0] is not None: rec(o,G+R[0],1,'R' if n==0xC else 'W')
        if hi==4 and lo==0xB and m==1 and R[n] is not None: rec(o,R[n],1,'W')
        if (w&0xF0FF)==0x400B and R[n] is not None: callg.append((R[n],G))
        if hi==0xB:
            off=w&0xfff; off=off-4096 if off&0x800 else off; callg.append((o+B+4+off*2,G))
        # updates
        if hi==0xE: R[n]=s8&0xffffffff
        elif hi==0xD: R[n]=lit.get(o)
        elif hi==9:
            q=o+4+i8*2; v=w16(q); R[n]=(v-65536 if v&0x8000 else v)&0xffffffff
        elif hi==7: R[n]=None if R[n] is None else (R[n]+s8)&0xffffffff
        elif hi==6 and lo==3: R[n]=R[m]
        elif hi==6 and lo in (4,5,6):
            R[n]=None
            if m!=n and R[m] is not None: R[m]+=1<<(lo-4)
        elif hi==3 and lo==0xc: R[n]=None if R[n] is None or R[m] is None else (R[n]+R[m])&0xffffffff
        elif hi==2 and lo in (4,5,6): R[n]=None if R[n] is None else R[n]-(1<<(lo-4))
        elif hi==0xC and n==7: R[0]=((o+4)&~3)+i8*4+B
        elif hi==0xC and n in (4,5,6,8,9,0xA,0xB): R[0]=None
        elif hi==4 and lo==0xE and m==1: G=R[n]
        elif hi==4 and lo==0x7 and m==1: G=G0
        elif hi in (5,6) or (hi==0 and lo in (2,9,0xa,0xc,0xd,0xe)) or (hi==4 and lo in (0,1,4,5,8,9,0xa,6)) or hi==3 or (hi==2 and lo>=7):
            R[n]=None
        if hi==8 and n in (4,5): R[0]=None
        if pendc:
            for k in range(8): R[k]=None
            pendc=False
        if (w&0xF0FF)==0x400B or hi==0xB: pendc=True
        if pend: R=[None]*16; pend=False
        if w==0x000B or (w&0xF0FF) in (0x402B,):   # keep regs across bra (code after bra is reached with same base regs)
            pend=True   # reset after the delay slot
        o+=2
fext={}
for i,e in enumerate(E):
    s=e-B; t=(E[i+1]-B) if i+1<len(E) else N
    fext[e]=(s,min(t,s+0x2000))
def has_ldc(e):
    s,t=fext[e]
    return any(w16(p)&0xF0FF==0x401E for p in range(s,t,2))
acc=collections.defaultdict(list); callg=collections.defaultdict(list)
for e in E:
    a=[];c=[]; scan(*fext[e],None,a,c); acc[e]=a
    for t,g in c: callg[t].append(g)
# inherit GBR (iterate a few times)
inh={}
for it in range(4):
    changed=False
    for e in E:
        if has_ldc(e): continue
        gs=set(g for g in callg.get(e,[]) if g is not None)
        if len(gs)>=1:
            key=tuple(sorted(gs))
            if inh.get(e)!=key:
                inh[e]=key; changed=True
    if not changed: break
    for e,gs in inh.items():
        a=[];c=[]
        for g in gs: scan(*fext[e],g,a,c)
        acc[e]=sorted(set(a))
        for t,g in c: callg[t].append(g)
with open('/tmp/in2/work_ev2/acc.tsv','w') as f:
    for e in E:
        for p,k,a,sz in acc[e]:
            f.write('%06x\t%06x\t%s\t%08x\t%d\t%s\n'%(p,e,k,a,sz,'inh' if e in inh else ''))
print(len(E),'functions', sum(len(v) for v in acc.values()),'accesses', len(inh),'inherited')
