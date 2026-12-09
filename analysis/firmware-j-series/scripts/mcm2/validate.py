#!/usr/bin/env python3
"""validate.py : steady-state validation of 0x141 max/min = clamp(+-100 Nm, P_map(rpm,V)*9549/(10*rpm)) / 2 (0.02 Nm)
Uses DMCM_BIN (default J040, which fits the logged car best)."""
import os, sys
os.environ.setdefault('DMCM_BIN', '/tmp/in2/bin/1K001-RBJ-J040-M1.bin')
sys.path.insert(0, '/tmp/in2/work_mcm2/scripts')
import numpy as np, pandas as pd
import dmcm_model as M
g = pd.read_pickle('/tmp/in2/work_mcm2/grid.pkl').iloc[200:]
rpm = g['111_W01'].to_numpy(float); V = np.round(g['111_W23'].to_numpy(float) / 5)
r = pd.Series(rpm)
steady = ((r.rolling(11, center=True).max() - r.rolling(11, center=True).min()) <= 6).to_numpy()
lmax = g['141_W01'].to_numpy(float); lmin = g['141_W23'].to_numpy(float)
idx = np.where(steady)[0][::3]
mx = np.minimum(10000, M.tq(M.map2(M.assist, rpm[idx], V[idx]), rpm[idx])) / 2
mn = np.maximum(-10000, M.tq(M.map2(M.regen, rpm[idx], V[idx]), rpm[idx])) / 2
e1 = mx - lmax[idx]; e2 = mn - lmin[idx]
print(os.path.basename(M.BIN), 'steady points:', len(idx))
for n, e in (('max', e1), ('min', e2)):
    print('%s err (0.02 Nm): mean %.1f std %.1f  |e|<=10 (0.2 Nm) %.3f  |e|<=25 (0.5 Nm) %.3f' % (n, e.mean(), e.std(), (abs(e) <= 10).mean(), (abs(e) <= 25).mean()))
df = pd.DataFrame(dict(t=g.index[idx], rpm=rpm[idx], V=V[idx] / 20, soc=g['231_W23'].to_numpy(float)[idx] / 100,
                       P179dis=g['179_W23'].to_numpy(float)[idx], P179chg=g['179_W01'].to_numpy(float)[idx],
                       max_log=lmax[idx], max_mod=mx.round(0), min_log=lmin[idx], min_mod=mn.round(0)))
# pick representative operating points
pts = []
for vlo, vhi in ((84, 95), (95, 105), (105, 112), (112, 120), (120, 132)):
    for rlo, rhi in ((0, 1), (700, 1000), (1000, 1300), (1300, 1800), (1800, 2500)):
        s = df[(df.V >= vlo) & (df.V < vhi) & (df.rpm >= rlo) & (df.rpm < rhi)]
        if len(s): pts.append(s.iloc[len(s) // 2])
out = pd.DataFrame(pts)
pd.set_option('display.width', 200)
print(out.to_string(index=False))
out.to_csv('/tmp/in2/work_mcm2/validation_points.csv', index=False)
