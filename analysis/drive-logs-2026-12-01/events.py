"""List drive events from the synced signal CSVs, in log and video time.

EV cruise   = fuel cut with motor torque > +5 Nm and the engine turning
              (motor drives the car, cylinders idle).
Decel cut   = fuel cut with torque < -5 Nm (regen).
Auto-stop   = engine at 0 rpm.
SOC jump    = SOC step > 10 % within one sample.

Usage: python3 events.py synced/can1_imacan_signals_10Hz.csv synced/can2_fcan_hds_signals_10Hz.csv events.csv
"""
from __future__ import annotations

import sys

import numpy as np
import pandas as pd

MIN_S = 1.0

COLS = {  # log -> (rpm, torque, fuel_cut, soc)
    "can1": ("PCM_Engine.EngineSpeed", "PCM_IMA_TorqueRequest.TorqueRequest", "PCM_Engine.FuelCut", "IMA_SOC.SOC"),
    "can2": ("Powertrain_17C.EngineSpeed", "torque_target_Nm", "fuel_cut", "soc_pct"),
}


def episodes(df: pd.DataFrame, mask: np.ndarray, kind: str, log: str, torque: str, soc: str) -> list[dict]:
    m = np.asarray(mask, dtype=bool)
    edges = np.flatnonzero(np.diff(np.r_[0, m.astype(int), 0]))
    out = []
    for a, b in zip(edges[::2], edges[1::2]):
        w = df.iloc[a:b]
        dur = w.t.iloc[-1] - w.t.iloc[0]
        if dur < MIN_S:
            continue
        out.append({"log": log, "event": kind, "log_t0": w.t.iloc[0], "log_t1": w.t.iloc[-1],
                    "video_t0": w.video_t.iloc[0], "video_t1": w.video_t.iloc[-1], "duration_s": dur,
                    "torque_mean_Nm": w[torque].mean(), "soc_mean_pct": w[soc].mean()})
    return out


def find(path: str, log: str) -> list[dict]:
    df = pd.read_csv(path).dropna(subset=list(COLS[log]))
    rpm, tq, fc, soc = COLS[log]
    running = df[rpm] > 0
    ev = episodes(df, (df[fc] == 1) & running & (df[tq] > 5), "ev_cruise", log, tq, soc)
    dc = episodes(df, (df[fc] == 1) & running & (df[tq] < -5), "decel_fuel_cut", log, tq, soc)
    st = episodes(df, ~running, "auto_stop", log, tq, soc)
    jumps = [{"log": log, "event": "soc_jump", "log_t0": df.t.iloc[i], "log_t1": df.t.iloc[i + 1],
              "video_t0": df.video_t.iloc[i], "video_t1": df.video_t.iloc[i + 1], "duration_s": 0.0,
              "torque_mean_Nm": df[tq].iloc[i], "soc_mean_pct": df[soc].iloc[i + 1]}
             for i in np.flatnonzero(np.abs(np.diff(df[soc].to_numpy())) > 10)]
    return ev + dc + st + jumps


if __name__ == "__main__":
    rows = find(sys.argv[1], "can1") + find(sys.argv[2], "can2")
    out = pd.DataFrame(rows).sort_values(["log", "log_t0"])
    out.to_csv(sys.argv[3], index=False, float_format="%.1f")
    print(out.groupby(["log", "event"]).size().to_string())
