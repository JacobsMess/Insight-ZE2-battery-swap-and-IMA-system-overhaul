"""around.py t0 t1 [step]: print key signals between t0 and t1 seconds from /tmp/ana/g1.pkl"""
import sys,pandas as pd
g=pd.read_pickle('/tmp/ana/g1.pkl')
def s16(h,l):
    v=g[h].astype('int64')*256+g[l].astype('int64'); return v.where(v<32768,v-65536)
g['app']=g['12F_D7']; g['A']=s16('12F_D1','12F_D2'); g['B']=s16('12F_D3','12F_D4'); g['r115']=s16('115_D2','115_D3')
g['m141']=s16('141_D1','141_D2'); g['a141']=s16('141_D5','141_D6'); g['l261']=s16('261_D1','261_D2')
g['p12F45']=s16('12F_D5','12F_D6'); g['c13d']=s16('13D_D1','13D_D2'); g['13D4']=g['13D_D5']
g['173D1']=g['173_D1']; g['173D2']=g['173_D2']
t0,t1=float(sys.argv[1]),float(sys.argv[2]); st=int(sys.argv[3]) if len(sys.argv)>3 else 5
w=g[(g.t>=t0)&(g.t<=t1)].iloc[::st]
pd.set_option('display.width',250)
print(w[['t','rpm','fc','aci','173D1','173D2','app','A','B','p12F45','c13d','13D4','r115','m141','a141','l261','soc','pw']].to_string(index=False))
