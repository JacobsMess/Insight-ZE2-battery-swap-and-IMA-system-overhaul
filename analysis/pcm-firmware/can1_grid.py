import sys
import pandas as pd, numpy as np
f=pd.read_pickle('sys.argv[1]')
f=f[~f.ext]
grid=np.arange(0,f.t.max(),0.01)
out={'t':grid}
for i,g in f.groupby('id'):
    g=g.sort_values('t')
    idx=np.searchsorted(g.t.values,grid,side='right')-1
    idx[idx<0]=0
    for k in range(1,int(g.len.max())+1):
        out['%03X_D%d'%(i,k)]=pd.to_numeric(g['D%d'%k],errors='coerce').fillna(0).astype(int).values[idx]
G=pd.DataFrame(out)
def s16(a,b): v=G[a].astype(int)*256+G[b].astype(int); return np.where(v>=32768,v-65536,v)
G['rpm']=G['17D_D1']*256+G['17D_D2']; G['fc']=G['17D_D3']&1; G['aci']=(G['173_D2']//128)%2
G['treq']=s16('115_D2','115_D3')*0.02; G['tmax']=s16('141_D1','141_D2')*0.02; G['tact']=s16('141_D5','141_D6')*0.02
G['V']=(G['111_D3']*256+G['111_D4'])*0.01; G['soc']=(G['231_D3']*256+G['231_D4'])*0.01
G['pw']=s16('169_D1','169_D2'); G['e12A']=s16('12F_D1','12F_D2'); G['e12B']=s16('12F_D3','12F_D4')
G['b179a']=s16('179_D1','179_D2'); G['b179b']=s16('179_D3','179_D4')
G['c13d']=s16('13D_D1','13D_D2'); G['gear']=G['13D_D5']//32
G.to_pickle('sys.argv[2]'); print(G.shape)
