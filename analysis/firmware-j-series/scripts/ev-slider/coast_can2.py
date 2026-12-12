"""Coast vs EV rpm by speed band, coast episodes. usage: coast_can2.py synced/can2_fcan_hds_signals_10Hz.csv"""
import sys
import pandas as pd, numpy as np
d=pd.read_csv(sys.argv[1])
d['ped']=d['Accelerator_13A.AcceleratorRaw']; d['brk']=d['Powertrain_17C.BrakeSwitch']
d['v']=d['VehicleSpeed_158.VehicleSpeed']; d['rpm']=d['Powertrain_17C.EngineSpeed']
d['fc']=d['fuel_cut'].ffill()
d['D']=d['GearboxCVT_191.SelectedD']
m=(d.v>5)&(d.D==1)
d['state']=np.where(~m,'-',np.where((d.fc==1)&(d.torque_target_Nm>3)&(d.ped>0),'EV',np.where((d.fc==1)&(d.ped==0),'coastFC',np.where(d.ped==0,'coastFueled','drive'))))
d['state']=np.where((d.state!='-')&(d.brk==1),d.state+'+brk',d.state)
print(d.state.value_counts())
d['vb']=(d.v//10)*10
for s in ['EV','coastFC','coastFC+brk','coastFueled','coastFueled+brk','drive']:
    g=d[d.state==s].groupby('vb').agg(n=('rpm','size'),rpm=('rpm','median'),tq=('torque_target_Nm','median'),ped=('ped','median'))
    print(s);print(g.T.to_string())
# coast fuel-cut episodes
d['seg']=(d.state!=d.state.shift()).cumsum()
ep=d[d.state.isin(['coastFC','coastFueled'])].groupby('seg').agg(st=('state','first'),t0=('t','first'),t1=('t','last'),v0=('v','first'),v1=('v','last'),r0=('rpm','first'),r1=('rpm','last'),tq=('torque_target_Nm','median'),nxt=('seg','last'))
ep['dur']=ep.t1-ep.t0
ep['next']=[d[d.seg==s+1].state.iloc[0] if (d.seg==s+1).any() else '' for s in ep.index]
print(ep[ep.dur>=1].to_string())
print('---SOC by state')
for s in ['coastFC','coastFueled']:
    x=d[d.state==s]; print(s, x.soc_pct.describe()[['min','25%','50%','75%','max']].round(1).to_dict(), 'coolant',x.coolant_C.median())
x=d[d.state=='coastFueled']; print(pd.crosstab(x.soc_pct>=45, x.v>=22))
y=d[d.state=='coastFC']; print(pd.crosstab(y.soc_pct>=45, y.v>=22))
