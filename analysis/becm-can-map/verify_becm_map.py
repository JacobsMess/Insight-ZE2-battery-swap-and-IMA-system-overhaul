"""Check the contributed BECM CAN map against the 2026-12-01 drive logs.

Usage: python3 verify_becm_map.py <can1.csv (IMA-CAN)> <can2.csv (F-CAN)> [synced_can2_10Hz.csv]

Prints one line per open item from contributed/CAN_MAP.md with the measured evidence.
Byte names: B0 = first data byte (the drive-log docs call it D1).
"""
from __future__ import annotations

import sys
from pathlib import Path

import numpy as np
import pandas as pd

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "drive-logs-2026-12-01"))
from savvy_csv import load  # noqa: E402


def u16(f: pd.DataFrame, i: int) -> np.ndarray:
    return f[f"D{i + 1}"].to_numpy(np.int64) * 256 + f[f"D{i + 2}"].to_numpy(np.int64)


def s16(f: pd.DataFrame, i: int) -> np.ndarray:
    v = u16(f, i)
    return np.where(v >= 32768, v - 65536, v)


def frames(d: pd.DataFrame, can_id: int) -> pd.DataFrame:
    return d[(d.id == can_id) & ~d.ext].reset_index(drop=True)


def period_ms(f: pd.DataFrame) -> float:
    return float(np.median(np.diff(f.t)) * 1000)


def near(a: pd.DataFrame, b: pd.DataFrame) -> pd.DataFrame:
    return pd.merge_asof(a, b, on="t", direction="nearest")


def imacan(d: pd.DataFrame) -> dict:
    f179, f169, f231, f261, f307 = (frames(d, i) for i in (0x179, 0x169, 0x231, 0x261, 0x307))
    f111, f141 = frames(d, 0x111), frames(d, 0x141)
    lim = pd.DataFrame({"t": f179.t, "chg": s16(f179, 0), "dis": s16(f179, 2), "b4": f179.D5, "b5": f179.D6, "b6": f179.D7})
    p169 = pd.DataFrame({"t": f169.t, "p": s16(f169, 0), "c2": s16(f169, 2), "d2": s16(f169, 4), "b6": f169.D7})
    mot = pd.DataFrame({"t": f111.t, "rpm": u16(f111, 0), "v": u16(f111, 2) * 0.01})
    tq = pd.DataFrame({"t": f141.t, "tq": s16(f141, 4) * 0.02})
    x = near(lim, p169.drop(columns="b6"))
    r = {}

    # 1. 0x179 word order: B0-1 must be the negative (charge) word, B2-3 the positive (discharge) word.
    r["179_B01_range_W"] = (int(lim.chg.min()), int(lim.chg.max()))
    r["179_B23_range_W"] = (int(lim.dis.min()), int(lim.dis.max()))
    # 2. Scale: at 1 W/LSB battery power (0x169 B0-1) must sit inside [B0-1, B2-3] and come close to the edges.
    r["batt_power_range_W"] = (int(x.p.min()), int(x.p.max()))
    r["power_outside_limits"] = int(((x.p > x.dis) | (x.p < x.chg)).sum())
    r["closest_to_discharge_W"] = int((x.dis - x.p).min())
    r["closest_to_charge_W"] = int((x.p - x.chg).min())
    # 0x169 B0-1 is battery power: compare with shaft power from 0x141 actual torque x 0x111 motor rpm.
    y = near(near(p169[["t", "p"]], tq), mot)
    shaft = y.tq * y.rpm * 2 * np.pi / 60
    r["169_power_vs_shaft_r"] = round(float(np.corrcoef(y.p, shaft)[0, 1]), 3)
    r["169_power_minus_shaft_offset_W"] = int(np.polyfit(shaft, y.p, 1)[1])
    # 0x169 B2-5 vs 0x179 B0-3: equal except while 0x179 ramps behind 0x169.
    r["169_chg_eq_179"] = round(float((x.c2 == x.chg).mean()), 3)
    r["169_dis_eq_179"] = round(float((x.d2 == x.dis).mean()), 3)
    r["169_dis_minus_179_when_diff_W_median"] = int(np.median((x.d2 - x.dis)[x.d2 != x.dis]))
    # 5. 0x179 B4/B5/B6 and 0x169 B6.
    r["179_B4_values"] = sorted(lim.b4.unique().tolist())
    r["179_B5_values"] = sorted(lim.b5.unique().tolist())
    r["179_B6_values"] = sorted(lim.b6.unique().tolist())
    seg = (lim.b6.diff() != 0).cumsum()
    g = lim.groupby(seg).agg(t0=("t", "first"), t1=("t", "last"), b6=("b6", "first"))
    w = g[g.b6 == 15]
    r["179_B6_bit3_windows_s"] = [(round(a, 1), round(b - a, 1)) for a, b in zip(w.t0, w.t1)]
    r["169_B6_values"] = sorted(p169.b6.unique().tolist())
    # 3. 0x231 B4-5 current scale.
    c = pd.DataFrame({"t": f231.t, "w": s16(f231, 4)})
    z = near(near(c, p169[["t", "p"]]), mot)
    i_calc = z.p / z.v
    r["231_B45_range"] = (int(z.w.min()), int(z.w.max()))
    r["231_B45_median_at_zero_current"] = int(z.w[i_calc.abs() < 1].median())
    r["231_B45_vs_current_r"] = round(float(np.corrcoef(z.w, i_calc)[0, 1]), 3)
    r["231_B0_values"] = sorted(f231.D1.unique().tolist())
    r["231_B1_values"] = sorted(f231.D2.unique().tolist())
    # 4. 0x261.
    r["261_B01_values"] = sorted(set(s16(f261, 0).tolist()))
    r["261_B23_values"] = sorted(set(s16(f261, 2).tolist()))
    r["141_max_torque_peak_Nm"] = round(float(u16(f141, 0).max() * 0.02), 1)
    # 0x307.
    r["307_B0_values"] = sorted(f307.D1.unique().tolist())
    b1 = f307.D2.to_numpy(np.int64)
    r["307_B1_bit7_values"] = sorted(set((b1 >> 7).tolist()))
    r["307_temp_degC_range"] = (int((b1 & 0x7F).min() - 40), int((b1 & 0x7F).max() - 40))
    r["307_soc_eq_231"] = bool(set(u16(f307, 2)) <= set(u16(f231, 2)))
    r["periods_ms"] = {hex(i): round(period_ms(frames(d, i)), 1) for i in (0x179, 0x169, 0x231, 0x261, 0x307)}
    return r


def fcan(d: pd.DataFrame, synced: str | None) -> dict:
    f = frames(d, 0x166)
    r = {"166_period_ms": round(period_ms(f), 1), "166_dlc": sorted(f.len.unique().tolist()),
         "166_B0_values": sorted(f.D1.unique().tolist())}
    v = u16(f, 1)
    r["166_B12_range"] = (int(v.min()), int(v.max()))
    steps = np.diff(v)
    r["166_B12_steps"] = sorted(set(steps[steps != 0].tolist()))
    if synced:
        s = pd.read_csv(synced).sort_values("t")
        y = near(s, pd.DataFrame({"t": f.t, "v": v}))
        for col in ("soc_pct", "batt_voltage_V", "coolant_C"):
            z = y[[col, "v"]].dropna()
            r[f"166_B12_vs_{col}_r"] = round(float(np.corrcoef(z[col], z.v)[0, 1]), 3)
    return r


def main(argv: list[str]) -> None:
    if len(argv) < 3:
        sys.exit(__doc__)
    for k, v in imacan(load(argv[1])).items():
        print(f"{k:42s} {v}")
    for k, v in fcan(load(argv[2]), argv[3] if len(argv) > 3 else None).items():
        print(f"{k:42s} {v}")


if __name__ == "__main__":
    main(sys.argv)
