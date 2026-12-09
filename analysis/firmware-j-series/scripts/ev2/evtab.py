"""evtab.py: per EV episode (0x173 D2 bit7 = 7154 all-cylinder idle) in the I-CAN log /tmp/ana/can1.pkl:
entry/exit time, duration, rpm, APP-B (0x12F B6), demand 58B2 (0x12F B2B3), SOC (0x231 B2B3 = RAM 4646),
0x115 torque request, MCM 0x141 max torque, and the firmware EV power budget
  P_allow = table 1BE6C(VSS, SOC) [W]  (flat in VSS: 3000 W <=60 %, 6000 W @70 %, 8000 W @80 %)
  T_allow = 477.4*P/rpm  [0.02 Nm]   (0x82F76, K = 9778*50/1024)
  thr     = T_allow + friction 1AE3C(rpm)  (= 5838 in 0x86ACA; hysteresis -500)
Also the 0x173 D1 flags at exit and the exit cause guess."""
import pandas as pd, numpy as np
c=pd.read_pickle('/tmp/ana/can1.pkl')
def fr(i): 
    f=c[c.id==i].reset_index(drop=True); return f
a=fr(0x173); p=fr(0x12F); s=fr(0x231); q=fr(0x115); m=fr(0x141)
def s16(h,l): v=h.astype(int)*256+l.astype(int); return v.where(v<32768,v-65536)
p['dem']=s16(p.D3,p.D4); p['app']=p.D7.astype(int)
s['soc']=(s.D3.astype(int)*256+s.D4.astype(int))
q['treq']=s16(q.D2,q.D3)
# rpm: use g1 grid
g=pd.read_pickle('/tmp/ana/g1.pkl')[['t','rpm']]
def at(df,col,t):
    i=np.searchsorted(df.t.values,t)-1; return df[col].values[max(i,0)]
def interp(x,xs,ys): return float(np.interp(x,xs,ys))
def p_allow(soc): return interp(soc,[4000,4500,6000,7000,8000],[3000,3000,3000,6000,8000])
def fric(rpm): return interp(rpm,[500,1000,1500,2000,2500,3000,3500,4000,5000,6000],[-207,-230,-255,-290,-325,-360,-400,-445,-550,-665])
aci=(a.D2.astype(int)&0x80)>0
d=aci.astype(int).diff().fillna(0)
st=a.t[d==1].values; en=a.t[d==-1].values
rows=[]
for t0 in st:
    t1=en[en>t0][0] if (en>t0).any() else a.t.iloc[-1]
    w=p[(p.t>=t0)&(p.t<t1)]
    rpm=at(g,'rpm',t1-0.05); soc=at(s,'soc',t1-0.05)
    P=p_allow(soc); T=477.4*P/max(rpm,1); thr=T+fric(rpm)
    # exit onset = first 714E (D1 bit6) after t0-0.5
    on=a[(a.t>t0)&(a.t<=t1+0.05)&((a.D1.astype(int)&0x40)>0)].t
    ton=on.values[0] if len(on) else t1
    rows.append(dict(t_in=round(t0,2),t_out=round(t1,2),dur=round(t1-t0,2),app_in=int(at(p,'app',t0)),
        app_max=int(w.app.max()) if len(w) else -1,app_exit=int(at(p,'app',ton+0.02)),dem_exit=int(at(p,'dem',ton+0.02)),
        dem_max_hold=int(w[w.t<ton-0.05].dem.max()) if len(w[w.t<ton-0.05]) else -1,
        rpm=int(rpm),soc=round(soc/100,1),P_allow=int(P),T_allow=int(T),thr=int(thr),
        treq_exit=int(at(q,'treq',ton-0.02)),d1_exit=int(at(a,'D1',ton+0.005))))
r=pd.DataFrame(rows); pd.set_option('display.width',250)
print(r.to_string())
r.to_csv('/tmp/in2/work_ev2/ev_episodes_can1.csv',index=False)
