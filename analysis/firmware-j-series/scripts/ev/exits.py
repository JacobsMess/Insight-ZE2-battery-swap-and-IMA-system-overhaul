"""exits.py: per fuel-cut episode summary at the exit (/tmp/ana/g1.pkl, 10 ms grid).
app = 0x12F B6 = PCM RAM FFFF44C6/4 = raw ADC AN16 (APP sensor B) >> 2 (8-bit, ~19.6 mV/count)."""
import pandas as pd, numpy as np
g=pd.read_pickle('/tmp/ana/g1.pkl')
def s16(h,l):
    v=g[h].astype('int64')*256+g[l].astype('int64'); return v.where(v<32768,v-65536)
g['app']=g['12F_D7']; g['A']=s16('12F_D1','12F_D2'); g['B']=s16('12F_D3','12F_D4')
g['r115']=s16('115_D2','115_D3'); g['b4b5']=(g['13D_D5']//32)%2
fc=g.fc.fillna(0).astype(int); d=fc.diff().fillna(0)
starts=g.index[d==1].tolist(); ends=g.index[d==-1].tolist()
rows=[]
for s in starts:
    e=next((x for x in ends if x>s),None)
    if e is None: continue
    w=g.loc[s:e-1]
    base=int(w.app.iloc[:max(1,len(w)//2)].median())
    # first index in the episode where app rises >= base+2
    rise=w.index[w.app>=base+2]
    trise=(g.t[rise[0]]-g.t[e]) if len(rise) else np.nan
    rows.append(dict(t_start=g.t[s],dur=round((e-s)*0.01,2),aci_frac=round(w.aci.mean(),2),
        rpm_end=int(g.rpm[e-1]),rpm_min=int(w.rpm.min()),app_base=base,app_at_exit=int(g.app[e]),app_max_in=int(w.app.max()),
        t_app_rise_before_exit=round(trise,2) if trise==trise else None,
        A_end=int(g.A[e-1]),B_end=int(g.B[e-1]),B_exit=int(g.B[e+2]),r115_end=int(g.r115[e-1]),
        b4b5_min=int(w.b4b5.min()),soc=round(g.soc[e],1),c13d_min=int(w.c13d.min())))
r=pd.DataFrame(rows); pd.set_option('display.width',250); pd.set_option('display.max_columns',30)
print(r.to_string())
r.to_csv('/tmp/in2/work_ev/exits.csv',index=False)
print('\napp at rest overall:',g.app[g.rpm>0].value_counts().head(8).to_dict())
