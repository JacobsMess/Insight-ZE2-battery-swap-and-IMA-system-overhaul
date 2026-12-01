"""Load SavvyCAN CSV logs from the insight-can-logger and fix their timestamps.

SavvyCAN stamps frames in microseconds. The first few hundred frames carry a
pre-time-sync clock, and the counter wraps at 2**32 us (~4295 s). load() drops
the pre-sync frames and unwraps the rest so `t` is seconds from the first
synced frame.
"""
from __future__ import annotations

import numpy as np
import pandas as pd

WRAP = 1 << 32
DATA_COLS = [f"D{i}" for i in range(1, 9)]


def honda_checksum(can_id: int, data: bytes) -> int:
    """Honda nibble checksum carried in the low nibble of the last data byte."""
    s = 0
    a = can_id
    while a:
        s += a & 0xF
        a >>= 4
    for i, b in enumerate(data):
        s += b >> 4
        if i < len(data) - 1:
            s += b & 0xF
    return (8 - s) & 0xF


def unwrap_us(ts: np.ndarray) -> tuple[np.ndarray, int]:
    """Return (unwrapped_us, first_good_index).

    A backwards jump within the first 1 % of the log is the time-sync rebase:
    everything before it is discarded. Later backwards jumps of ~2**32 are wraps.
    """
    ts = ts.astype(np.int64)
    d = np.diff(ts)
    start = 0
    early = np.where(d[: max(1, len(ts) // 100)] < 0)[0]
    if len(early):
        start = int(early[-1]) + 1
    ts = ts[start:]
    wraps = np.concatenate([[0], np.cumsum(np.diff(ts) < -(WRAP // 2))])
    return ts + wraps * WRAP, start


def load(path: str) -> pd.DataFrame:
    """Columns: t (s), id (int), ext (bool), len (int), D1..D8 (int)."""
    raw = pd.read_csv(path, dtype=str, index_col=False)
    raw.columns = [c.strip() for c in raw.columns]
    ts, start = unwrap_us(raw["Time Stamp"].astype(np.int64).to_numpy())
    raw = raw.iloc[start:].reset_index(drop=True)
    out = pd.DataFrame({
        "t": (ts - ts[0]) / 1e6,
        "id": raw["ID"].map(lambda x: int(x, 16)),
        "ext": raw["Extended"].str.strip().str.lower() == "true",
        "len": raw["LEN"].astype(int),
    })
    for c in DATA_COLS:
        out[c] = raw[c].fillna("0").map(lambda x: int(x, 16) if x.strip() else 0)
    return out


def frame_bytes(row) -> bytes:
    return bytes(int(getattr(row, c)) for c in DATA_COLS[: int(row.len)])
