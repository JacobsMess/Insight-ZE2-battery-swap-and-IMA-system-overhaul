"""episodes.py: list fuel-cut episodes in /tmp/ana/g1.pkl and print signals around each exit."""
import pandas as pd, numpy as np
g=pd.read_pickle('/tmp/ana/g1.pkl')
def s16(h,l):
    v=g[h].astype('int64')*256+g[l].astype('int64'); return v.where(v<32768,v-65536)
g['p13d_01']=s16('13D_D1','13D_D2'); g['p13d_23']=s16('13D_D3','13D_D4'); g['p13d_56']=s16('13D_D6','13D_D7')
g['b4b5']=(g['13D_D5']//32)%2; g['13Db4']=g['13D_D5']; g['13Db7']=g['13D_D8']
g['r115']=s16('115_D2','115_D3')
g['t173']=(g['173_D2']//64)%2
g['p12F_45']=s16('12F_D5','12F_D6')
fc=g.fc.fillna(0).astype(int)
d=fc.diff().fillna(0)
starts=g.index[d==1].tolist(); ends=g.index[d==-1].tolist()
if fc.iloc[0]==1: starts=[0]+starts
print('episodes',len(starts))
cols=['t','rpm','aci','treq','tmax','tact','e12A','e12B','p12F_45','12F_D7','c13d','p13d_01','p13d_23','p13d_56','13Db4','13Db7','r115','soc','gear','t173']
pd.set_option('display.width',250); pd.set_option('display.max_columns',30)
for s in starts:
    e=next((x for x in ends if x>s),None)
    if e is None: continue
    dur=(e-s)*0.01
    print('\n=== FC episode %.2f-%.2f s dur %.2f s'%(g.t[s],g.t[e],dur))
    idx=[i for i in [s, s+50, e-300,e-100,e-50,e-20,e-10,e-5,e-2,e,e+5,e+20] if 0<=i<len(g)]
    print(g.loc[idx,cols].to_string())
