"""Use a CAN adapter on the OBD port (or a bench PCM's F-CAN) instead of the logger board.

CanLink speaks the same command set as the board's control port (link.Link), so the whole GUI works unchanged:
it behaves like the board permanently in diag mode on one bus (bus 0 = F-CAN). Transmits pass the same read-only
guard as the board firmware (diag_tx_allowed() in tools/insight-can-logger/main/ctrl.c): OBD 01/02/03/04/07/09/0A,
UDS 14/19/22/3E, and ISO-TP flow control. Sessions, security access, memory reads/writes and routines are refused.

Adapters (tools/pcm-flash/canbus.py): "j2534" (OpenPort 2.0; on Linux via dschultzca/j2534), "slcan:/dev/ttyACM0"
(CANable), "socketcan:can0", "gs_usb".
"""
from __future__ import annotations

import sys
import threading
import time
from pathlib import Path
from typing import Callable

from .link import BoardError, Frame

PCM_FLASH = Path(__file__).resolve().parents[2] / "pcm-flash"
if str(PCM_FLASH) not in sys.path:
    sys.path.insert(0, str(PCM_FLASH))

READ_SERVICES = {0x01, 0x02, 0x03, 0x07, 0x09, 0x0A, 0x04, 0x14, 0x19, 0x22, 0x3E}


def diag_id(can_id: int) -> bool:
    if can_id <= 0x7FF:
        return can_id == 0x7DF or 0x7E0 <= can_id <= 0x7E7
    return can_id == 0x18DB33F1 or (can_id & 0xFFFF00FF) == 0x18DA00F1


class DiagGuard:
    """Python copy of the firmware's diag_tx_allowed(): only read requests and their ISO-TP plumbing."""

    def __init__(self):
        self.ff_id, self.ff_t, self.cf_left = 0, 0.0, 0

    def allowed(self, can_id: int, d: bytes, now: float | None = None) -> bool:
        now = time.monotonic() if now is None else now
        if not diag_id(can_id) or len(d) < 1:
            return False
        pci = d[0] >> 4
        if pci == 0:
            return 1 <= (d[0] & 0xF) <= 7 and len(d) >= 2 and d[1] in READ_SERVICES
        if pci == 1:
            total = (d[0] & 0xF) << 8 | (d[1] if len(d) > 1 else 0)
            if len(d) < 3 or d[2] != 0x22 or not 8 <= total <= 64:
                return False
            self.ff_id, self.ff_t, self.cf_left = can_id, now, (total - 6 + 6) // 7
            return True
        if pci == 2:
            if self.cf_left and can_id == self.ff_id and now - self.ff_t < 1.0:
                self.cf_left -= 1
                return True
            return False
        if pci == 3:
            return (d[0] & 0xF) <= 2
        return False


class CanLink:
    """link.Link look-alike on a python-can bus. Mode is always "diag"; overrides don't exist without the board."""

    def __init__(self, bus, on_frame: Callable[[Frame], None] | None = None,
                 on_log: Callable[[str], None] | None = None, name: str = "adapter"):
        self.bus, self.name = bus, name
        self._frame_cbs: list[Callable[[Frame], None]] = [on_frame] if on_frame else []
        self._on_log = on_log
        self._interest: dict[str, set[int]] = {}
        self._want: set[int] = set()
        self._last: dict[int, float] = {}
        self.gap_ms = 100
        self.guard = DiagGuard()
        self.stats = {"rx0": 0, "txd": 0, "refused": 0}
        self._closed = False
        self._t0 = time.monotonic()
        self._reader = threading.Thread(target=self._read, daemon=True, name="obd-link")
        self._reader.start()

    @classmethod
    def open(cls, spec: str, **kw) -> "CanLink":
        import canbus
        try:
            bus = canbus.open_bus(spec)
        except Exception as e:      # python-can raises several types; the GUI shows the text
            raise OSError(f"{spec}: {e}") from e
        return cls(bus, name=spec, **kw)

    def add_frame_listener(self, cb):
        self._frame_cbs.append(cb)

    def remove_frame_listener(self, cb):
        if cb in self._frame_cbs:
            self._frame_cbs.remove(cb)

    @property
    def closed(self) -> bool:
        return self._closed

    def _read(self):
        while not self._closed:
            try:
                m = self.bus.recv(0.2)
            except Exception as e:  # adapter unplugged
                if self._on_log:
                    self._on_log(f"adapter: {e}")
                break
            if m is None or m.is_error_frame or m.is_remote_frame:
                continue
            self.stats["rx0"] += 1
            cid, now = m.arbitration_id, time.monotonic()
            if cid not in self._want:
                continue
            if cid < 0x700:          # thin broadcast traffic like the board does; diagnostics never
                if now - self._last.get(cid, 0) < self.gap_ms / 1000:
                    continue
                self._last[cid] = now
            f = Frame(int((now - self._t0) * 1e6), 0, cid, bytes(m.data), "r")
            for cb in list(self._frame_cbs):
                cb(f)
        self._closed = True

    def command(self, cmd: str, timeout: float = 2.0) -> str:
        if self._closed:
            raise BoardError("not connected")
        a = cmd.split()
        if a[0] == "hello":
            return f"ok {self.name} direct OBD adapter mode=diag"
        if a[0] == "mode":
            if len(a) == 2 and a[1] != "diag":
                raise BoardError("an OBD adapter is always in diag mode (tap/inline need the logger board)")
            return "ok mode=diag"
        if a[0] in ("ovr", "off"):
            if a[0] == "ovr" and "on=1" in a:
                raise BoardError("overrides need the logger board wired inline")
            from .overrides import Overrides
            return "ok " + Overrides().command()
        if a[0] == "stat":
            s = self.stats
            return (f"ok stat mode=diag ovr=0 up0=1 up1=0 rx0={s['rx0']} rx1=0 fwd0=0 fwd1=0 rw=0 "
                    f"txd={s['txd']} drop={s['refused']} err0=0 err1=0")
        if a[0] == "sub":
            return "ok sub"
        if a[0] == "tx":
            if len(a) != 4 or a[1] != "0":
                raise BoardError("tx needs bus 0")
            can_id, data = int(a[2], 16), bytes.fromhex(a[3])
            if not self.guard.allowed(can_id, data):
                self.stats["refused"] += 1
                raise BoardError("not a permitted diagnostic read")
            import can
            self.bus.send(can.Message(arbitration_id=can_id, is_extended_id=can_id > 0x7FF, data=data))
            self.stats["txd"] += 1
            return "ok tx"
        raise BoardError(f"unknown command {a[0]}")

    def set_interest(self, owner: str, ids: set[int] | None):
        if ids:
            self._interest[owner] = set(ids)
        else:
            self._interest.pop(owner, None)
        self._want = set().union(*self._interest.values()) if self._interest else set()

    def close(self):
        self._closed = True
        self._reader.join(timeout=1)
        self.bus.shutdown()
