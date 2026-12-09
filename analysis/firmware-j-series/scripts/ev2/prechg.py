"""prechg.py: for each EV exit onset (0x173 D1 bit6 rising while D2 bit7 set), list every byte of every I-CAN frame
that changes in the 150 ms before the onset (or within +10 ms), with old->new values. Then count per byte."""
import pandas as pd, numpy as np, collections
c=pd.read_pickle('/tmp/ana/can1.pkl')
a=c[c.id==0x173].reset_index(drop=True)
d1=a.D1.astype(int); d2=a.D2.astype(int); p1=d1.shift(1,fill_value=0); p2=d2.shift(1,fill_value=0)
on=a[((d1&0x40)>0)&((p1&0x40)==0)&((p2&0x80)>0)].t.values
print('exit onsets:',len(on), np.round(on,2))
cnt=collections.Counter(); ex=collections.defaultdict(list)
for t0 in on:
    w=c[(c.t>t0-0.15)&(c.t<t0+0.012)]
    for fid,g in w.groupby('id'):
        prev=c[(c.id==fid)&(c.t<=t0-0.15)].tail(1)
        if prev.empty: continue
        g=pd.concat([prev,g])
        for b in ['D1','D2','D3','D4','D5','D6','D7','D8']:
            v=g[b].values
            if (np.diff(v.astype(int))!=0).any():
                cnt[(hex(fid),b)]+=1; ex[(hex(fid),b)].append('%d->%d'%(v[0],v[-1]))
for k,n in cnt.most_common(40): print(k,n,ex[k][:8])
