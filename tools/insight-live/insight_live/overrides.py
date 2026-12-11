"""Override settings as the board holds them, and a Python copy of its rewrite rules.

The board (tools/insight-can-logger/main/rewrite.c) is the only thing that changes frames on the car. This copy
drives the simulator and the GUI's preview; tests/test_overrides.py checks it against the C code byte for byte.
"""
from __future__ import annotations

import re
from dataclasses import dataclass

SOC_MAX = 10000          # 0.01 %
TORQUE_MAX = 5000        # 0.02 Nm -> 100 Nm
GAIN_ONE, GAIN_MAX = 256, 333
MAX_STALE_US = 100_000


@dataclass
class Overrides:
    on: bool = False
    soc_on: bool = False
    soc_in_lo: int = 3000
    soc_in_hi: int = 8500
    soc_out_lo: int = 5200
    soc_out_hi: int = 7200
    lim_on: bool = False
    lim_max: int = TORQUE_MAX
    lim_min: int = -TORQUE_MAX
    req_on: bool = False
    req_gain: int = GAIN_ONE

    def command(self) -> str:
        """The `ovr` command that sets every field at once."""
        return (f"ovr on={int(self.on)} soc={int(self.soc_on)},{self.soc_in_lo},{self.soc_in_hi},"
                f"{self.soc_out_lo},{self.soc_out_hi} lim={int(self.lim_on)},{self.lim_max},{self.lim_min} "
                f"req={int(self.req_on)},{self.req_gain}")

    @classmethod
    def parse(cls, reply: str) -> "Overrides":
        """From the board's `ok ovr on=.. soc=.. lim=.. req=..` reply."""
        kv = dict(re.findall(r"(\w+)=([-\d,]+)", reply))
        soc = [int(v) for v in kv["soc"].split(",")]
        lim = [int(v) for v in kv["lim"].split(",")]
        req = [int(v) for v in kv["req"].split(",")]
        return cls(bool(int(kv["on"])), bool(soc[0]), *soc[1:], bool(lim[0]), *lim[1:], bool(req[0]), req[1])

    def check(self) -> str | None:
        """Same rules as rewrite_check(): None if the board will accept it."""
        if not (self.soc_in_lo < self.soc_in_hi <= SOC_MAX):
            return "SOC input range: low must be below high"
        if not (0 <= self.soc_out_lo <= self.soc_out_hi <= SOC_MAX):
            return "SOC reported range: low must not exceed high"
        if not (0 <= self.lim_max <= TORQUE_MAX and -TORQUE_MAX <= self.lim_min <= 0):
            return "torque limits must be within +-100 Nm"
        if not (GAIN_ONE <= self.req_gain <= GAIN_MAX):
            return "request gain must be 1.00 to 1.30"
        return None

    def map_soc(self, real: int) -> int:
        if real <= self.soc_in_lo:
            return self.soc_out_lo
        if real >= self.soc_in_hi:
            return self.soc_out_hi
        span_in, span_out = self.soc_in_hi - self.soc_in_lo, self.soc_out_hi - self.soc_out_lo
        return self.soc_out_lo + ((real - self.soc_in_lo) * span_out + span_in // 2) // span_in


def honda_checksum(can_id: int, data: bytes) -> int:
    """Low nibble of the last byte (same rule as analysis/drive-logs-2026-12-01/savvy_csv.py)."""
    s, a = 0, can_id
    while a:
        s += a & 0xF
        a >>= 4
    for i, b in enumerate(data):
        s += b >> 4
        if i < len(data) - 1:
            s += b & 0xF
    return (8 - s) & 0xF


def with_checksum(can_id: int, data: bytes) -> bytes:
    d = bytearray(data)
    d[-1] = (d[-1] & 0xF0) | honda_checksum(can_id, bytes(d))
    return bytes(d)


class Rewriter:
    """Stateful, like rewrite_frame(): remembers the MCM's real 0x141 ceiling."""

    def __init__(self):
        self.mcm_max: int | None = None
        self.mcm_max_us = 0

    def apply(self, o: Overrides, can_id: int, data: bytes, from_mcm: bool, now_us: int) -> tuple[bytes, bool]:
        d = bytearray(data)
        if from_mcm and can_id == 0x141 and len(d) >= 6:
            self.mcm_max = int.from_bytes(d[0:2], "big", signed=True)
            self.mcm_max_us = now_us
        if not o.on:
            return data, False
        if from_mcm:
            if o.soc_on and can_id in (0x231, 0x307) and len(d) >= 5:
                d[2:4] = o.map_soc(int.from_bytes(d[2:4], "big")).to_bytes(2, "big")
            elif o.lim_on and can_id == 0x141 and len(d) >= 6:
                d[0:2] = o.lim_max.to_bytes(2, "big", signed=True)
                d[2:4] = o.lim_min.to_bytes(2, "big", signed=True)
            else:
                return data, False
        elif o.req_on and can_id == 0x115 and len(d) >= 4 and d[0] == 0x40:
            req = int.from_bytes(d[1:3], "big", signed=True)
            fresh = self.mcm_max is not None and ((now_us - self.mcm_max_us) & 0xFFFFFFFF) < MAX_STALE_US
            if req <= 0 or not fresh:
                return data, False
            v = req * o.req_gain // GAIN_ONE
            cap = min(self.mcm_max, TORQUE_MAX)
            if v > cap:
                v = max(cap, req)
            d[1:3] = v.to_bytes(2, "big", signed=True)
        else:
            return data, False
        out = with_checksum(can_id, bytes(d))
        return out, out != data
