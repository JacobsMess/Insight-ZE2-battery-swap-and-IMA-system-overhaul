"""Override settings as the board holds them, and a Python copy of its rewrite rules.

The board (tools/insight-can-logger/main/rewrite.c) is the only thing that changes frames on the car. This copy
drives the simulator and the GUI's preview; tests/test_overrides.py checks it against the C code byte for byte,
EV cruise slider state machine included.
"""
from __future__ import annotations

import re
from dataclasses import dataclass, fields

SOC_MAX = 10000          # 0.01 %
SOC_KNEE_MAX = 7500      # above this the PCM's own charge stop / regen bands act: always pass through
TORQUE_MAX = 5000        # 0.02 Nm -> 100 Nm
GAIN_ONE, GAIN_MAX = 256, 333
MAX_STALE_US = 100_000
LINK_TIMEOUT_US = 1_500_000

EVC_MIN = 100
EVC_UP_PER_S, EVC_DOWN_PER_S = 1000, 5000
EVC_RAMPOUT_US = 300_000
EVC_LINK_US = 500_000
EVC_STALE_US, EVC_STALE_SOC_US = 50_000, 120_000
EVC_PEDAL_MAX = 25
EVC_DIS_ENTER, EVC_DIS_STAY = 2000, 1500
EVC_MCM_OK, EVC_BECM_OK, EVC_GEAR_D = 0x01, 3, 1

IDLE, ACTIVE, RAMPOUT = 0, 1, 2
STATE_NAMES = ["idle", "active", "rampout"]
WHY = ["ok", "off", "mode", "brake", "pedal", "stale", "mcm", "becm",
       "disarmed", "link", "nocut", "exitwarn", "gear", "soc", "dislim", "slider", "zero_first"]
W = {n: i for i, n in enumerate(WHY)}
FIRST_SOFT = W["disarmed"]

WHY_TEXT = {
    "ok": "driving", "off": "overrides off (F12)", "mode": "PCM not in drive mode 0x40", "brake": "brake pressed or brake input not wired",
    "pedal": "accelerator pressed", "stale": "IMA-CAN input missing (need inline mode, all 7 frames)",
    "mcm": "MCM status flag changed", "becm": "BECM not in normal state",
    "disarmed": "not armed", "link": "GUI link lost", "nocut": "PCM not in all-cylinder-idle coast (also below ~22 km/h)",
    "exitwarn": "PCM about to refuel", "gear": "not in D", "soc": "SOC below your floor",
    "dislim": "battery discharge allowance too low", "slider": "slider at zero", "zero_first": "bring the slider to zero to arm",
}

IN_IDS = {0x17D: 0, 0x173: 1, 0x12F: 2, 0x13D: 3, 0x141: 4, 0x179: 5, 0x231: 6}


def _s16(b: bytes) -> int:
    return int.from_bytes(b, "big", signed=True)


def _tdiv(a: int, b: int) -> int:
    """C integer division (truncates toward zero)."""
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b > 0) else -q


@dataclass
class Overrides:
    on: bool = False
    soc_on: bool = False
    soc_in_lo: int = 3000
    soc_out_lo: int = 5200
    soc_knee: int = 7200
    soc_slew: int = 50          # 0.01 %/s
    lim_on: bool = False
    lim_max: int = TORQUE_MAX
    lim_min: int = -TORQUE_MAX
    req_on: bool = False
    req_gain: int = GAIN_ONE
    evc_on: bool = False
    evc_target: int = 0         # 0.02 Nm
    evc_cap: int = 2000         # 40 Nm to start (ev-cruise-slider.md §4)
    evc_soc_floor: int = 3000

    def command(self, parts: tuple[str, ...] = ("on", "soc", "lim", "req", "evc")) -> str:
        """The `ovr` command that sets these groups (default: every field at once)."""
        kv = {"on": f"on={int(self.on)}",
              "soc": f"soc={int(self.soc_on)},{self.soc_in_lo},{self.soc_out_lo},{self.soc_knee},{self.soc_slew}",
              "lim": f"lim={int(self.lim_on)},{self.lim_max},{self.lim_min}",
              "req": f"req={int(self.req_on)},{self.req_gain}",
              "evc": f"evc={int(self.evc_on)},{self.evc_target},{self.evc_cap},{self.evc_soc_floor}"}
        return "ovr " + " ".join(kv[p] for p in parts)

    @classmethod
    def parse(cls, reply: str) -> "Overrides":
        """From the board's `ok ovr on=.. soc=.. lim=.. req=.. evc=..` reply."""
        kv = dict(re.findall(r"(\w+)=([-\d,]+)", reply))
        soc = [int(v) for v in kv["soc"].split(",")]
        lim = [int(v) for v in kv["lim"].split(",")]
        req = [int(v) for v in kv["req"].split(",")]
        evc = [int(v) for v in kv.get("evc", "0,0,2000,3000").split(",")]
        return cls(bool(int(kv["on"])), bool(soc[0]), *soc[1:], bool(lim[0]), *lim[1:], bool(req[0]), req[1],
                   bool(evc[0]), *evc[1:])

    def replace(self, **kw) -> "Overrides":
        d = {f.name: getattr(self, f.name) for f in fields(self)}
        d.update(kw)
        return Overrides(**d)

    def check(self) -> str | None:
        """Same rules as rewrite_check(): None if the board will accept it."""
        if not (self.soc_in_lo < self.soc_knee <= SOC_KNEE_MAX):
            return "SOC: real low point must be below the knee, and the knee at most 75 %"
        if not (self.soc_in_lo <= self.soc_out_lo <= self.soc_knee):
            return "SOC: reported value must be between the real value and the knee (raise only)"
        if not (0 <= self.soc_slew <= 1000):
            return "SOC slew must be 0 to 10 %/s"
        if not (0 <= self.lim_max <= TORQUE_MAX and -TORQUE_MAX <= self.lim_min <= 0):
            return "torque limits must be within +-100 Nm"
        if not (GAIN_ONE <= self.req_gain <= GAIN_MAX):
            return "request gain must be 1.00 to 1.30"
        if not (0 <= self.evc_target <= self.evc_cap <= TORQUE_MAX):
            return "EV cruise: slider must be between 0 and the cap, cap at most 100 Nm"
        if not (0 <= self.evc_soc_floor <= SOC_MAX):
            return "EV cruise: SOC floor must be 0 to 100 %"
        return None

    def map_soc(self, real: int) -> int:
        if real >= self.soc_knee:
            return real
        if real >= self.soc_in_lo:
            span_in, span_out = self.soc_knee - self.soc_in_lo, self.soc_knee - self.soc_out_lo
            return self.soc_out_lo + ((real - self.soc_in_lo) * span_out + span_in // 2) // span_in
        if not self.soc_in_lo:
            return self.soc_out_lo
        return (real * self.soc_out_lo + self.soc_in_lo // 2) // self.soc_in_lo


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
    """Stateful, like rewrite_frame(): the MCM's real 0x141 ceiling, the SOC slew and the EV cruise slider."""

    def __init__(self):
        self.mcm_max: int | None = None
        self.mcm_max_us = 0
        self.soc_valid, self.soc_rep, self.soc_us = False, 0, 0
        self.brake_released = False
        self.seen_us: dict[int, int] = {}
        self.cut = self.cyl_idle = self.exit_warn = False
        self.pedal = self.gear = self.mcm_flags = self.becm_state = 0
        self.soc, self.dis_lim = 0, 0
        self.state, self.why, self.ready = IDLE, W["ok"], False
        self.out = self.frm = 0
        self.evc_us = self.t0 = 0

    # ---- inputs ----
    def _watch(self, can_id: int, d: bytes, now: int):
        n = len(d)
        if can_id == 0x17D and n >= 3:
            self.cut = bool(d[2] & 1)
        elif can_id == 0x173 and n >= 2:
            self.exit_warn, self.cyl_idle = bool(d[0] & 0x40), bool(d[1] & 0x80)
        elif can_id == 0x12F and n >= 7:
            self.pedal = d[6]
        elif can_id == 0x13D and n >= 5:
            self.gear = d[4] >> 5
        elif can_id == 0x141 and n >= 7:
            self.mcm_flags = d[6]
        elif can_id == 0x179 and n >= 6:
            self.dis_lim, self.becm_state = _s16(d[2:4]), d[5]
        elif can_id == 0x231 and n >= 4:
            self.soc = int.from_bytes(d[2:4], "big")
        else:
            return
        self.seen_us[can_id] = now

    def _fresh(self, now: int) -> bool:
        for can_id in IN_IDS:
            lim = EVC_STALE_SOC_US if can_id == 0x231 else EVC_STALE_US
            if can_id not in self.seen_us or ((now - self.seen_us[can_id]) & 0xFFFFFFFF) > lim:
                return False
        return True

    def _why(self, o: Overrides, mode: int, now: int, host_us: int) -> int:
        if not o.on: return W["off"]
        if mode != 0x40: return W["mode"]
        if not self.brake_released: return W["brake"]
        if not self._fresh(now): return W["stale"]
        if self.pedal > EVC_PEDAL_MAX: return W["pedal"]
        if self.mcm_flags != EVC_MCM_OK: return W["mcm"]
        if self.becm_state != EVC_BECM_OK: return W["becm"]
        if not o.evc_on: return W["disarmed"]
        if ((now - host_us) & 0xFFFFFFFF) > EVC_LINK_US: return W["link"]
        if not (self.cut and self.cyl_idle): return W["nocut"]
        if self.exit_warn: return W["exitwarn"]
        if self.gear != EVC_GEAR_D: return W["gear"]
        if self.soc < o.evc_soc_floor: return W["soc"]
        if self.dis_lim < (EVC_DIS_ENTER if self.state == IDLE else EVC_DIS_STAY): return W["dislim"]
        if o.evc_target < EVC_MIN: return W["slider"]
        if self.state == IDLE and not self.ready: return W["zero_first"]
        return W["ok"]

    def _evc(self, o: Overrides, d: bytearray, now: int, host_us: int) -> bool:
        pcm = _s16(d[1:3])
        dt = 0 if self.state == IDLE else (now - self.evc_us) & 0xFFFFFFFF
        dt = min(dt, 100_000)
        self.evc_us = now
        if not o.evc_on:
            self.ready = False
        elif o.evc_target < EVC_MIN:
            self.ready = True
        why = self._why(o, d[0], now, host_us)
        self.why = why
        if why != 0 and why < FIRST_SOFT:
            if self.state != IDLE:
                self.ready = False
            self.state = IDLE
            return False
        if why != 0 and self.state == ACTIVE:
            self.state, self.frm, self.t0 = RAMPOUT, self.out, now
            self.ready = o.evc_on and o.evc_target < EVC_MIN
        if self.state == IDLE:
            if why != 0:
                return False
            self.state, self.out = ACTIVE, pcm
        if self.state == RAMPOUT:
            el = (now - self.t0) & 0xFFFFFFFF
            if el >= EVC_RAMPOUT_US:
                self.state = IDLE
                return False
            out = self.frm + _tdiv((pcm - self.frm) * el, EVC_RAMPOUT_US)
        else:
            goal = max(0, min(o.evc_target, o.evc_cap, self.mcm_max if self.mcm_max is not None else 0))
            out = self.out
            if out < goal:
                out = min(goal, out + EVC_UP_PER_S * dt // 1_000_000)
            elif out > goal:
                out = max(goal, out - EVC_DOWN_PER_S * dt // 1_000_000)
        self.out = max(-32768, min(32767, out))
        d[1:3] = self.out.to_bytes(2, "big", signed=True)
        return True

    def _slew(self, o: Overrides, real: int, now: int) -> int:
        target = o.map_soc(real)
        if not self.soc_valid:
            self.soc_valid, self.soc_rep, self.soc_us = True, (real if o.soc_slew else target), now
        if not o.soc_slew:
            self.soc_rep, self.soc_us = target, now
            return target
        allowed = o.soc_slew * ((now - self.soc_us) & 0xFFFFFFFF) // 1_000_000
        if allowed:
            self.soc_us = now
        if target > self.soc_rep:
            self.soc_rep = min(target, self.soc_rep + allowed)
        elif target < self.soc_rep:
            self.soc_rep = max(target, self.soc_rep - allowed)
        return self.soc_rep

    def apply(self, o: Overrides, can_id: int, data: bytes, from_mcm: bool, now_us: int,
              brake_released: bool | None = None, host_us: int | None = None) -> tuple[bytes, bool]:
        """brake_released: the opto input (None keeps the last value). host_us: last GUI keep-alive (None = now)."""
        if brake_released is not None:
            self.brake_released = brake_released
        host_us = now_us if host_us is None else host_us
        if can_id > 0x7FF:
            return data, False
        d = bytearray(data)
        if from_mcm and can_id == 0x141 and len(d) >= 6:
            self.mcm_max = _s16(d[0:2])
            self.mcm_max_us = now_us
        self._watch(can_id, data, now_us)
        if not o.on:
            self.soc_valid = False
            if can_id == 0x115 and not from_mcm:
                self.state, self.ready, self.why = IDLE, False, W["off"]
            return data, False
        if from_mcm:
            if o.soc_on and can_id in (0x231, 0x307) and len(d) >= 5:
                real = int.from_bytes(d[2:4], "big")
                if real > SOC_MAX:
                    self.soc_valid = False
                    return data, False
                d[2:4] = self._slew(o, real, now_us).to_bytes(2, "big")
            else:
                if not o.soc_on:
                    self.soc_valid = False
                if o.lim_on and can_id == 0x141 and len(d) >= 6:
                    d[0:2] = o.lim_max.to_bytes(2, "big", signed=True)
                    d[2:4] = o.lim_min.to_bytes(2, "big", signed=True)
                else:
                    return data, False
        elif can_id == 0x115 and len(d) >= 4:
            if not self._evc(o, d, now_us, host_us):
                if not (o.req_on and d[0] == 0x40):
                    return data, False
                req = _s16(d[1:3])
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
