#!/usr/bin/env python3
"""which_dmcm.py : compare logged 0x141 max with the J040 and J540 assist maps (95..111 V band)"""
import os, sys, importlib, numpy as np, pandas as pd
sys.path.insert(0, '/tmp/in2/work_mcm2/scripts')
g = pd.read_pickle('/tmp/in2/work_mcm2/grid.pkl').iloc[200:]
rpm = g['111_W01'].to_numpy(float); V = np.round(g['111_W23'].to_numpy(float) / 5)
lmax = g['141_W01'].to_numpy(float) * 2
m = (V > 100 * 20) & (V < 110 * 20) & (rpm > 1800) & (rpm < 3200)
idx = np.where(m)[0][::5]
for b in ['J040', 'J540']:
    os.environ['DMCM_BIN'] = '/tmp/in2/bin/1K001-RBJ-%s-M1.bin' % b
    if 'dmcm_model' in sys.modules: del sys.modules['dmcm_model']
    M = importlib.import_module('dmcm_model')
    mx = np.minimum(10000, M.tq(M.map2(M.assist, rpm[idx], V[idx]), rpm[idx]))
    e = mx - lmax[idx]
    print(b, 'n=%d mean err %.1f std %.1f median|e| %.1f' % (len(idx), e.mean(), e.std(), np.median(abs(e))))
