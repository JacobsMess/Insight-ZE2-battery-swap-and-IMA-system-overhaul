"""taint.py src[,src] [maxdepth] : coarse forward taint over acc.tsv (function granularity:
every write of a function depends on every read). Prints first-reach depth and path for 71xx EV flags etc."""
import sys,collections
acc=[l.rstrip('\n').split('\t') for l in open('/tmp/in2/work_ev2/acc.tsv')]
R=collections.defaultdict(set); W=collections.defaultdict(set); readers=collections.defaultdict(set)
for p,f,k,a,sz,_ in acc:
    a=int(a,16)
    for i in range(int(sz)):
        (R if k=='R' else W)[f].add(a+i)
        if k=='R': readers[a+i].add(f)
src=[int(x,16) for x in sys.argv[1].split(',')]
maxd=int(sys.argv[2]) if len(sys.argv)>2 else 3
watch=[int(x,16) for x in (sys.argv[3].split(',') if len(sys.argv)>3 else [])]
par={s:None for s in src}; depth={s:0 for s in src}
q=collections.deque(src)
while q:
    v=q.popleft()
    if depth[v]>=maxd: continue
    for f in readers[v]:
        for w in W[f]:
            if w not in par:
                par[w]=(v,f); depth[w]=depth[v]+1; q.append(w)
def path(v):
    out=[]
    while par[v] is not None:
        u,f=par[v]; out.append('%04x<-[%s]'%(v&0xffff,f)); v=u
    return ' '.join(out)+' <- %04x'%(v&0xffff)
for w in sorted(par):
    if (watch and w in watch) or (not watch and 0xFFFF7120<=w<=0xFFFF7160):
        print(depth[w], path(w))
print('tainted',len(par))
