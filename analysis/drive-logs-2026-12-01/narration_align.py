"""Put the spoken narration next to what the logs show at that moment.

For each transcript line, look at the 3 s after the spoken timestamp, because
the narration tends to lag the event. Output columns are a summary of the decoded
signals in that window.

Usage: python3 narration_align.py v1_transcript.txt v2_transcript.txt out.csv
"""
from __future__ import annotations

import re
import sys

import pandas as pd


LINE = re.compile(r"\[(\d\d):(\d\d):(\d\d)\]\s*(.*)")
WINDOW_S = 3.0


def read_transcript(path: str) -> pd.DataFrame:
    rows = []
    for line in open(path, encoding="utf-8"):
        m = LINE.match(line.strip())
        if m:
            h, mi, s, text = m.groups()
            rows.append((int(h) * 3600 + int(mi) * 60 + int(s), text))
    return pd.DataFrame(rows, columns=["video_t", "said"])


def summarise(sig: pd.DataFrame, t: float, cols: dict[str, str]) -> dict:
    w = sig[(sig.video_t >= t) & (sig.video_t < t + WINDOW_S)]
    if w.empty:
        return {"logged": False}
    out = {"logged": True}
    for label, col in cols.items():
        if col in w:
            out[label] = round(float(w[col].median()), 1)
    return out


def align(transcript: str, signals_csv: str, cols: dict[str, str], video: str) -> pd.DataFrame:
    sig = pd.read_csv(signals_csv)
    tr = read_transcript(transcript)
    rows = [{"video": video, "video_t": r.video_t, "said": r.said, **summarise(sig, r.video_t, cols)}
            for r in tr.itertuples()]
    return pd.DataFrame(rows)


V1_COLS = {"rpm": "PCM_Engine.EngineSpeed", "torque_req_Nm": "PCM_IMA_TorqueRequest.TorqueRequest",
           "mode_0x115": "PCM_IMA_TorqueRequest.Mode", "fuel_cut": "PCM_Engine.FuelCut",
           "all_cyl_idle": "PCM_Status173.AllCylinderIdle", "soc_pct": "IMA_SOC.SOC",
           "battery_W": "IMA_BatteryPower.BatteryPower",
           "gear_0x13D(4P,2N,1D,0R)": "CVT_Status13D.GearPosition"}
V2_COLS = {"rpm": "Powertrain_17C.EngineSpeed", "kph": "VehicleSpeed_158.VehicleSpeed",
           "brake": "Powertrain_17C.BrakeSwitch", "P": "GearboxCVT_191.SelectedP", "R": "GearboxCVT_191.SelectedR",
           "N": "GearboxCVT_191.SelectedN", "D": "GearboxCVT_191.SelectedD", "torque_req_Nm": "torque_target_Nm",
           "S": "GearboxCVT_191.SelectedS", "handbrake": "Status_164.Handbrake", "econ": "Econ_320.EconOn",
           "fuel_cut": "fuel_cut", "soc_pct": "soc_pct", "gauge_mode": "IMAGauge_1CF.GaugeMode"}

if __name__ == "__main__":
    a = align(sys.argv[1], "synced/can1_imacan_signals_10Hz.csv", V1_COLS, "162118 (IMA-CAN)")
    b = align(sys.argv[2], "synced/can2_fcan_hds_signals_10Hz.csv", V2_COLS, "163523 (F-CAN)")
    pd.concat([a, b]).to_csv(sys.argv[3], index=False)
