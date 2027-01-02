"""Read-only diagnostics over the board's bus 0 (F-CAN, also the OBD port): ISO-TP, OBD-II and UDS reads.

The board must be in diag mode. Its firmware only lets through read services (OBD 01/02/03/07/09/0A, UDS 19/22/3E),
the two clear-DTC services and ISO-TP flow control; see diag_tx_allowed() in main/ctrl.c.
"""
from __future__ import annotations

import queue
import struct
import time
from dataclasses import dataclass

from .link import Frame, Link


@dataclass(frozen=True)
class Ecu:
    name: str
    tx: int
    rx: int


ECUS = [
    Ecu("PCM, OBD-II (7E0)", 0x7E0, 0x7E8),
    Ecu("PCM, Honda 29-bit (11)", 0x18DA11F1, 0x18DAF111),
    Ecu("CVT (1D)", 0x18DA1DF1, 0x18DAF11D),
    Ecu("IMA 03, battery side (HDS)", 0x18DA03F1, 0x18DAF103),
    Ecu("IMA 04, motor side (HDS)", 0x18DA04F1, 0x18DAF104),
    Ecu("PCM, CR-Z address (10)", 0x18DA10F1, 0x18DAF110),   # Peter's CR-Z list; ZE2 not yet confirmed
]
ECU_BY_NAME = {e.name: e for e in ECUS}
DIAG_RX_IDS = {e.rx for e in ECUS}


class DiagError(RuntimeError):
    def __init__(self, msg: str, nrc: int | None = None):
        super().__init__(msg)
        self.nrc = nrc      # negative response code, when the module said no


class IsoTp:
    """Minimal ISO 15765-2 client: single/multi-frame requests and replies, 8-byte frames padded with 00."""

    def __init__(self, link: Link, timeout: float = 1.0):
        self.link, self.timeout = link, timeout
        self._q: queue.Queue[Frame] = queue.Queue()
        self._rx: int | None = None

    def _listen(self, f: Frame):
        if f.id == self._rx and f.flag == "r":
            self._q.put(f)

    def _send(self, can_id: int, payload: bytes):
        self.link.command(f"tx 0 {can_id:X} {payload.ljust(8, b'\0').hex().upper()}")

    def _next(self, deadline: float) -> Frame:
        left = deadline - time.monotonic()
        if left <= 0:
            raise DiagError("no reply")
        try:
            return self._q.get(timeout=left)
        except queue.Empty:
            raise DiagError("no reply") from None

    def request(self, ecu: Ecu, payload: bytes) -> bytes:
        """Send a request, return the positive reply payload. Waits through 7F xx 78 (response pending)."""
        self._rx = ecu.rx
        while not self._q.empty():
            self._q.get_nowait()
        self.link.add_frame_listener(self._listen)
        try:
            self._send_payload(ecu, payload)
            deadline = time.monotonic() + self.timeout
            while True:
                reply = self._receive(ecu, deadline)
                if len(reply) >= 3 and reply[0] == 0x7F and reply[2] == 0x78:
                    deadline = time.monotonic() + 5.0
                    continue
                if reply[:1] == b"\x7f":
                    raise DiagError(f"negative reply {reply.hex(' ')} ({NRC.get(reply[2], 'unknown')})", reply[2])
                if reply[0] != payload[0] + 0x40:
                    raise DiagError(f"unexpected reply {reply.hex(' ')}")
                return reply
        finally:
            self.link.remove_frame_listener(self._listen)

    def _send_payload(self, ecu: Ecu, p: bytes):
        if len(p) <= 7:
            self._send(ecu.tx, bytes([len(p)]) + p)
            return
        self._send(ecu.tx, bytes([0x10 | (len(p) >> 8), len(p) & 0xFF]) + p[:6])
        fc = self._next(time.monotonic() + self.timeout)
        if fc.data[0] >> 4 != 3:
            raise DiagError(f"expected flow control, got {fc.data.hex(' ')}")
        st_min = fc.data[2] / 1000 if fc.data[2] <= 0x7F else 0
        sn, rest = 1, p[6:]
        while rest:
            time.sleep(st_min)
            self._send(ecu.tx, bytes([0x20 | (sn & 0xF)]) + rest[:7])
            rest, sn = rest[7:], sn + 1

    def _receive(self, ecu: Ecu, deadline: float) -> bytes:
        f = self._next(deadline)
        pci = f.data[0] >> 4
        if pci == 0:
            return f.data[1:1 + (f.data[0] & 0xF)]
        if pci != 1:
            raise DiagError(f"unexpected frame {f.data.hex(' ')}")
        total = (f.data[0] & 0xF) << 8 | f.data[1]
        buf = bytearray(f.data[2:])
        self._send(ecu.tx, b"\x30\x00\x00")   # flow control: send everything, no gap
        sn = 1
        while len(buf) < total:
            c = self._next(time.monotonic() + self.timeout)
            if c.data[0] >> 4 != 2 or (c.data[0] & 0xF) != (sn & 0xF):
                raise DiagError("consecutive frame out of sequence")
            buf += c.data[1:]
            sn += 1
        return bytes(buf[:total])


NRC = {0x10: "general reject", 0x11: "service not supported", 0x12: "sub-function not supported",
       0x13: "wrong length", 0x22: "conditions not correct", 0x31: "request out of range",
       0x33: "security access denied", 0x7F: "service not supported in this session"}


# ---- OBD-II mode 01 ----

def _u16(d: bytes) -> int:
    return d[0] << 8 | d[1]


PIDS: dict[int, tuple[str, str, int, object]] = {
    0x04: ("Calculated load", "%", 1, lambda d: d[0] * 100 / 255),
    0x05: ("Coolant temperature", "°C", 1, lambda d: d[0] - 40),
    0x06: ("Short-term fuel trim B1", "%", 1, lambda d: d[0] * 100 / 128 - 100),
    0x07: ("Long-term fuel trim B1", "%", 1, lambda d: d[0] * 100 / 128 - 100),
    0x0B: ("Intake manifold pressure", "kPa", 1, lambda d: d[0]),
    0x0C: ("Engine speed", "rpm", 2, lambda d: _u16(d) / 4),
    0x0D: ("Vehicle speed", "km/h", 1, lambda d: d[0]),
    0x0E: ("Ignition timing advance", "°", 1, lambda d: d[0] / 2 - 64),
    0x0F: ("Intake air temperature", "°C", 1, lambda d: d[0] - 40),
    0x10: ("Mass air flow", "g/s", 2, lambda d: _u16(d) / 100),
    0x11: ("Throttle position", "%", 1, lambda d: d[0] * 100 / 255),
    0x1F: ("Run time since start", "s", 2, lambda d: _u16(d)),
    0x2F: ("Fuel level", "%", 1, lambda d: d[0] * 100 / 255),
    0x33: ("Barometric pressure", "kPa", 1, lambda d: d[0]),
    0x42: ("Control module voltage", "V", 2, lambda d: _u16(d) / 1000),
    0x45: ("Relative throttle position", "%", 1, lambda d: d[0] * 100 / 255),
    0x46: ("Ambient air temperature", "°C", 1, lambda d: d[0] - 40),
    0x49: ("Accelerator pedal position D", "%", 1, lambda d: d[0] * 100 / 255),
    0x5B: ("Hybrid battery pack remaining life", "%", 1, lambda d: d[0] * 100 / 255),
    0x5C: ("Engine oil temperature", "°C", 1, lambda d: d[0] - 40),
}


def supported_pids(tp: IsoTp, ecu: Ecu) -> list[int]:
    out, base = [], 0x00
    while base <= 0xA0:
        try:
            r = tp.request(ecu, bytes([0x01, base]))
        except DiagError:
            break
        mask = int.from_bytes(r[2:6], "big")
        out += [base + i + 1 for i in range(32) if mask & (1 << (31 - i))]
        if not mask & 1:
            break
        base += 0x20
    return [p for p in out if p % 0x20]


def read_pids(tp: IsoTp, ecu: Ecu, pids: list[int] | None = None) -> list[tuple[str, str, str]]:
    """(name, value, unit) for each supported PID; unknown PIDs are shown raw."""
    rows = []
    for pid in pids if pids is not None else supported_pids(tp, ecu):
        try:
            r = tp.request(ecu, bytes([0x01, pid]))[2:]
        except DiagError as e:
            rows.append((f"PID {pid:02X}", str(e), ""))
            continue
        if pid in PIDS:
            name, unit, n, fn = PIDS[pid]
            rows.append((f"{pid:02X} {name}", f"{fn(r[:n]):.2f}".rstrip("0").rstrip("."), unit))
        else:
            rows.append((f"{pid:02X}", r.hex(" "), "raw"))
    return rows


# ---- DTCs ----

def dtc_name(hi: int, lo: int) -> str:
    return "PCBU"[hi >> 6] + f"{(hi >> 4) & 3}{hi & 0xF:X}{lo:02X}"


def obd_dtcs(tp: IsoTp, ecu: Ecu) -> list[tuple[str, str]]:
    rows = []
    for mode, kind in ((0x03, "stored"), (0x07, "pending"), (0x0A, "permanent")):
        try:
            r = tp.request(ecu, bytes([mode]))
        except DiagError as e:
            rows.append((kind, str(e)))
            continue
        body = r[2:] if len(r) % 2 == 0 else r[1:]   # CAN replies carry a count byte
        codes = [dtc_name(body[i], body[i + 1]) for i in range(0, len(body) - 1, 2) if body[i] | body[i + 1]]
        rows += [(kind, c) for c in codes] or [(kind, "none")]
    return rows


def uds_dtcs(tp: IsoTp, ecu: Ecu) -> list[tuple[str, str]]:
    r = tp.request(ecu, b"\x19\x02\xFF")
    recs = [r[i:i + 4] for i in range(3, len(r) - 3, 4)]
    return [(f"status {x[3]:02X}", f"{dtc_name(x[0], x[1])}-{x[2]:02X}") for x in recs] or [("", "none")]


def clear_dtcs(tp: IsoTp, ecu: Ecu) -> str:
    if ecu.tx in (0x7E0, 0x7DF):
        tp.request(ecu, b"\x04")
    else:
        tp.request(ecu, b"\x14\xFF\xFF\xFF")
    return "cleared"


# ---- identification ----

UDS_IDS = {0xF187: "Part number", 0xF18A: "Supplier", 0xF18C: "Serial number", 0xF190: "VIN",
           0xF181: "Software / calibration ID", 0xF188: "ECU software number", 0xF191: "Hardware number",
           0xF195: "Software version", 0xF197: "System name"}
OBD_INFO = {0x02: "VIN", 0x04: "Calibration ID", 0x06: "Calibration verification number", 0x0A: "ECU name"}


def _text(b: bytes) -> str:
    t = b.rstrip(b"\0 ").decode("ascii", "replace")
    return t if t.isprintable() and t else b.hex(" ")


def read_ids(tp: IsoTp, ecu: Ecu) -> list[tuple[str, str]]:
    rows = []
    if ecu.tx in (0x7E0, 0x7DF):
        for pid, name in OBD_INFO.items():
            try:
                r = tp.request(ecu, bytes([0x09, pid]))
                rows.append((name, _text(r[3:]) if pid != 0x06 else r[3:].hex(" ")))
            except DiagError as e:
                rows.append((name, str(e)))
        return rows
    for did, name in UDS_IDS.items():
        try:
            r = tp.request(ecu, struct.pack(">BH", 0x22, did))
            rows.append((f"{did:04X} {name}", _text(r[3:])))
        except DiagError as e:
            rows.append((f"{did:04X} {name}", str(e)))
    return rows


# ---- the HDS IMA data list (grouped 0x22 reads) ----
# Most fields were checked against the HDS screen on J's ZE2 (analysis/drive-logs-2026-12-01/hds_uds_decode.py). The
# others come from the same log and the 2 Jan 2027 bench capture of HDS; the evidence is in id_map.md, "HDS data list".
# Every 2xxx record starts with a 4-byte mask, then its data.

IMA_REQ_03 = bytes.fromhex("22 2012 2001 2010 2013 2020")
IMA_REQ_04 = bytes.fromhex("22 2112 2113 2101")
IMA_REQ_MODULES = bytes.fromhex("22 2011")
# reply layouts: (DID, data length) in request order
LAYOUT_03 = ((0x2012, 36), (0x2001, 36), (0x2010, 36), (0x2013, 36), (0x2020, 36))
LAYOUT_04 = ((0x2112, 36), (0x2113, 63), (0x2101, 36))
LAYOUT_MODULES = ((0x2011, 36),)

Value = float | None      # None: the module has no data for this item (it sends FF)


def _s16(p: bytes, i: int) -> int:
    return struct.unpack_from(">h", p, i)[0]


def _byte(p: bytes, i: int, offset: int = 0) -> Value:
    """One-byte value; FF means no data (bench MCM with nothing to report: HDS gets FF for speed and coolant)."""
    return None if p[i] == 0xFF else p[i] + offset


def _layout_error(p: bytes, layout) -> str | None:
    """The decoders use fixed offsets, so check that every record is where they expect it."""
    want = 1 + sum(2 + n for _, n in layout)
    if len(p) != want:
        return f"reply is {len(p)} bytes, layout expects {want}"
    i = 1
    for did, n in layout:
        if _u16(p[i:i + 2]) != did:
            return f"reply has {p[i:i + 2].hex().upper()} at byte {i}, layout expects {did:04X}"
        i += 2 + n
    return None


def decode_03(p: bytes) -> dict[str, tuple[Value, str]]:
    return {
        "SOC": (p[8], "%"),
        "Engine speed": (_u16(p[45:47]) / 4, "rpm"),
        "Vehicle speed": (_byte(p, 47), "km/h"),
        "MCM supply": (_u16(p[48:50]) / 1000, "V"),
        "DC-DC target": (_u16(p[50:52]) / 1000, "V"),
        "Coolant": (_byte(p, 52, -40), "°C"),
        "Distance since DTC clear": (_u16(p[57:59]), "km"),
        "Battery current": (_s16(p, 83) / 100, "A"),
        "Battery voltage": (_u16(p[85:87]) / 100, "V"),
        "Battery fan speed (inferred)": (_u16(p[87:89]) / 4, "rpm"),
        "HV insulation resistance (inferred)": (_u16(p[90:92]), "kΩ"),
        **{f"Battery temperature sensor {k + 1} voltage": (p[96 + k] / 10, "V") for k in range(3)},
        **{f"Battery temperature {k + 1}": (_s16(p, 99 + 2 * k) / 10, "°C") for k in range(3)},
        "Inverter voltage": (_u16(p[121:123]) / 100, "V"),
        "Inverter current": (_s16(p, 123) / 100, "A"),
        "Torque target": (_s16(p, 125) * 0.02, "Nm"),
        "Torque actual": (_s16(p, 127) * 0.02, "Nm"),
        "Battery module power": (_s16(p, 129), "W"),
        "Charge/discharge amount": (struct.unpack_from(">b", p, 132)[0], "%"),
        "Brake switch": ((p[136] >> 2) & 1, ""),
    }


def decode_04(p: bytes) -> dict[str, tuple[Value, str]]:
    return {
        "Fuel cut": (p[28] & 1, ""),
        "Possible max torque": (_u16(p[29:31]) * 0.01, "Nm"),
        "Possible min torque": (_s16(p, 31) * 0.01, "Nm"),
        "Motor speed (MCM)": (_u16(p[50:52]), "rpm"),
    }


def decode_modules(p: bytes) -> dict[str, tuple[Value, str]]:
    return {f"Battery module {k + 1} voltage": (p[7 + k] / 10, "V") for k in range(7)}


def ima_datalist(tp: IsoTp) -> list[tuple[str, str, str]]:
    rows = []
    for ecu, req, layout, dec in ((ECUS[3], IMA_REQ_03, LAYOUT_03, decode_03),
                                  (ECUS[3], IMA_REQ_MODULES, LAYOUT_MODULES, decode_modules),
                                  (ECUS[4], IMA_REQ_04, LAYOUT_04, decode_04)):
        try:
            p = tp.request(ecu, req)
        except DiagError as e:
            if req != IMA_REQ_MODULES:
                raise
            rows.append(("Battery module voltages", str(e), ""))     # not yet seen on J's car: don't lose the rest
            continue
        if err := _layout_error(p, layout):
            rows.append((ecu.name, err, ""))
            continue
        rows += [(k, "no data" if v is None else f"{v:.2f}".rstrip("0").rstrip("."), u)
                 for k, (v, u) in dec(p).items()]
    return rows


# ---- module discovery: which 18DAxxF1 addresses answer on F-CAN ----

FUNCTIONAL = 0x18DB33F1
KNOWN_ADDRS = {0x0E: "PCM, 2 MB family (RWD header)", 0x01: "HCH2 BCM", 0x02: "HCH2 MCM", 0x03: "IMA battery side (BECM)", 0x04: "IMA motor side (DMCM)",
               0x10: "PCM (CR-Z per Peter)", 0x11: "PCM", 0x1D: "CVT"}
DISCOVER_BLOCK = 8   # rx IDs added to the board's subscription at a time; keeps the sub line under its limits


def _ecu_at(a: int) -> Ecu:
    return Ecu(f"{a:02X}", 0x18DA00F1 | a << 8, 0x18DAF100 | a)


def discover(tp: IsoTp, addrs=range(0x40), probe_timeout: float = 0.15) -> list[tuple[str, str, str]]:
    """TesterPresent (3E 00) to the functional ID, then to each physical address that stayed quiet; any reply,
    negative included, means a module is there. Each one found is asked for F181. Read-only: 3E and 22 only."""
    link, addrs = tp.link, list(addrs)
    how: dict[int, str] = {}

    def heard(f: Frame):
        if f.flag == "r" and (f.id & 0xFFFFFF00) == 0x18DAF100 and (f.id & 0xFF) in block:
            how.setdefault(f.id & 0xFF, "functional")

    quick = IsoTp(link, timeout=probe_timeout)
    try:
        for i in range(0, len(addrs), DISCOVER_BLOCK):
            block = addrs[i:i + DISCOVER_BLOCK]
            link.set_interest("diag", DIAG_RX_IDS | {0x18DAF100 | a for a in block})
            link.add_frame_listener(heard)
            try:
                tp._send(FUNCTIONAL, b"\x02\x3e\x00")
                time.sleep(0.25)
            finally:
                link.remove_frame_listener(heard)
            for a in block:
                if a in how:
                    continue
                try:
                    quick.request(_ecu_at(a), b"\x3e\x00")
                    how[a] = "physical"
                except DiagError as e:
                    if str(e).startswith("negative"):
                        how[a] = "physical (negative reply)"
            for a in block:
                if a in how:
                    try:
                        how[a] += ", F181 " + _text(tp.request(_ecu_at(a), b"\x22\xf1\x81")[3:])
                    except DiagError as e:
                        how[a] += f", F181 {e}"
    finally:
        link.set_interest("diag", DIAG_RX_IDS)
    return [(f"18DA{a:02X}F1  {KNOWN_ADDRS.get(a, 'unknown')}", v, "") for a, v in sorted(how.items())]


# ---- DID scan and poll (ported from J's MCMreader did_scan.cpp: 0x22 only, no session, no security access) ----

SCAN_MODULES = {"03 IMA battery side (BECM)": 0x03, "04 IMA motor side (DMCM)": 0x04, "11 PCM": 0x11,
                "10 PCM, CR-Z address": 0x10, "1D CVT": 0x1D}
NRC_NOT_SUPPORTED = 0x31     # requestOutOfRange: the normal "no such DID", not listed
SCAN_MAX_TIMEOUTS = 20       # in a row: module asleep or bus problem, stop


def _ascii(b: bytes) -> str:
    return "".join(chr(c) if 0x20 <= c < 0x7F else "." for c in b)


def did_scan(tp: IsoTp, addr: int, first: int, last: int, stop=None, progress=None,
             gap_s: float = 0.0) -> list[tuple[str, str, str]]:
    """ReadDataByIdentifier for every DID in [first, last]. Rows: (DID, hex, ascii or NRC). DIDs answering 0x31
    are skipped; other negative replies are listed (0x33 = needs security access, 0x22 = conditions). Stops after
    20 timeouts in a row, or when stop() is true. progress(did, found) is called every 256 DIDs."""
    ecu = _ecu_at(addr)
    rows, timeouts = [], 0
    for did in range(first, last + 1):
        if stop and stop():
            rows.append(("stopped", f"at {did:04X}", ""))
            break
        try:
            r = tp.request(ecu, struct.pack(">BH", 0x22, did))
            data = r[3:]
            rows.append((f"{did:04X}", data.hex(" ").upper(), f"{len(data)} B |{_ascii(data)}|"))
            timeouts = 0
        except DiagError as e:
            if e.nrc is not None:
                timeouts = 0
                if e.nrc != NRC_NOT_SUPPORTED:
                    rows.append((f"{did:04X}", f"NRC {e.nrc:02X}", NRC.get(e.nrc, "unknown")))
            else:
                timeouts += 1
                if timeouts >= SCAN_MAX_TIMEOUTS:
                    rows.append(("stopped", f"{SCAN_MAX_TIMEOUTS} timeouts in a row at {did:04X}",
                                 "module asleep or bus problem"))
                    break
        if progress and (did & 0xFF == 0xFF or did == last):
            progress(did, sum(1 for r in rows if not r[1].startswith("NRC")))
        if gap_s:
            time.sleep(gap_s)
    return rows


def did_poll(tp: IsoTp, addr: int, dids: list[int]) -> dict[int, bytes | None]:
    """One pass over the DIDs; None where the module didn't give a positive reply."""
    ecu, out = _ecu_at(addr), {}
    for did in dids:
        try:
            out[did] = tp.request(ecu, struct.pack(">BH", 0x22, did))[3:]
        except DiagError:
            out[did] = None
    return out
