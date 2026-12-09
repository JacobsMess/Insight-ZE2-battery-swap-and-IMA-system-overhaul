"""onset.py: for each fuel-cut episode, locate the 'leaving' onset (0x173 D1 bit6 set while fc=1)
and print demand/pedal/rpm/motor values on the frame before and at the onset."""
import pandas as pd, numpy as np
g=pd.read_pickle('/tmp/ana/g1.pkl')
def s16(h,l):
    v=g[h].astype('int64')*256+g[l].astype('int64'); return v.where(v<32768,v-65536)
g['app']=g['12F_D7']; g['A']=s16('12F_D1','12F_D2'); g['B']=s16('12F_D3','12F_D4'); g['r115']=s16('115_D2','115_D3')
g['m141']=s16('141_D1','141_D2'); g['n141']=s16('141_D3','141_D4'); g['b261']=s16('261_D1','261_D2')
g['tr']=(g['173_D1']//64)%2
fc=g.fc.fillna(0).astype(int); d=fc.diff().fillna(0)
starts=g.index[d==1].tolist(); ends=g.index[d==-1].tolist()
rows=[]
for s in starts:
    e=next((x for x in ends if x>s),None)
    if e is None: continue
    w=g.loc[s+30:e]
    on=w.index[w.tr==1]
    if len(on)==0: continue
    o=on[0]; p=o-1
    # use last change of B before onset
    rows.append(dict(t_on=g.t[o],t_fc_end=g.t[e],lag=round(g.t[e]-g.t[o],2),dur=round((e-s)/100,1),
      aci=int(g.aci[p]),rpm=int(g.rpm[p]),app_prev=int(g.app[p-3]),app_on=int(g.app[o]),
      B_prev=int(g.B[p-1]),B_on=int(g.B[o]),A_prev=int(g.A[p-1]),A_on=int(g.A[o]),r115_prev=int(g.r115[p]),
      m141=int(g.m141[p]),b261=int(g.b261[p]),soc=round(g.soc[p],1)))
r=pd.DataFrame(rows); pd.set_option('display.width',250); pd.set_option('display.max_columns',30)
print(r.to_string()); r.to_csv('/tmp/in2/work_ev/onsets.csv',index=False)
