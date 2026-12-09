import sys,collections
ids=sys.argv[1].split(','); mx=int(sys.argv[2]); skipbytes=sys.argv[3] if len(sys.argv)>3 else ''
rows=[]
for l in open('/tmp/in2/work_forum/crz_allids.csv'):
    typ,t,i,d=l.strip().split(',')
    if not typ.startswith("RD") or t=="None": continue
    rows.append((float(t),i,[int(x,16) for x in d.split()]))
t0=rows[0][0]
for i in ids:
    prev=None;out=[]
    for t,idh,d in rows:
        if idh!=i: continue
        key=tuple(b for k,b in enumerate(d[:-1]) if str(k) not in skipbytes)
        if key!=prev: out.append(f"{t-t0:7.3f} "+' '.join('%02X'%b for b in d[:-1])+' |%02X'%d[-1]); prev=key
    print(f'-- {i}: {len(out)} changes')
    for o in out[:mx]: print('   ',o)
    if len(out)>mx: print('    ...',len(out)-mx,'more; last:',out[-1])
