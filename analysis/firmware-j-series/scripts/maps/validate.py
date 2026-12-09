"""validate.py: compare PCM map predictions with the I-CAN log (/tmp/ana/g1.pkl, 10 ms grid).
Checks: (1) 0x115 mode byte usage; (2) power->torque chain (82E44 efficiency map + 82F76 P/n)
applied to logged battery power 0x169 B0B1 vs logged 0x115 request; (3) 0x141 max vs PCM assist
power-ceiling table 0x18250 converted to torque; (4) SOC-high cruise assist 58EA*58EE;
(5) idle (0x22) charge power vs SOC-band constants; (6) decel/fuel-cut regen power."""
import sys,numpy as np,pandas as pd
sys.path.insert(0,'/tmp/in2/work_maps/scripts'); import tables as T
G=pd.read_pickle('/tmp/ana/g1.pkl')
G['mrpm']=(G['111_D1']&0x7f)*256+G['111_D2']
G['v005']=(G['111_D3']*256+G['111_D4'])/5.0       # 0x462A units (0.05 V) = B2B3/5
G['app']=G['12F_D7']
def interp1(d,x,u16=False):
    r=T.t1(d); y=[v+65536 if (u16 and v<0) else v for v in r['y']]; return np.interp(x,r['x'],y)
def interp2(d,x1,x2):
    r=T.t2(d); X1=np.array(r['x1'],float); X2=np.array(r['x2'],float); Z=np.array(r['z'],float)
    # emulate clamp + linear interpolation (duplicate breakpoints collapse)
    def ax(X,x):
        x=np.clip(x,X[0],X[-1]); i=np.searchsorted(X,x,side='right')-1; i=np.clip(i,0,len(X)-2)
        while i>0 and X[i+1]==X[i]: i-=1
        f=0 if X[i+1]==X[i] else (x-X[i])/(X[i+1]-X[i]); return i,np.clip(f,0,1)
    i1,f1=ax(X1,x1); i2,f2=ax(X2,x2)
    z0=Z[i2,i1]*(1-f1)+Z[i2,i1+1]*f1; z1=Z[i2+1,i1]*(1-f1)+Z[i2+1,i1+1]*f1
    return z0*(1-f2)+z1*f2
VAX=[1680,2234,2680]; EFF=[0x17e98,0x17eac,0x17ec0]
def eff(P,n,V):   # 0x82E44: battery power (W) -> shaft power (W), by voltage band
    if V<=VAX[0]: return interp2(EFF[0],n,P)
    if V>=VAX[-1]: return interp2(EFF[-1],n,P)
    k=1 if V<VAX[1] else 2
    a=interp2(EFF[k-1],n,P); b=interp2(EFF[k],n,P); return a+(b-a)*(V-VAX[k-1])/(VAX[k]-VAX[k-1])
def p2t(P,n,hi=5000,lo=-5000):   # 0x82F76
    if n==0: return hi if P>0 else (lo if P<0 else 0)
    return float(np.clip(9778*50*P/(n*1024.0),lo,hi))
out=[]
print('== (1) 0x115 B0 modes'); print(G['115_D1'].map({33:'0x21 start',34:'0x22 idle',35:'0x23 stop',64:'0x40 drive'}).value_counts().to_string())
# (2) chain check on steady points (request ~ actual, 0.5 s stable)
S=G.iloc[::25].copy()
S=S[(S.mrpm>600)&(abs(S.treq-S.tact)<1.0)&(S['115_D1'].isin([34,64]))]
pred=[p2t(eff(p,n,v),n)*0.02 for p,n,v in zip(S.pw,S.mrpm,S.v005)]
S['t_from_pw']=pred; e=S.t_from_pw-S.treq
print('\n== (2) torque predicted from logged battery power 0x169 B0B1 via eff map 0x17E98.. + P/n (0x82F76)')
print('points %d  mean err %.2f Nm  median |err| %.2f Nm  corr %.3f'%(len(S),e.mean(),e.abs().median(),np.corrcoef(S.t_from_pw,S.treq)[0,1]))
for lo,hi in [(-100,-30),(-30,-10),(-10,-2),(-2,2),(2,10),(10,100)]:
    m=(S.treq>=lo)&(S.treq<hi)
    if m.sum(): print('  treq %4d..%4d Nm: n=%5d  mean treq %7.2f  mean pred %7.2f'%(lo,hi,m.sum(),S.treq[m].mean(),S.t_from_pw[m].mean()))
A=G['231_D5']*256+G['231_D6']
print('  0x231 B4B5 (PCM 4648 -> filtered 572A, clamp 0..2000): median %d, p10 %d, p90 %d'%(A.median(),A.quantile(.1),A.quantile(.9)))
S['acc']=(G['231_D5']*256+G['231_D6']).reindex(S.index).clip(0,2000)
S['t_from_pw_minus_acc']=[p2t(eff(p-a,n,v),n)*0.02 for p,a,n,v in zip(S.pw,S.acc,S.mrpm,S.v005)]
e2=S.t_from_pw_minus_acc-S.treq
print('  with 0x231 B4B5 subtracted (motor electrical power = battery power - 0x231 B4B5): mean err %.2f Nm, median |err| %.2f Nm, corr %.3f'%(e2.mean(),e2.abs().median(),np.corrcoef(S.t_from_pw_minus_acc,S.treq)[0,1]))
S[['t','115_D1','mrpm','v005','pw','acc','treq','t_from_pw','t_from_pw_minus_acc']].to_csv('/tmp/in2/work_maps/val_chain.csv',index=False)
# (3) 0x141 max vs PCM ceiling table 0x18250 (power vs motor rpm) -> torque
M=G.iloc[::50]; M=M[M.mrpm>400]
pc=np.array([p2t(interp1(0x18250,n),n,5000,0)*0.02 for n in M.mrpm])
print('\n== (3) 0x141 B0B1 (max available) vs PCM assist-power ceiling 0x18250 converted to torque')
for lo,hi in [(500,900),(900,1200),(1200,1600),(1600,2000),(2000,2500)]:
    m=(M.mrpm>=lo)&(M.mrpm<hi)
    if m.sum(): print('  mrpm %4d..%4d: 0x141 max mean %6.1f (p95 %6.1f) Nm | PCM 575C %6.1f Nm'%(lo,hi,M.tmax[m].mean(),M.tmax[m].quantile(.95),pc[m.values].mean()))
# (4) SOC-high cruise assist: 58EA(rpm,MAP) * 58EE(SOC)
H=G[(G['115_D1']==64)&(G.soc>70)&(G.fc==0)&(G.app>=40)].iloc[::20]
if len(H):
    lo=[interp2(0x1b2a0,n,-3000)*interp1(0x1b268,s*100,True)/32768*0.02 for n,s in zip(H.rpm,H.soc)]
    hi=[interp2(0x1b2a0,n,0)*interp1(0x1b268,s*100,True)/32768*0.02 for n,s in zip(H.rpm,H.soc)]
    H=H.assign(pred_lightload=lo,pred_highload=hi)
    print('\n== (4) SOC>70%% cruise assist (0x40, fuel on, APP>=40): n=%d'%len(H))
    print(H[['t','rpm','soc','app','treq','pred_lightload','pred_highload']].iloc[::max(1,len(H)//12)].round(2).to_string(index=False))
# (5) idle mode 0x22 steady charge power
I=G[(G['115_D1']==34)&(G.rpm>800)]
print('\n== (5) idle 0x22: SOC %.1f..%.1f %%; battery power 0x169 B0B1 median %d W (p10 %d, p90 %d); treq median %.2f Nm'%(I.soc.min(),I.soc.max(),I.pw.median(),I.pw.quantile(.1),I.pw.quantile(.9),I.treq.median()))
# (6) fuel-cut decel in drive, pedal released
D=G[(G['115_D1']==64)&(G.fc==1)&(G.app<=25)&(G.treq<0)]
pm=D.treq/0.02*D.rpm/477.46
print('\n== (6) fuel-cut, pedal released, regen: n=%d  shaft power median %.0f W (p10 %.0f, p90 %.0f); treq median %.1f Nm min %.1f'%(len(D),pm.median(),pm.quantile(.1),pm.quantile(.9),D.treq.median(),D.treq.min()))
E2=G[(G['115_D1']==64)&(G.fc==1)&(G.treq>0)]
print('   fuel-cut with motor drive (EV, 592C>0): n=%d treq median %.1f Nm max %.1f'%(len(E2),E2.treq.median(),E2.treq.max()))
# (4b) steady positive-assist segments at SOC>70 %: 1 s windows with treq std < 0.5 Nm and treq > 5 Nm
W=G[(G['115_D1']==64)&(G.fc==0)&(G.soc>70)].copy()
W['blk']=(W.t//1).astype(int)
agg=W.groupby('blk').agg(t=('t','first'),rpm=('rpm','mean'),soc=('soc','mean'),treq=('treq','mean'),sd=('treq','std'),app=('app','mean'),n=('t','size'))
agg=agg[(agg.n>=90)&(agg.sd<0.5)&(agg.treq>5)]
if len(agg):
    agg['pred_lo']=[interp2(0x1b2a0,n,-3000)*interp1(0x1b268,s*100,True)/32768*0.02 for n,s in zip(agg.rpm,agg.soc)]
    agg['pred_hi']=[interp2(0x1b2a0,n,0)*interp1(0x1b268,s*100,True)/32768*0.02 for n,s in zip(agg.rpm,agg.soc)]
    inb=((agg.treq>=agg.pred_lo-1)&(agg.treq<=agg.pred_hi+1)).mean()
    print('\n== (4b) steady assist seconds at SOC>70%%: n=%d; fraction within [light-load-1, high-load+1] Nm band: %.0f%%'%(len(agg),100*inb))
    print(agg[['t','rpm','soc','app','treq','pred_lo','pred_hi']].round(2).head(15).to_string(index=False))
# (5b) idle 0x22: request vs torque(57A0 - 572A) with 57A0 = 0 (no idle charge), per SOC bin
I=G[(G['115_D1']==34)&(G.rpm>800)&(abs(G.treq-G.tact)<1)].iloc[::10].copy()
I['acc']=(I['231_D5']*256+I['231_D6']).clip(0,2000)
I['pred0']=[p2t(eff(-a,n,v),n)*0.02 for a,n,v in zip(I.acc,I.mrpm,I.v005)]
I['P_target_implied']=I.pw-I.acc
I['socbin']=pd.cut(I.soc,[0,25.01,30,39,42,45,50,70,100])
print('\n== (5b) idle 0x22 by SOC: logged treq vs torque(0 W - 0x231 B4B5) and implied battery target')
print(I.groupby('socbin',observed=True).agg(n=('t','size'),rpm=('rpm','mean'),acc=('acc','mean'),pw=('pw','mean'),treq=('treq','mean'),pred_0W=('pred0','mean')).round(2).to_string())
