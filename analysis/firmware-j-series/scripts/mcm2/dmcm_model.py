#!/usr/bin/env python3
"""dmcm_model.py : re-implementation of the DMCM 1K001 J540 0x141 max/min chain (0x5314c + 0x5e0b4..0x5e216)
and validation against /tmp/in2/work_mcm2/grid.pkl (built by grid.py).
Usage: python3 -I dmcm_model.py [BIN] """
import sys, struct, numpy as np, pandas as pd
import os
BIN = os.environ.get('DMCM_BIN', '/tmp/in2/bin/1K001-RBJ-J540-M1.bin')
d = open(BIN, 'rb').read(); B = 0x10000
def rd(a, n, t):
    o = a - B
    if t == 0x02: return np.array([struct.unpack_from('<H', d, o+2*i)[0] for i in range(n)], float)
    return np.array([struct.unpack_from('<h', d, o+2*i)[0] for i in range(n)], float)
def h16(a): return struct.unpack_from('<h', d, a-B)[0]
def desc(a):
    nx, tx, ny, ty, tz = d[a-B:a-B+5]
    px, py, pz = struct.unpack_from('<III', d, a-B+8)
    return rd(px, nx, tx), rd(py, ny, ty), rd(pz, nx*ny, tz).reshape(ny, nx)
def interp1(xs, x):
    # firmware: clamp outside, linear inside; duplicate breakpoints handled by np.interp
    return np.interp(x, xs, np.arange(len(xs)))
def map2(dsc, x, y):
    xs, ys, z = dsc
    x = np.clip(x, xs[0], xs[-1]); y = np.clip(y, ys[0], ys[-1])
    # bilinear with clamping
    out = np.empty(np.broadcast(x, y).shape)
    xb = np.broadcast_to(x, out.shape); yb = np.broadcast_to(y, out.shape)
    for k in np.ndindex(out.shape):
        xv, yv = xb[k], yb[k]
        i = min(max(np.searchsorted(xs, xv, 'right') - 1, 0), len(xs) - 2)
        j = min(max(np.searchsorted(ys, yv, 'right') - 1, 0), len(ys) - 2)
        fx = 0 if xs[i+1] == xs[i] else (xv - xs[i]) / (xs[i+1] - xs[i])
        fy = 0 if ys[j+1] == ys[j] else (yv - ys[j]) / (ys[j+1] - ys[j])
        fx = min(max(fx, 0), 1); fy = min(max(fy, 0), 1)
        a = z[j, i] + (z[j, i+1] - z[j, i]) * fx
        b = z[j+1, i] + (z[j+1, i+1] - z[j+1, i]) * fx
        out[k] = a + (b - a) * fy
    return out
J540 = 'J540' in BIN
A_ASSIST = 0x1a1a8 if J540 else 0x18ae8
A_REGEN = 0x1a1bc if J540 else 0x18afc
assist = desc(A_ASSIST); regen = desc(A_REGEN)
# 3-D battery->shaft power maps (J540 addresses)
VBP = rd(0x1897c, 3, 0x66)
EFF = [desc(struct.unpack_from('<I', d, 0x1a1d0 - B + 4*i)[0]) for i in range(3)] if J540 else None
CLAMP_MAX = h16(0x1a3e0); CLAMP_MIN = h16(0x1a3e2)
def tq(P, rpm):
    """P[W] -> 0.01 Nm, as 0x533a0: P*9549/(rpm*10), sat16"""
    rpm = np.asarray(rpm, float)
    t = np.where(rpm > 0, P * 9549.0 / np.maximum(rpm * 10, 1), P * 9549.0)
    return np.clip(t, -32768, 32767)
def batt2shaft(rpm, P, V):
    r = [map2(e, rpm, P) for e in EFF]
    V = np.asarray(V, float)
    return np.where(V <= VBP[0], r[0], np.where(V >= VBP[2], r[2],
           np.where(V < VBP[1], r[0] + (r[1]-r[0])*(V-VBP[0])/(VBP[1]-VBP[0]), r[1] + (r[2]-r[1])*(V-VBP[1])/(VBP[2]-VBP[1]))))
def model(rpm, V005, Pdis, Pchg, Tlim_temp=10000, Tlim_therm=(10000, -10000)):
    """returns (max, min, parts) in 0.01 Nm before the 4404 gain (V>73.8 V, ramp=1, no overspeed)"""
    Ta = tq(map2(assist, rpm, V005), rpm)
    Tr = tq(map2(regen, rpm, V005), rpm)
    Tba = tq(batt2shaft(rpm, Pdis, V005), rpm)
    Tbr = tq(batt2shaft(rpm, Pchg, V005), rpm)
    mx = np.minimum.reduce([np.full_like(Ta, CLAMP_MAX), np.minimum(Ta, Tba), np.full_like(Ta, Tlim_therm[0]), np.full_like(Ta, Tlim_temp)])
    mn = np.maximum.reduce([np.full_like(Tr, CLAMP_MIN), np.maximum(Tr, Tbr), np.full_like(Tr, Tlim_therm[1]), np.full_like(Tr, -Tlim_temp)])
    return mx, mn, dict(Ta=Ta, Tr=Tr, Tba=Tba, Tbr=Tbr)
def vgain(Vv):
    """0x5e104: 1 above 73.8 V, linear to 0 at 50 V"""
    return np.clip((np.asarray(Vv) - 50.0) / 23.8, 0, 1)
if __name__ == '__main__':
    g = pd.read_pickle('/tmp/in2/work_mcm2/grid.pkl').iloc[200:]
    rpm = g['111_W01'].to_numpy(float); V = g['111_W23'].to_numpy(float) / 100.0
    V005 = np.round(V * 20)
    Pd = g['179_W23'].to_numpy(float); Pc = g['179_W01'].to_numpy(float)
    sel = np.arange(0, len(g), 50)
    mx, mn, p = model(rpm[sel], V005[sel], Pd[sel], Pc[sel])
    lmax = g['141_W01'].to_numpy(float)[sel] * 2; lmin = g['141_W23'].to_numpy(float)[sel] * 2
    df = pd.DataFrame(dict(t=g.index[sel], rpm=rpm[sel], V=V[sel], Pdis=Pd[sel], Pchg=Pc[sel],
                           P169=g['169_W01'].to_numpy(float)[sel], soc=g['231_W23'].to_numpy(float)[sel] / 100,
                           mode=g['115_D1'].to_numpy(float)[sel],
                           Ta=p['Ta'], Tba=p['Tba'], max_model=mx, max_log=lmax,
                           Tr=p['Tr'], Tbr=p['Tbr'], min_model=mn, min_log=lmin))
    df['emax'] = df.max_model - df.max_log; df['emin'] = df.min_model - df.min_log
    pd.set_option('display.width', 250); pd.set_option('display.max_columns', 30)
    df.to_pickle('/tmp/in2/work_mcm2/model_cmp.pkl')
    print(df.describe().T[['mean', 'std', 'min', '50%', 'max']])
    print('max: |err|<=100 (1 Nm): %.1f%%   min: %.1f%%' % (100 * (df.emax.abs() <= 100).mean(), 100 * (df.emin.abs() <= 100).mean()))
    print(df.iloc[::40].round(0).to_string())
