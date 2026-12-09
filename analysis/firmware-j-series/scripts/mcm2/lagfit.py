#!/usr/bin/env python3
"""lagfit.py : test 0x141 max/min = clamp(+-100Nm, Pmap(rpm,V)*9549/(10 rpm)) against the log with input lags."""
import sys; sys.path.insert(0, '/tmp/in2/work_mcm2/scripts')
import numpy as np, pandas as pd
import dmcm_model as M
g = pd.read_pickle('/tmp/in2/work_mcm2/grid.pkl').iloc[200:]
sel = np.arange(20, len(g) - 20, 7)
rpm_all = g['111_W01'].to_numpy(float); V_all = np.round(g['111_W23'].to_numpy(float) / 5)
lmax = g['141_W01'].to_numpy(float) * 2; lmin = g['141_W23'].to_numpy(float) * 2
for lag in [0, 1, 2, 3, 5, 8]:
    r = rpm_all[sel - lag]; v = V_all[sel - lag]
    mx = np.minimum(10000, M.tq(M.map2(M.assist, r, v), r)); mn = np.maximum(-10000, M.tq(M.map2(M.regen, r, v), r))
    e1 = mx - lmax[sel]; e2 = mn - lmin[sel]
    print('lag %d x10ms: max err std %.1f, |e|<=40 %.3f ; min err std %.1f, |e|<=40 %.3f' % (lag, e1.std(), (abs(e1) <= 40).mean(), e2.std(), (abs(e2) <= 40).mean()))
