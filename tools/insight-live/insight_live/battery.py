"""Battery panel: the BECM's IMA-CAN frames as readable limits, SOC and flags.

Layouts and nominal values are from the friend's BECM J550 map, checked on the 1 Dec logs
(analysis/becm-can-map/README.md): 0x179 B0-1 charge / B2-3 discharge allowance at 1 W/LSB, 0x169 targets lead
them, B4 = 0x40, B5 = 3, B6 = 7 (bit3 also seen set, meaning open), 0x169 B6 = 4, 0x261 +-100 Nm.
Works in tap mode (IMA-CAN on bus 1) and inline mode (MCM side is bus 1).
"""
from __future__ import annotations

import time
from dataclasses import dataclass

from .decode import Value

OK, NOTE, WARN, MISSING = "ok", "note", "warn", "missing"
STALE_S = 1.0

# 0x179 B6 (DBC Flags_D7) bit names from the BECM map
B6_BITS = {7: "EBF", 6: "EBC", 4: "EBD", 3: "EBE", 2: "EC2", 1: "EC1", 0: "EC0"}
B6_NOMINAL = 0x07
B6_OPEN = 0x08     # EBE: set in four 25-35 s windows on 1 Dec, meaning open


@dataclass
class Row:
    item: str
    value: str
    unit: str
    status: str
    note: str = ""


def _get(values: dict, can_id: int, sig: str, now: float) -> Value | None:
    v = values.get((1, can_id, sig))
    return v if v is not None and now - v.t < STALE_S else None


def _num(v: Value | None) -> float | None:
    return float(v.value) if v is not None and not isinstance(v.value, str) else None


def _fmt(x: float | None, nd: int = 0) -> str:
    return "–" if x is None else f"{x:.{nd}f}"


def b6_text(b6: int) -> tuple[str, str]:
    names = [n for b, n in sorted(B6_BITS.items(), reverse=True) if b6 >> b & 1]
    if b6 == B6_NOMINAL:
        return OK, "EC0 EC1 EC2 (as every logged drive)"
    if b6 == B6_NOMINAL | B6_OPEN:
        return NOTE, "EBE also set: seen in 25-35 s windows on 1 Dec, meaning still open; log it with HDS data"
    return WARN, "unexpected: " + (" ".join(names) or "none set")


def rows(values: dict, now: float | None = None) -> list[Row]:
    now = time.monotonic() if now is None else now
    g = lambda i, s: _get(values, i, s, now)  # noqa: E731
    soc_v = g(0x231, "SOC")
    soc, volts, power = _num(soc_v), _num(g(0x111, "HV_DC_Voltage")), _num(g(0x169, "BatteryPower"))
    dis, chg = _num(g(0x179, "DischargeLimit")), _num(g(0x179, "ChargeLimit"))
    dis_t, chg_t = _num(g(0x169, "DischargeLimitTarget")), _num(g(0x169, "ChargeLimitTarget"))
    tq_pos, tq_neg = _num(g(0x261, "TorqueLimitPos")), _num(g(0x261, "TorqueLimitNeg"))
    temp = _num(g(0x307, "BatteryTemp"))
    out: list[Row] = []

    def add(item, x, unit, nd=0, status=None, note=""):
        out.append(Row(item, _fmt(x, nd), unit, status or (MISSING if x is None else OK), note))

    sent = soc_v.sent_now(now) if soc_v is not None else None
    add("SOC (real, from the BECM)", soc, "%", 2)
    if sent is not None:
        add("SOC the PCM sees (board remap)", float(sent), "%", 2, NOTE, "inline SOC remap active")
    add("Battery temperature (0x307, inferred)", temp, "°C")
    add("Pack voltage (MCM 0x111)", volts, "V", 1)
    add("Battery power (0x169, + = discharge)", power, "W")
    cur = power / volts if power is not None and volts else None
    add("Pack current (power ÷ voltage)", cur, "A", 1)
    add("Discharge (assist) allowance, 0x179", dis, "W",
        status=None if dis is None else (WARN if dis < 1500 else OK),
        note="" if dis is None or dis >= 1500 else "below 1500 W: assist and EV are capped to this, and J-series CVTs want more")
    add("  target (0x169, leads by the ramp)", dis_t, "W")
    add("Charge (regen) allowance, 0x179", chg, "W")
    add("  target (0x169)", chg_t, "W")
    if dis is not None and power is not None:
        head = dis - power
        add("Assist headroom (allowance - power)", head, "W", status=WARN if head < 500 else OK)
    if chg is not None and power is not None:
        add("Regen headroom (power - allowance)", power - chg, "W")
    add("Torque limit + (0x261)", tq_pos, "Nm", 1,
        status=None if tq_pos is None else (WARN if tq_pos == 0 else OK),
        note="0 = BECM special state: no assist" if tq_pos == 0 else "")
    add("Torque limit - (0x261)", tq_neg, "Nm", 1)

    st = _num(g(0x179, "BecmState"))
    out.append(Row("BECM state (0x179 B5)", _fmt(st), "", MISSING if st is None else (OK if st == 3 else WARN),
                   "" if st in (None, 3) else "not 3 (every logged drive was 3); EV cruise slider refuses"))
    b6 = _num(g(0x179, "Flags_D7"))
    if b6 is None:
        out.append(Row("BECM flags (0x179 B6)", "–", "", MISSING))
    else:
        s, n = b6_text(int(b6))
        out.append(Row("BECM flags (0x179 B6)", f"0x{int(b6):02X}", "", s, n))
    b7, b6f = _num(g(0x179, "Flag_D5b7")), _num(g(0x179, "Flag_D5b6"))
    if b7 is not None and b6f is not None:
        good = b7 == 0 and b6f == 1
        out.append(Row("0x179 B4 flags (E98 / EC3)", f"b6={int(b6f)} b7={int(b7)}", "", OK if good else WARN,
                       "" if good else "differs from every logged drive (b6=1, b7=0)"))
    f169 = _num(g(0x169, "Flags_D7"))
    if f169 is not None:
        out.append(Row("0x169 B6 flags", f"0x{int(f169):02X}", "", OK if f169 == 4 else WARN,
                       "" if f169 == 4 else "logged constant 4"))
    return out


def faults(values: dict, now: float | None = None) -> list[str]:
    """Plain-language warnings, for the status line."""
    return [f"{r.item}: {r.note or r.value}" for r in rows(values, now) if r.status == WARN]
