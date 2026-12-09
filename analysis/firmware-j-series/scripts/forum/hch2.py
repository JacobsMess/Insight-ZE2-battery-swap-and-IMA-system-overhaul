import csv,sys,glob,os,collections
D="/tmp/in2/hch2/HCH2 IMA CANBUS DATA"
def load(fn):
    rows=[]
    with open(fn,newline='',errors='replace') as f:
        r=csv.reader(f); hdr=None
        for row in r:
            if row and row[0]=='TYPE': hdr=row; continue
            if not hdr or not row or not row[0].startswith(('RD','TD','EF','RR')): continue
            typ=row[0]
            try: t=float(row[1])
            except: continue
            idh=row[2].strip()
            data=[x.strip() for x in row[3:11]]
            data=[int(x,16) for x in data if x!='' and all(c in '0123456789abcdefABCDEF' for c in x)]
            rows.append((typ,t,idh,data))
    return rows
def honda_ck(idv,data):
    s=0
    x=idv
    while x: s+=x&0xF; x>>=4
    for i,b in enumerate(data):
        if i==len(data)-1: s+=b>>4
        else: s+=(b>>4)+(b&0xF)
    return (8-s)&0xF
if __name__=='__main__':
    for fn in sorted(glob.glob(D+'/*.csv')):
        rows=load(fn)
        print('=====',os.path.basename(fn),len(rows),'types',collections.Counter(r[0] for r in rows))
        by=collections.defaultdict(list)
        for typ,t,i,d in rows:
            if typ.startswith('RD'): by[i].append((t,d))
        for i in sorted(by):
            L=by[i]; ts=[x[0] for x in L]
            per=(ts[-1]-ts[0])/(len(ts)-1) if len(ts)>1 else 0
            dl=collections.Counter(len(x[1]) for x in L)
            ok=sum(1 for t,d in L if d and honda_ck(int(i,16),d)==(d[-1]&0xF))
            ctr=collections.Counter((d[-1]>>4)&3 for t,d in L if d)
            print(f"  {i} n={len(L)} per={per*1000:.1f}ms dlc={dict(dl)} ck_ok={ok}/{len(L)} first={' '.join('%02X'%b for b in L[0][1])} last={' '.join('%02X'%b for b in L[-1][1])} t0={ts[0]:.3f}")
