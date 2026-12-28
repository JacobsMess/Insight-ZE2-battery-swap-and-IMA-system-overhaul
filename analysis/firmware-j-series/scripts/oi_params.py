#!/usr/bin/env python3
"""OpenInverter FOC starting values from Honda's motor ECU firmware (1K001-RBJ-J040).

    python3 oi_params.py [--volts 240]

Units: Honda uses power-invariant dq (sqrt(3) x phase RMS). OpenInverter uses peak phase
amps, and its voltage digits are 65536 per DC-link volt ratio. Needs numpy.
"""
import argparse

import numpy as np

import motor_model as m

PEAK = np.sqrt(2 / 3)                 # Honda dq amps or webers -> peak phase
Q24 = 2.0**24
CARRIER = 3_200_000 / 16e9            # s, control period constant at RAM 0x3ff54ac


def mtpa(amps, k):
    """OpenInverter's FOC::Mtpa. k = flux / (Lq - Ld), in amps."""
    d = k / 4 - np.sqrt(k * k / 16 + amps**2 / 2)
    return d, np.sqrt(amps**2 - d**2)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--volts", type=float, default=240)
    volts = ap.parse_args().volts
    dig = 65536 / volts               # OpenInverter voltage digits per volt

    kpd, kpq, ki = m.cal(0x195EC) / Q24, m.cal(0x195F8) / Q24, m.cal(0x195E0) / Q24 / CARRIER
    print(f"control period       {CARRIER * 1e6:.0f} us")
    print(f"Honda gains          Kp d {kpd:.4f}, Kp q {kpq:.4f} V/A, Ki {ki:.1f} V/(A s)")
    print(f"idkp / iqkp / curki  {kpd * dig:.0f} / {kpq * dig:.0f} / {ki * dig:.0f} at {volts:.0f} V")

    mult = m.cal(0x1A29C, dtype="<u1")
    per_rev = 4096 * mult / 16384
    print(f"electrical turns per 4096 resolver counts: {per_rev:g} -> respolepairs {m.POLE_PAIRS / per_rev:g}")
    print(f"fixed angle added to the learned offset: {m.cal(0x1A2C8, dtype='<i2') / 16384 * 360:.1f} deg electrical")

    d, q = m.ID_T[1:] * PEAK, m.IQ_T[1:] * PEAK
    amps, nm = np.hypot(d, q), m.TORQUE[1:]
    ks = np.linspace(50, 1500, 14501)
    err = [np.sqrt(np.mean((mtpa(amps, k)[0] - d) ** 2)) for k in ks]
    k = ks[int(np.argmin(err))]
    dl = (m.LQ - m.LD) * 1e3
    print(f"lqminusld {dl:.3f} mH, fluxlinkage {k * dl:.1f} mWb (best fit to Honda's Id table, rms {min(err):.1f} A)")
    print(f"flux from the firmware constants: {m.PSI * PEAK * 1e3:.1f} mWb peak-phase")
    print("  Nm  A peak  Honda Id    Iq   OI Id    Iq")
    for t, a, hd, hq in zip(nm, amps, d, q):
        od, oq = mtpa(a, k)
        print(f"{t:4.0f} {a:7.0f} {hd:9.0f} {hq:5.0f} {od:7.0f} {oq:5.0f}")


if __name__ == "__main__":
    main()
