import openpyxl,collections,sys
sys.path.insert(0,'/tmp/in2/work_forum/scripts')
from hch2 import honda_ck
wb=openpyxl.load_workbook('/tmp/in2/ba087e56-IMACAN_ALL_IDS_190221.xlsx',read_only=True,data_only=True)
ws=wb.worksheets[0]
rows=[];hdr=False;bad=0
def hx(v):
    if v is None: return None
    if isinstance(v,float): v=str(int(v))
    v=str(v).strip()
    if v=='' : return None
    return int(v,16)
for r in ws.iter_rows(values_only=True):
    if r[0]=='TYPE': hdr=True; continue
    if not hdr or not r[0] or not str(r[0]).startswith(('RD','EF','TD')): continue
    typ=r[0]; t=r[1]
    idv=r[2]; idh=str(int(idv)) if isinstance(idv,float) else str(idv)
    try: data=[hx(x) for x in r[3:11]]
    except Exception as e: bad+=1; continue
    data=[x for x in data if x is not None]
    rows.append((typ,t,idh.upper(),data))
with open('/tmp/in2/work_forum/crz_allids.csv','w') as f:
    for typ,t,i,d in rows: f.write(f"{typ},{t},{i},{' '.join('%02X'%b for b in d)}\n")
print('rows',len(rows),'bad',bad, collections.Counter(r[0] for r in rows))
by=collections.defaultdict(list)
for typ,t,i,d in rows:
    if typ.startswith('RD'): by[i].append((t,d))
for i in sorted(by):
    L=by[i]; ts=[x[0] for x in L]
    per=(ts[-1]-ts[0])/(len(ts)-1) if len(ts)>1 else 0
    ok=sum(1 for t,d in L if d and honda_ck(int(i,16),d)==(d[-1]&0xF))
    dl=collections.Counter(len(x[1]) for x in L)
    print(f"  {i} n={len(L)} per={per*1000:.1f}ms dlc={dict(dl)} ck_ok={ok}/{len(L)} t0={ts[0]} first={' '.join('%02X'%b for b in L[0][1])} last={' '.join('%02X'%b for b in L[-1][1])}")
