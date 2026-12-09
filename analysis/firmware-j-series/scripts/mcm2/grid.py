#!/usr/bin/env python3
"""grid.py : build a decoded 10 ms grid from /tmp/ana/can1.pkl -> /tmp/in2/work_mcm2/grid.pkl"""
import pandas as pd, numpy as np
df = pd.read_pickle('/tmp/ana/can1.pkl')
def s16(a, b): 
    v = a * 256 + b
    return np.where(v >= 32768, v - 65536, v)
out = {}
for i in [0x111,0x115,0x141,0x169,0x179,0x231,0x261,0x307,0x17d,0x318,0x12f,0x147]:
    s = df[df.id == i].copy()
    s['tb'] = (s.t * 100).round().astype(int)
    s = s.drop_duplicates('tb', keep='last').set_index('tb')
    for k in range(1, 9):
        out['%03X_D%d' % (i, k)] = s['D%d' % k]
g = pd.DataFrame(out).sort_index().ffill()
g.index = g.index / 100.0
def w(i, a, b, signed=True):
    x = g['%03X_D%d' % (i, a)].to_numpy().astype(int); y = g['%03X_D%d' % (i, b)].to_numpy().astype(int)
    v = x * 256 + y
    return np.where(v >= 32768, v - 65536, v) if signed else v
for i, n in [(0x111,7),(0x141,8),(0x169,8),(0x179,8),(0x231,7),(0x261,5),(0x307,5),(0x115,8),(0x17d,8),(0x318,7),(0x12f,8)]:
    for a in range(1, n, 2):
        if a + 1 <= n:
            g['%03X_W%d%d' % (i, a-1, a)] = w(i, a, a+1)
g.to_pickle('/tmp/in2/work_mcm2/grid.pkl')
print(g.shape)
