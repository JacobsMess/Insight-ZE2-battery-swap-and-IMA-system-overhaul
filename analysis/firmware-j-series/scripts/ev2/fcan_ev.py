"""fcan_ev.py: EV episodes in the F-CAN/HDS 10 Hz log (can2): fuel_cut=1, rpm>500, torque_target>0.
Prints the signals around each episode (speed, pedal 0x13A, throttle 0x136, rpm, torque, SOC)."""
import pandas as pd, numpy as np
f='/home/user/insight-ze2-battery-swap-and-ima-system-overhaul/analysis/drive-logs-2026-12-01/synced/can2_fcan_hds_signals_10Hz.csv'
d=pd.read_csv(f)
d=d.rename(columns={'VehicleSpeed_158.VehicleSpeed':'v158','Accelerator_13A.AcceleratorRaw':'app13a','Throttle_136.ThrottleRaw':'thr136',
  'Powertrain_17C.EngineSpeed':'rpm17c','Powertrain_17C.BrakeSwitch':'brk','IMAGauge_1CF.GaugeMode':'gmode','GearboxCVT_191.SelectedD':'D'})
cols=['t','video_t','v158','vss_kph','rpm17c','app13a','thr136','throttle_raw','fuel_cut','torque_target_Nm','torque_max_avail_Nm','soc_pct','brk','gmode']
d['ev']=((d.fuel_cut.fillna(0)>0)&(d.rpm17c>500)&(d.torque_target_Nm>0)).astype(int)
pd.set_option('display.width',250)
ed=d.ev.diff().fillna(0)
st=d.index[ed==1]; en=d.index[ed==-1]
print('EV-like samples',d.ev.sum(),'episodes',len(st))
for s in st:
    e=en[en>s][0] if (en>s).any() else len(d)-1
    print(d.loc[s-15:e+8,cols].to_string()); print()
d.to_pickle('/tmp/in2/work_ev2/can2_10hz.pkl')
# summary per episode
rows=[]
for s in st:
    e=en[en>s][0] if (en>s).any() else len(d)-1
    w=d.loc[s:e-1]
    rows.append(dict(t_in=d.t[s],t_out=d.t[e],dur=round(d.t[e]-d.t[s],1),v_in=round(d.v158[s],1),v_out=round(d.v158[e],1),
        app13a_in=int(d.app13a[s]),app13a_max=int(w.app13a.max()),app13a_out=int(d.app13a[e]),pedal_pct_out=round(d.app13a[e]/2.55,1),
        thr136_out=int(d.thr136[e]),rpm_out=int(d.rpm17c[e]),tq_max=round(w.torque_target_Nm.max(),1),soc=d.soc_pct[e]))
print(pd.DataFrame(rows).to_string())
pd.DataFrame(rows).to_csv('/tmp/in2/work_ev2/ev_episodes_can2.csv',index=False)
