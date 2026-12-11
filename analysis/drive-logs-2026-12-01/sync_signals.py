"""Decode both 2026-12-01 logs and put them on the matching video's timeline.

Offsets were fitted by matching HDS screen readings (rpm, torque, current,
voltage, VSS) in the videos to the logged data, so they already include the
HDS display lag. Accuracy is about +/-0.5 s.

    video_t = log_t + VIDEO_OFFSET[log]

Usage: python3 sync_signals.py <can1.csv> <can2.csv> <outdir>
"""
from __future__ import annotations

import os
import sys
from datetime import datetime, timedelta

import cantools
import numpy as np
import pandas as pd

import hds_uds_decode
import savvy_csv

HERE = os.path.dirname(os.path.abspath(__file__))
# log -> (video file, seconds to add to log time to get video time)
SYNC = {
    "can1": ("20261201_162118.mp4", 91.0),   # IMA-CAN, log starts 1:31 into the video
    "can2": ("20261201_163523.mp4", -14.4),  # F-CAN, log starts 14.4 s before the video
}
IMA_SIGNALS = {
    0x115: ["Mode", "TorqueRequest", "EngineRunning"],
    0x111: ["MotorSpeed", "HV_DC_Voltage"],
    0x141: ["TorqueActual", "TorqueMaxAvailable", "TorqueMinAvailable"],
    0x169: ["BatteryPower"],
    0x17D: ["EngineSpeed", "CoolantTemp", "FuelCut"],
    0x173: ["AllCylinderIdle"],
    0x231: ["SOC"],
    0x13D: ["GearPosition"],
}
FCAN_SIGNALS = {
    0x158: ["VehicleSpeed"],
    0x17C: ["EngineSpeed", "BrakeSwitch"],
    0x191: ["SelectedP", "SelectedR", "SelectedN", "SelectedD", "SelectedS", "SelectedL"],
    0x1CF: ["ChargeAssistGauge", "GaugeMode", "BatteryBars", "AutoStopLamp"],
    0x164: ["Handbrake"],
    0x320: ["EconOn"],
    0x1AA: ["BrakePressureRaw"],
    0x13A: ["AcceleratorRaw"],
    0x136: ["ThrottleRaw"],
    0x324: ["CoolantTemp"],
}


def video_clock(video: str, video_t: np.ndarray) -> list[str]:
    start = datetime.strptime(video[:15], "%Y%m%d_%H%M%S")
    return [(start + timedelta(seconds=float(s))).strftime("%H:%M:%S.%f")[:-4] for s in video_t]


def decode_signals(frames: pd.DataFrame, dbc: str, wanted: dict[int, list[str]], rate_hz: float) -> pd.DataFrame:
    db = cantools.database.load_file(os.path.join(HERE, dbc))
    grid = np.arange(0.0, frames.t.iloc[-1], 1.0 / rate_hz)
    out = pd.DataFrame({"t": grid})
    for fid, names in wanted.items():
        sub = frames[(frames.id == fid) & ~frames.ext]
        msg = db.get_message_by_frame_id(fid)
        rows = [msg.decode(savvy_csv.frame_bytes(r), decode_choices=False) for r in sub.itertuples(index=False)]
        dec = pd.DataFrame(rows)
        idx = np.clip(np.searchsorted(sub.t.to_numpy(), grid, side="right") - 1, 0, len(sub) - 1)
        for n in names:
            out[f"{msg.name}.{n}"] = dec[n].to_numpy()[idx]
    return out


def add_video_time(df: pd.DataFrame, log: str) -> pd.DataFrame:
    video, off = SYNC[log]
    df.insert(1, "video_t", df.t + off)
    df.insert(2, "clock", video_clock(video, df.video_t.to_numpy()))
    return df


def main(can1: str, can2: str, outdir: str) -> None:
    os.makedirs(outdir, exist_ok=True)
    f1, f2 = savvy_csv.load(can1), savvy_csv.load(can2)

    ima = add_video_time(decode_signals(f1, "ima_can.dbc", IMA_SIGNALS, 10), "can1")
    ima.to_csv(os.path.join(outdir, "can1_imacan_signals_10Hz.csv"), index=False, float_format="%.3f")

    fcan = decode_signals(f2, "fcan.dbc", FCAN_SIGNALS, 10)
    hds = hds_uds_decode.decode(f2)
    both = pd.merge_asof(fcan, hds, on="t", direction="nearest", tolerance=0.1)
    add_video_time(both, "can2").to_csv(os.path.join(outdir, "can2_fcan_hds_signals_10Hz.csv"),
                                       index=False, float_format="%.3f")
    add_video_time(hds_uds_decode.decode_dtcs(f2), "can2").to_csv(os.path.join(outdir, "can2_hds_dtc_replies.csv"),
                                                                 index=False, float_format="%.3f")


if __name__ == "__main__":
    main(*sys.argv[1:4])
