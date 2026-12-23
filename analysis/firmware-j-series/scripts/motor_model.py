#!/usr/bin/env python3
"""IMA motor model from the constants in Honda's motor ECU firmware (1K001-RBJ-J040).

Prints the motor parameters, checks the model against Honda's own assist map at
84 V, then the torque/power envelope. Method: ../motor-model.md

    python3 motor_model.py [--volts 130] [--amps 200] [--plot out.png]

Needs numpy, plus matplotlib for --plot.
"""
import argparse
import sys
from pathlib import Path

import numpy as np

REPO = Path(__file__).resolve().parents[3]
RWD = REPO / "firmware/stock-rwd/1_Most_important/MCM_DMCM_motor_1K001/1K001-RBJ-J040-M1.rwd"
sys.path.insert(0, str(REPO / "tools/pcm-flash"))
import honda_rwd  # noqa: E402

_r = honda_rwd.load(RWD)
RAD = 2 * np.pi / 60


def cal(addr, count=1, dtype="<i4"):
    v = np.frombuffer(_r.image, dtype, count, addr - _r.start).astype(float)
    return v if count > 1 else v[0]


# Firmware currents and voltages are power-invariant dq (P = Vd*Id + Vq*Iq), so |I| = sqrt(3) * phase RMS.
POLE_PAIRS = round(60 / (2 * np.pi) / (cal(0x1A2A8) / 2**28))  # electrical rad/s -> rpm gain
ID0 = cal(0x1A054) / 256                      # -psi/Ld, A
_K1 = cal(0x19054) / 2**24 / RAD              # p*Lq*psi/Ld
_K2 = cal(0x19050) / 2**28 / 256 / RAD        # p*(Ld-Lq)
LQ = _K1 / -ID0 / POLE_PAIRS
LD = LQ + _K2 / POLE_PAIRS
PSI = -ID0 * LD
V_LIMIT = cal(0x1A058) / 2**24                # dq voltage limit as a fraction of DC volts
ANGLE_MAX = cal(0x1A076, dtype="<i2") * 2 * np.pi / 16384

TORQUE = np.arange(0, 101, 10.0)
ID_T, IQ_T = cal(0x1A088, 11) / 256, cal(0x1A130, 11) / 256
AMPS_T = np.hypot(ID_T, IQ_T)

LOSS_A, LOSS_RPM = cal(0x19640, 20, "<i2") / 32, cal(0x1967C, 9, "<i2")
LOSS_W = cal(0x196A4, 600, "<i2").reshape(20, 30)[:9, :20]
MAP_RPM, MAP_V = cal(0x18AA8, 14, "<u2"), cal(0x1890C, 4, "<i2") / 20
MAP_W = cal(0x18924, 96, "<i2").reshape(6, 16)[:4, :14]


def bilinear(x, y, z, xq, yq):
    row = np.array([np.interp(xq, x, r) for r in z])
    return np.interp(yq, y, row)


def torque_at(amps):
    """Honda's torque table, continued past 100 Nm with its own growth in A per Nm."""
    step = np.diff(AMPS_T)
    growth = np.diff(step)
    more, s, g = [AMPS_T[-1]], step[-1], growth[-1]
    for _ in range(4):
        g += growth[-1] - growth[-2]
        s += g
        more.append(more[-1] + s)
    return np.interp(amps, np.r_[AMPS_T, more[1:]], np.arange(0, 141, 10.0))


def loss(rpm, amps):
    """Motor loss, W. Above the map's last current (348 A) it is scaled with current squared."""
    per_rpm = np.array([np.interp(amps, LOSS_A, r) for r in LOSS_W])
    k = np.clip(np.interp(rpm, LOSS_RPM, np.arange(len(LOSS_RPM))), 0, len(LOSS_RPM) - 1)
    i = min(int(k), len(LOSS_RPM) - 2)
    return (per_rpm[i] + (per_rpm[i + 1] - per_rpm[i]) * (k - i)) * np.maximum(1, (amps / LOSS_A[-1]) ** 2)


RS = np.polyfit(LOSS_A, LOSS_W[0], 2)[0]      # ohm per phase, from the loss map's current-squared term


def envelope(volts, rpm, amps_max):
    """Best shaft torque (Nm) and its current (dq A) within the voltage, current and angle limits."""
    i, th = np.meshgrid(np.linspace(3, amps_max, 200), np.linspace(np.pi / 2, np.pi, 361))
    d, q = i * np.cos(th), i * np.sin(th)
    we, wm = rpm * RAD * POLE_PAIRS, rpm * RAD
    vd, vq = RS * d - we * LQ * q, RS * q + we * (LD * d + PSI)
    shaft = (vd * d + vq * q - loss(rpm, i)) / wm
    shaft = np.minimum(shaft, torque_at(i))
    ok = (np.hypot(vd, vq) <= V_LIMIT * volts) & (np.arctan2(q, d - ID0) <= ANGLE_MAX)
    shaft = np.where(ok, shaft, 0)
    k = np.unravel_index(shaft.argmax(), shaft.shape)
    return shaft[k], i[k]


def stock_torque(volts, rpm):
    return min(100, bilinear(MAP_RPM, MAP_V, MAP_W, rpm, volts) / (rpm * RAD))


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--volts", type=float, default=130)
    ap.add_argument("--amps", type=float, default=200, help="phase A RMS limit")
    ap.add_argument("--plot", type=Path)
    a = ap.parse_args()

    print(f"pole pairs {POLE_PAIRS}  Ld {LD*1e3:.3f} mH  Lq {LQ*1e3:.3f} mH  flux {PSI*1e3:.1f} mWb (dq)  "
          f"R {RS*1e3:.0f} mOhm/phase  voltage limit {V_LIMIT:.3f} x DC")
    ratio = cal(0x1A05C) / -cal(0x1A060)
    print(f"Lq/Ld {LQ/LD:.4f}, against {ratio:.4f} from the separate field-weakening gains")
    assert POLE_PAIRS == 6 and abs(LQ / LD / ratio - 1) < 1e-3

    print("\nTorque -> phase A RMS:", ", ".join(
        f"{t} Nm {np.interp(t, torque_at(np.arange(0., 500)), np.arange(0., 500))/3**.5:.0f}" for t in (50, 100, 110, 120, 130)))

    print("\nCheck at 84 V, where Honda runs at the voltage limit (W):\n  rpm   map  model")
    errs = []
    for rpm in range(1500, 6001, 500):
        want, got = bilinear(MAP_RPM, MAP_V, MAP_W, rpm, 84), envelope(84, rpm, AMPS_T[-1])[0] * rpm * RAD
        errs.append(got / want - 1)
        print(f"{rpm:5} {want:5.0f} {got:6.0f}  {errs[-1]:+.1%}")
    assert max(map(abs, errs)) < 0.06

    rpms = np.arange(500, 6001, 100)
    top = np.array([envelope(a.volts, r, a.amps * 3**.5) for r in rpms])
    stock = np.array([stock_torque(a.volts, r) for r in rpms])
    print(f"\nEnvelope at {a.volts:g} V, {a.amps:g} A RMS\n  rpm    Nm    kW  A RMS  loss kW  stock Nm")
    for r, (t, i), s in list(zip(rpms, top, stock))[::5]:
        print(f"{r:5} {t:5.0f} {t*r*RAD/1e3:5.1f} {i/3**.5:6.0f} {float(loss(r, np.array(i)))/1e3:8.1f} {s:9.0f}")

    if a.plot:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        plt.rcParams.update({"font.size": 10, "text.color": "#191919", "axes.labelcolor": "#666666",
                             "xtick.color": "#666666", "ytick.color": "#666666"})
        fig, axes = plt.subplots(1, 2, figsize=(11, 4.4))
        for ax, k, name in ((axes[0], 1, "Shaft torque, Nm"), (axes[1], rpms * RAD / 1e3, "Shaft power, kW")):
            ax.plot(rpms, top[:, 0] * k, color="#257de0", lw=2, label=f"Motor limit at {a.volts:g} V, {a.amps:g} A RMS (estimate)")
            ax.plot(rpms, stock * k, color="#f47230", lw=2, label="Honda's assist map (stock)")
            ax.set_title(name, loc="left", fontsize=11)
            ax.set_xlabel("Motor rpm")
            ax.set_ylim(0)
            ax.set_xlim(500, 6000)
            ax.grid(color="#e8e8e8", lw=.8)
            ax.set_axisbelow(True)
            for s in ax.spines.values():
                s.set_visible(False)
        fig.legend(*axes[0].get_legend_handles_labels(), loc="lower center", ncol=2, frameon=False)
        fig.tight_layout(rect=(0, .07, 1, 1))
        fig.savefig(a.plot, dpi=160)


if __name__ == "__main__":
    main()
