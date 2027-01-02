"""A simulated logger board on localhost, speaking the same control protocol, for trying the GUI off the car and for
the tests. It makes plausible IMA-CAN and F-CAN traffic, answers a few OBD/UDS reads, and applies overrides in
inline mode with the Python copy of the rewrite rules.

    python -m insight_live.sim            # then connect the GUI to 127.0.0.1
"""
from __future__ import annotations

import math
import socket
import socketserver
import threading
import time

from .diag import LAYOUT_03, LAYOUT_04
from .overrides import STATE_NAMES, WHY, Overrides, Rewriter, with_checksum

PERIODS_MS = {0x111: 10, 0x115: 10, 0x12F: 10, 0x13D: 10, 0x141: 10, 0x169: 10, 0x173: 10, 0x179: 10, 0x17D: 10,
              0x231: 40, 0x261: 40, 0x307: 100, 0x158: 10, 0x17C: 10, 0x1CF: 20}
FCAN = {0x158, 0x17C, 0x1CF}
PCM_SIDE = {0x115, 0x12F, 0x13D, 0x173, 0x17D}   # inline: these arrive on bus 0, everything else from the MCM
LINK_TIMEOUT_S = 1.5

VIN = b"ZE2-1212520SIM0001"
IMA_03 = b"\x62" + b"".join(d.to_bytes(2, "big") + bytes(n) for d, n in LAYOUT_03)
IMA_04 = b"\x62" + b"".join(d.to_bytes(2, "big") + bytes(n) for d, n in LAYOUT_04)
SIM_ADDRS = {0x03, 0x04, 0x11, 0x1D}    # 29-bit diag addresses that answer; 0x10 (CR-Z PCM) is absent
SIM_FUNCTIONAL_DEAF = {0x1D}            # answers physical requests only, so discovery must sweep


def _ima03(soc: int, volts: float, amps: float) -> bytes:
    p = bytearray(IMA_03)
    p[8] = soc
    p[85:87] = int(volts * 100).to_bytes(2, "big")
    p[83:85] = int(amps * 100).to_bytes(2, "big", signed=True)
    p[52] = 85 + 40
    for k in range(3):
        p[96 + k] = 27
        p[99 + 2 * k:101 + 2 * k] = (200 + k).to_bytes(2, "big")
    return bytes(p)


class SimBoard:
    def __init__(self):
        self.mode = "tap"
        self.ovr = Overrides()
        self.rw = Rewriter()
        self.t0 = time.monotonic()
        self.counter = 0
        self.lock = threading.Lock()
        self.sessions: list["_Session"] = []
        self.sent: list[tuple[int, bytes]] = []   # diag frames the GUI transmitted
        self.stats = {"rx0": 0, "rx1": 0, "rw": 0, "txd": 0}
        self.brake_released = True              # the opto input; tests flip it
        self.coast: bool | None = None          # None = cycle; tests pin it
        self.host_t = 0.0                       # last keep-alive, monotonic seconds
        self.dids = {0x03: {0x2012: None, 0x2001: bytes([0x12, 0x34]), 0x2600: b"SIM-BECM",
                            0x2011: bytes([0xFE, 0, 0, 0]) + bytes([200] * 7) + bytes(25)},
                     0x04: {0x2112: None, 0x2700: bytes([1, 2, 3])}}   # DIDs that answer (None = built live)

    # -- traffic --
    def now_us(self) -> int:
        return int((time.monotonic() - self.t0) * 1e6) & 0xFFFFFFFF

    def car(self, t: float) -> dict:
        """Cruise, then a 20 s foot-off coast in every 30 s (fuel cut, all-cylinder idle, light regen)."""
        soc = 5500 + int(1500 * math.sin(t / 20))
        coast = (t % 30) >= 10 if self.coast is None else self.coast
        rpm = 1200 if coast else 1500 + int(800 * math.sin(t / 3))
        req = -800 if coast else int(1500 * math.sin(t / 2))
        return {"soc": soc, "rpm": rpm, "req": req, "max": 4000 - rpm // 2, "volts": 140.0, "speed": 60.0,
                "coast": coast, "pedal": 24 if coast else 60, "dis": 9000 if soc > 3000 else 0}

    def build(self, can_id: int, c: dict) -> bytes:
        cnt = (self.counter & 3) << 4
        if can_id == 0x111:
            d = c["rpm"].to_bytes(2, "big") + int(c["volts"] * 100).to_bytes(2, "big") + bytes([1, 0x88, cnt])
        elif can_id == 0x115:
            d = bytes([0x40]) + c["req"].to_bytes(2, "big", signed=True) + bytes([0, 0, 1, 0x10, cnt])
        elif can_id == 0x141:
            d = (c["max"].to_bytes(2, "big") + (-4500).to_bytes(2, "big", signed=True)
                 + max(min(c["req"], c["max"]), -4500).to_bytes(2, "big", signed=True) + bytes([1, cnt]))
        elif can_id == 0x169:
            d = (c["req"] * 2).to_bytes(2, "big", signed=True) + bytes([0xE4, 0x0C, 0x27, 0x10, 4, cnt])
        elif can_id == 0x179:
            d = bytes([0xDE, 0xB6]) + c["dis"].to_bytes(2, "big", signed=True) + bytes([0x40, 0x03, 0x07, cnt])
        elif can_id == 0x12F:
            d = bytes([0, 0xF5, 0x02, 0x55, 0, 0, c["pedal"], cnt])
        elif can_id == 0x13D:
            d = bytes([0, 0, 0x4E, 0x20, 1 << 5, 0, 0, cnt])          # D
        elif can_id == 0x173:
            d = bytes([0x04, 0x80 if c["coast"] else 0, 0xEE, 0, 0, 0, 0, cnt])
        elif can_id == 0x17D:
            d = c["rpm"].to_bytes(2, "big") + bytes([1 if c["coast"] else 0, 0x75, 0xEE, 0, 0, cnt])
        elif can_id == 0x231:
            d = bytes([0x30, 0]) + c["soc"].to_bytes(2, "big") + bytes([0, 0x80, cnt])
        elif can_id == 0x261:
            d = (5000).to_bytes(2, "big") + (-5000).to_bytes(2, "big", signed=True) + bytes([cnt])
        elif can_id == 0x307:
            d = bytes([0, 183]) + c["soc"].to_bytes(2, "big") + bytes([cnt])
        elif can_id == 0x158:
            v = int(c["speed"] * 100).to_bytes(2, "big")
            d = v + bytes(2) + v + bytes([0, cnt])
        elif can_id == 0x17C:
            d = bytes(2) + c["rpm"].to_bytes(2, "big") + bytes([0, 0, 0, cnt])
        else:  # 0x1CF
            d = bytes([0x90, 0x04, 0, 0, 0, 3, 0, cnt])
        return with_checksum(can_id, d)

    def run(self, stop: threading.Event):
        next_due = {i: 0.0 for i in PERIODS_MS}
        while not stop.is_set():
            t = time.monotonic() - self.t0
            c = self.car(t)
            for can_id, per in PERIODS_MS.items():
                if t < next_due[can_id]:
                    continue
                next_due[can_id] = t + per / 1000
                self.counter += 1
                data = self.build(can_id, c)
                if self.mode == "inline":
                    if can_id in FCAN:
                        continue     # inline wiring has no F-CAN
                    bus = 0 if can_id in PCM_SIDE else 1
                else:
                    bus = 0 if can_id in FCAN else 1
                self.emit(bus, can_id, data, "r")
                if self.mode == "inline":
                    with self.lock:
                        if (self.ovr.on or self.ovr.evc_on) and time.monotonic() - self.host_t > LINK_TIMEOUT_S:
                            self.ovr = self.ovr.replace(on=False, evc_on=False)   # link watchdog, as the board
                        host_us = int((self.host_t - self.t0) * 1e6) & 0xFFFFFFFF
                        out, changed = self.rw.apply(self.ovr, can_id, data, bus == 1, self.now_us(),
                                                     brake_released=self.brake_released, host_us=host_us)
                    if changed:
                        self.stats["rw"] += 1
                        self.emit(1 - bus, can_id, out, "w")
            time.sleep(0.002)

    def emit(self, bus: int, can_id: int, data: bytes, flag: str):
        self.stats[f"rx{bus}"] += flag == "r"
        line = f"f {self.now_us()} {bus} {can_id:X} {data.hex().upper()} {flag}\n"
        for s in list(self.sessions):
            if s.wants(bus, can_id):
                s.send(line)

    # -- diagnostics --
    def diag_reply(self, tx_id: int, payload: bytes) -> tuple[int, bytes] | None:
        rx_id = 0x7E8 if tx_id in (0x7E0, 0x7DF) else 0x18DAF100 | ((tx_id >> 8) & 0xFF)
        if tx_id > 0x7FF and (rx_id & 0xFF) not in SIM_ADDRS:
            return None                                                  # nobody at that address
        sid = payload[0]
        if sid == 0x3E:
            return rx_id, bytes([0x7E, payload[1] & 0x7F])
        c = self.car(time.monotonic() - self.t0)
        if sid == 0x01 and payload[1] == 0x00:
            return rx_id, bytes([0x41, 0, 0x18, 0x18, 0, 0])            # PIDs 04 05 0C 0D supported
        if sid == 0x01 and payload[1] == 0x0C:
            return rx_id, bytes([0x41, 0x0C]) + (c["rpm"] * 4).to_bytes(2, "big")
        if sid == 0x01 and payload[1] == 0x0D:
            return rx_id, bytes([0x41, 0x0D, int(c["speed"])])
        if sid == 0x01 and payload[1] == 0x05:
            return rx_id, bytes([0x41, 0x05, 125])
        if sid == 0x01 and payload[1] == 0x04:
            return rx_id, bytes([0x41, 0x04, 80])
        if sid == 0x03:
            return rx_id, bytes([0x43, 1, 0x0A, 0x7F])                  # P0A7F
        if sid in (0x07, 0x0A):
            return rx_id, bytes([sid + 0x40, 0])
        if sid == 0x04 or sid == 0x14:
            return rx_id, bytes([sid + 0x40])
        if sid == 0x09 and payload[1] == 0x02:
            return rx_id, bytes([0x49, 0x02, 1]) + VIN[:17]
        if sid == 0x22 and payload[1:3] == b"\xF1\x90":
            return rx_id, b"\x62\xF1\x90" + VIN[:17]
        if sid == 0x22 and payload[1:3] == b"\xF1\x81":
            return rx_id, b"\x62\xF1\x81" + b"37805-RBJ-3150"
        if sid == 0x22 and payload[1:3] == b"\x20\x12" and rx_id == 0x18DAF103:
            return rx_id, _ima03(c["soc"] // 100, c["volts"], 12.5)
        if sid == 0x22 and payload[1:3] == b"\x21\x12" and rx_id == 0x18DAF104:
            p = bytearray(IMA_04)
            p[29:31] = (c["max"] * 2).to_bytes(2, "big")
            p[50:52] = c["rpm"].to_bytes(2, "big")
            return rx_id, bytes(p)
        if sid == 0x22 and len(payload) == 3 and (rx_id & 0xFF) in self.dids:
            did = int.from_bytes(payload[1:3], "big")
            known = self.dids[rx_id & 0xFF]
            if did not in known:
                return rx_id, bytes([0x7F, 0x22, 0x31])
            v = known[did]
            return rx_id, b"\x62" + payload[1:3] + (v if v is not None else bytes([c["soc"] // 100, 0]))
        if sid == 0x19:
            return rx_id, bytes([0x59, 0x02, 0xFF, 0x0A, 0x7F, 0x00, 0x08])
        return rx_id, bytes([0x7F, sid, 0x11])


class _Session(socketserver.StreamRequestHandler):
    board: SimBoard

    def setup(self):
        super().setup()
        self.sub: set[int] = set()
        self.all = False
        self.wlock = threading.Lock()
        self.isotp_in: dict[int, tuple[int, bytearray]] = {}
        self.isotp_out: dict[int, list[bytes]] = {}
        self.board.sessions.append(self)

    def finish(self):
        self.board.sessions.remove(self)
        super().finish()

    def wants(self, bus: int, can_id: int) -> bool:
        return self.all or can_id in self.sub

    def send(self, line: str):
        try:
            with self.wlock:
                self.wfile.write(line.encode())
        except OSError:
            pass

    def handle(self):
        for raw in self.rfile:
            line = raw.decode().strip()
            if line:
                self.send(self.cmd(line) + "\n")

    def cmd(self, line: str) -> str:
        b, a = self.board, line.split()
        if a[0] == "hello":
            return f"ok insight-can-logger proto=2 mode={b.mode} sim=1"
        if a[0] == "mode":
            if len(a) == 2:
                if a[1] not in ("tap", "diag", "inline"):
                    return "err mode is tap, diag or inline"
                if a[1] != "inline":
                    b.ovr = b.ovr.replace(on=False)
                b.mode = a[1]
            return f"ok mode={b.mode}"
        if a[0] in ("ovr", "off"):
            with b.lock:
                o = b.ovr.replace()
                if a[0] == "off":
                    o.on = o.evc_on = False
                for kv in a[1:]:
                    k, _, v = kv.partition("=")
                    vals = [int(x) for x in v.split(",")]
                    if k == "on":
                        o.on = bool(vals[0])
                    elif k == "soc":
                        o.soc_on, o.soc_in_lo, o.soc_out_lo, o.soc_knee, o.soc_slew = bool(vals[0]), *vals[1:]
                    elif k == "lim":
                        o.lim_on, o.lim_max, o.lim_min = bool(vals[0]), *vals[1:]
                    elif k == "req":
                        o.req_on, o.req_gain = bool(vals[0]), vals[1]
                    elif k == "evc":
                        o.evc_on, o.evc_target, o.evc_cap, o.evc_soc_floor = bool(vals[0]), *vals[1:]
                    else:
                        return "err unknown key"
                if o.check():
                    return f"err {o.check()}"
                if len(a) > 1:
                    b.host_t = time.monotonic()
                b.ovr = o
            return "ok " + o.command()
        if a[0] == "hb":
            with b.lock:
                b.host_t = time.monotonic()
                r = b.rw
                out = r.out if r.state else 0
                soc = r.soc_rep if r.soc_valid else -1
                return (f"ok hb ovr={int(b.ovr.on)} evc={STATE_NAMES[r.state]} why={WHY[r.why]} out={out} "
                        f"brake={int(not b.brake_released)} soc={soc}")
        if a[0] == "sub":
            self.sub = {int(x, 16) for x in a[2:] if x != "*"}
            self.all = "*" in a[2:]
            return f"ok sub n={len(self.sub)} all={int(self.all)} gap={a[1] if len(a) > 1 else 0}"
        if a[0] == "stat":
            s = b.stats
            return (f"ok stat mode={b.mode} ovr={int(b.ovr.on)} up0=1 up1=1 rx0={s['rx0']} rx1={s['rx1']} fwd0=0 fwd1=0 "
                    f"rw={s['rw']} txd={s['txd']} drop=0 err0=0 err1=0")
        if a[0] == "tx":
            if b.mode != "diag" or a[1] != "0":
                return "err tx needs diag mode, bus 0"
            can_id, data = int(a[2], 16), bytes.fromhex(a[3])
            b.stats["txd"] += 1
            b.sent.append((can_id, data))
            threading.Thread(target=self._isotp, args=(can_id, data), daemon=True).start()
            return "ok tx"
        return f"err unknown command {a[0]}"

    # ISO-TP on the ECU side
    def _isotp(self, can_id: int, d: bytes):
        time.sleep(0.003)
        pci = d[0] >> 4
        if pci == 0:
            self._answer(can_id, d[1:1 + (d[0] & 0xF)])
        elif pci == 1:
            self.isotp_in[can_id] = ((d[0] & 0xF) << 8 | d[1], bytearray(d[2:]))
            rx = 0x18DAF100 | ((can_id >> 8) & 0xFF) if can_id > 0x7FF else can_id + 8
            self._frame(rx, b"\x30\x00\x00" + bytes(5))
        elif pci == 2 and can_id in self.isotp_in:
            total, body = self.isotp_in[can_id]
            body += d[1:]
            if len(body) >= total:
                del self.isotp_in[can_id]
                self._answer(can_id, bytes(body[:total]))
        elif pci == 3 and can_id in self.isotp_out:
            rx, chunks = self.isotp_out.pop(can_id)
            for c in chunks:
                self._frame(rx, c)

    def _answer(self, can_id: int, payload: bytes):
        if can_id == 0x18DB33F1:   # functional: every module answers a single-frame request
            for a in sorted(SIM_ADDRS - SIM_FUNCTIONAL_DEAF):
                rx, p = self.board.diag_reply(0x18DA00F1 | a << 8, payload)
                if len(p) <= 7:
                    self._frame(rx, bytes([len(p)]) + p)
            return
        r = self.board.diag_reply(can_id, payload)
        if not r:
            return
        rx, p = r
        if len(p) <= 7:
            self._frame(rx, bytes([len(p)]) + p)
            return
        self._frame(rx, bytes([0x10 | len(p) >> 8, len(p) & 0xFF]) + p[:6])
        rest, sn, chunks = p[6:], 1, []
        while rest:
            chunks.append(bytes([0x20 | (sn & 0xF)]) + rest[:7])
            rest, sn = rest[7:], sn + 1
        self.isotp_out[can_id] = (rx, chunks)

    def _frame(self, can_id: int, data: bytes):
        self.board.emit(0, can_id, data.ljust(8, b"\0"), "r")


def serve(host: str = "127.0.0.1", port: int = 2323) -> tuple[socketserver.ThreadingTCPServer, SimBoard]:
    board = SimBoard()
    handler = type("Handler", (_Session,), {"board": board})
    socketserver.ThreadingTCPServer.allow_reuse_address = True
    srv = socketserver.ThreadingTCPServer((host, port), handler)
    srv.daemon_threads = True
    stop = threading.Event()
    threading.Thread(target=board.run, args=(stop,), daemon=True).start()
    threading.Thread(target=srv.serve_forever, daemon=True).start()
    srv.stop_event = stop
    return srv, board


def main():
    srv, _ = serve()
    print(f"simulated board on {srv.server_address[0]}:{srv.server_address[1]}; Ctrl-C to stop")
    try:
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        srv.shutdown()


if __name__ == "__main__":
    main()
