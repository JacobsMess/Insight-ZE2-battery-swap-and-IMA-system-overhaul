"""gbrctx.py addr[,addr..] [img]
GBR-context cross reference that also covers callees which inherit GBR from their caller.
1) collects function entries (jsr-literal and bsr targets);
2) for each 'mov.l lit,Rn; ldc Rn,gbr' region, records calls made inside it -> callee inherits GBR
   (propagated up to depth 4 for callees that never load GBR themselves);
3) scans every (function, GBR) pair for @(disp,GBR) accesses that resolve to targets.
Function extent = entry .. next known entry (max 0x1000). Heuristic; confirm by hand."""
import sys,bisect
img=sys.argv[2] if len(sys.argv)>2 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); B=0x8000
T=[int(x,16) for x in sys.argv[1].split(',')]
def w16(o): return int.from_bytes(d[o:o+2],'big')
N=len(d)
entries=set(); calls=[]   # (site, target)
lastlit={}
for o in range(0,N-2,2):
    w=w16(o)
    if w>>12==0xD:
        q=((o+4)&~3)+(w&0xff)*4
        if q+4<=N: lastlit[(w>>8)&15]=(o,int.from_bytes(d[q:q+4],'big'))
    if w&0xF0FF==0x400B:
        n=(w>>8)&15
        if n in lastlit and o-lastlit[n][0]<0x60:
            t=lastlit[n][1]
            if B<=t<N+B: entries.add(t); calls.append((o+B,t))
    if w>>12==0xB:
        off=w&0xfff; off=off-4096 if off&0x800 else off
        t=o+B+4+off*2; entries.add(t); calls.append((o+B,t))
E=sorted(entries)
def fext(e):
    i=bisect.bisect_right(E,e)
    end=E[i] if i<len(E) else e+0x1000
    return e,min(end,e+0x1000)
def own_gbr(e):
    s,t=fext(e)
    for p in range(s,t,2):
        if w16(p-B)&0xF0FF==0x401E: return True
    return False
# regions of explicit GBR
regions=[]
for o in range(0,N-2,2):
    w=w16(o)
    if w&0xF0FF!=0x401E: continue
    n=(w>>8)&15; g=None
    for b in range(o-2,o-14,-2):
        x=w16(b)
        if x>>12==0xD and (x>>8)&15==n:
            q=((b+4)&~3)+(x&0xff)*4; g=int.from_bytes(d[q:q+4],'big'); break
    if g is None or g>>16!=0xffff: continue
    p=o+2
    while p<N-2 and p<o+0x3000:
        x=w16(p)
        if x==0x4F17 or (x&0xF0FF)==0x401E: break
        p+=2
    regions.append((o+B,p+B,g))
callmap={}
for s,t in calls: callmap.setdefault(s,[]).append(t)
cs=sorted(callmap)
ctx=set()   # (start,end,gbr,origin)
for a,b,g in regions: ctx.add((a,b,g,'%06x'%a))
frontier=[(a,b,g,'%06x'%a) for a,b,g in regions]
for depth in range(4):
    nf=[]
    for a,b,g,org in frontier:
        i=bisect.bisect_left(cs,a)
        while i<len(cs) and cs[i]<b:
            for t in callmap[cs[i]]:
                if not own_gbr(t):
                    s,e=fext(t); k=(s,e,g,org+'>%06x'%t)
                    if (s,e,g) not in {(x[0],x[1],x[2]) for x in ctx}:
                        ctx.add(k); nf.append(k)
            i+=1
    frontier=nf
SZ={0xC0:(1,'W'),0xC1:(2,'W'),0xC2:(4,'W'),0xC4:(1,'R'),0xC5:(2,'R'),0xC6:(4,'R')}
seen=set()
for a,b,g,org in ctx:
    if not any(0<=t-g<0x400 for t in T): continue
    for p in range(a,b,2):
        x=w16(p-B); hb=x>>8
        if hb in SZ:
            sz,k=SZ[hb]; ad=g+(x&0xff)*sz
            for t in T:
                if ad<=t<ad+sz and (p,t) not in seen:
                    seen.add((p,t)); print('%06x %08x %s gbr=%08x via %s'%(p,t,k,g,org))
