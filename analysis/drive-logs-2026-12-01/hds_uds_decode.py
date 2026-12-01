"""Decode the HDS IMA data-list polling captured on F-CAN into a CSV.

HDS polls two IMA addresses with UDS ReadDataByIdentifier (0x22), several
DIDs per request, over ISO-TP on 29-bit IDs:
  18DA03F1 -> 22 2012 2001 2010 2013 2020   reply 18DAF103, 191 bytes
  18DA04F1 -> 22 2112 2113 2101             reply 18DAF104, 142 bytes
Each DID record in the reply is DID(2) + data. Offsets below index the whole
reply payload (p[0] == 0x62). Scalings were fixed against values read off the
HDS screen in the synced video.

Usage: python3 hds_uds_decode.py "insight ze2 can2.csv" out.csv
"""
from __future__ import annotations

import sys

import numpy as np
import pandas as pd

import savvy_csv

RESP_03, RESP_04 = 0x18DAF103, 0x18DAF104
LEN_03, LEN_04 = 191, 142


def isotp_messages(frames: pd.DataFrame, ids: set[int]) -> list[tuple[float, int, bytes]]:
    """Reassemble ISO-TP single/multi-frame messages for the given 29-bit IDs."""
    out, cur = [], {}
    for r in frames[frames.ext & frames.id.isin(ids)].itertuples(index=False):
        b = savvy_csv.frame_bytes(r)
        pci = b[0] >> 4
        if pci == 0:
            out.append((r.t, r.id, b[1 : 1 + (b[0] & 0xF)]))
        elif pci == 1:
            cur[r.id] = [r.t, ((b[0] & 0xF) << 8) | b[1], bytearray(b[2:]), 1]
        elif pci == 2 and r.id in cur:
            c = cur[r.id]
            if (b[0] & 0xF) != (c[3] & 0xF):
                del cur[r.id]  # lost a frame, drop the message
                continue
            c[2] += b[1:]
            c[3] += 1
            if len(c[2]) >= c[1]:
                out.append((r.t, r.id, bytes(c[2][: c[1]])))
                del cur[r.id]
    return out


def _u16(p: bytes, i: int) -> int:
    return (p[i] << 8) | p[i + 1]


def _s16(p: bytes, i: int) -> int:
    v = _u16(p, i)
    return v - 0x10000 if v & 0x8000 else v


def decode_03(p: bytes) -> dict:
    return {
        "soc_pct": p[8],                        # DID 2012; HDS "SOC"
        "engine_rpm": _u16(p, 45) / 4,          # DID 2001; matches F-CAN 0x17C
        "vss_kph": p[47],                       # DID 2001
        "mcm_supply_V": _u16(p, 48) / 1000,     # HDS "MCM Power Source Voltage"
        "dcdc_target_V": _u16(p, 50) / 1000,    # HDS "Target Voltage of DC-DC"
        "batt_current_A": _s16(p, 83) / 100,    # DID 2010; + = discharge
        "batt_voltage_V": _u16(p, 85) / 100,    # DID 2010
        "inverter_voltage_V": _u16(p, 121) / 100,  # DID 2013
        "torque_target_Nm": _s16(p, 125) * 0.02,   # DID 2013; + = assist
        "torque_actual_Nm": _s16(p, 127) * 0.02,   # DID 2013
    }


def decode_04(p: bytes) -> dict:
    return {
        "fuel_cut": p[28] & 1,                  # DID 2112; mirrors IMA-CAN fuel-cut flag
        "motor_rpm_mcm": _u16(p, 50),           # DID 2113; HDS "Motor Speed (MCM)"
    }


def decode(frames: pd.DataFrame) -> pd.DataFrame:
    msgs = isotp_messages(frames, {RESP_03, RESP_04})
    r03 = [(t, decode_03(p)) for t, i, p in msgs if i == RESP_03 and len(p) == LEN_03 and p[0] == 0x62]
    r04 = [(t, decode_04(p)) for t, i, p in msgs if i == RESP_04 and len(p) == LEN_04 and p[0] == 0x62]
    a = pd.DataFrame([d for _, d in r03]).assign(t=[t for t, _ in r03])
    b = pd.DataFrame([d for _, d in r04]).assign(t=[t for t, _ in r04])
    return pd.merge_asof(a.sort_values("t"), b.sort_values("t"), on="t", direction="nearest",
                         tolerance=0.1)[["t", *a.columns.drop("t"), *b.columns.drop("t")]]


if __name__ == "__main__":
    df = decode(savvy_csv.load(sys.argv[1]))
    df.to_csv(sys.argv[2], index=False, float_format="%.3f")
    print(f"{len(df)} samples, {df.t.iloc[0]:.2f}-{df.t.iloc[-1]:.2f} s")
