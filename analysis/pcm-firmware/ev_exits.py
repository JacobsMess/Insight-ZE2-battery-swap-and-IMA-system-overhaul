import sys
import pandas as pd, numpy as np
G=pd.read_pickle('sys.argv[1]')
fc=G.fc.values; t=G.t.values
# EV episodes: fc=1 and treq>2 and rpm>500 for >=0.5s
ev=(fc==1)&(G.treq.values>2)&(G.rpm.values>500)
# find runs of fc==1 containing ev
runs=[];i=0;n=len(fc)
while i<n:
    if fc[i]:
        j=i
        while j<n and fc[j]: j+=1
        if ev[i:j].sum()>=50: runs.append((i,j))
        i=j
    else: i+=1
print(len(runs),'fuel-cut runs with EV')
bytecols=[c for c in G.columns if '_D' in c and not c.startswith(('17D_D3',))]
# which bytes change within the 300 ms before exit in most episodes
from collections import Counter
cnt=Counter(); lead=Counter()
for i,j in runs:
    w0,w1=j-40,j+2
    for c in bytecols:
        seg=G[c].values[w0:w1]
        base=G[c].values[j-150:j-40]
        if len(set(base))==1 and seg[0]==base[0] and len(set(seg))>1:
            cnt[c]+=1
print(cnt.most_common(30))
for i,j in runs:
    r=G.iloc[j-1]
    print(f"t={t[i]:6.1f}-{t[j]:6.1f} vid {t[j]+91:6.1f} rpm_exit {r.rpm:5.0f} treq {r.treq:5.1f} tmax {r.tmax:5.1f} V {r.V:5.1f} soc {r.soc:5.1f} 12F {r.e12A}/{r.e12B} 13D {r.c13d} gear {r.gear} 147D4 {r['147_D4']} 173 {int(r['173_D1']):02x} {int(r['173_D2']):02x} {int(r['173_D3']):02x} 14B {int(r['14B_D1']):02x} 318 {r['318_D1']},{r['318_D2']},{r['318_D3']}")
