"""seq.py: print every change of 0x173 D1/D2 (+APP-B, rpm, 12F B2B3, fc) in the raw I-CAN log."""
import pandas as pd
c=pd.read_pickle('/tmp/ana/can1.pkl')
a=c[c.id==0x173][['t','D1','D2']].reset_index(drop=True)
p=c[c.id==0x12F][['t','D3','D4','D7']].reset_index(drop=True)
p['dem']=(p.D3*256+p.D4).where(p.D3<128,p.D3*256+p.D4-65536)
import numpy as np
pi=np.searchsorted(p.t.values,a.t.values)-1
a['app']=p.D7.values[pi]; a['dem']=p.dem.values[pi]
ch=a[(a.D1.diff()!=0)|(a.D2.diff()!=0)]
pd.set_option('display.width',200)
print(ch.to_string(max_rows=2000))
