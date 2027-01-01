"""Connection to the logger board's control port: TCP 2323 over its Wi-Fi hotspot, or the USB serial console.

Protocol (tools/insight-can-logger/main/ctrl.h): one command per line, one `ok ...`/`err ...` reply each;
subscribed frames arrive as `f <ts_us> <bus> <id> <hex> <r|w>`. Anything else on the serial port is the board's
log output. SavvyCAN keeps using GVRET on port 23 at the same time.
"""
from __future__ import annotations

import os
import queue
import re
import socket
import threading
from dataclasses import dataclass
from typing import Callable

DEFAULT_HOST = "192.168.4.1"
CTRL_PORT = 2323
SERIAL_BAUD = 921600
# USB-to-serial chips fitted to ESP32 DevKitC boards and their clones: CP210x, CH340, CH9102, ESP32-S3 native USB
_ESP32_USB = {(0x10C4, 0xEA60), (0x1A86, 0x7523), (0x1A86, 0x55D4), (0x303A, 0x1001)}
_ANSI = re.compile(r"\x1b\[[0-9;]*m")


class BoardError(RuntimeError):
    """The board answered `err ...`, or didn't answer."""


@dataclass(frozen=True)
class Frame:
    ts_us: int
    bus: int
    id: int
    data: bytes
    flag: str = "r"        # r = received, w = the rewritten copy the board sent

    @property
    def ext(self) -> bool:
        return self.id > 0x7FF


def parse_frame(line: str) -> Frame | None:
    p = line.split()
    if len(p) != 6 or p[0] != "f":
        return None
    try:
        return Frame(int(p[1]), int(p[2]), int(p[3], 16), bytes.fromhex(p[4]), p[5])
    except ValueError:
        return None


def serial_ports(infos=None) -> list[tuple[str, str]]:
    """(device, label) for every real USB serial port, likely logger boards first.

    Linux also lists the PC's 32 unused /dev/ttyS ports; they have no USB ID and are left out."""
    if infos is None:
        from serial.tools import list_ports
        infos = list_ports.comports()
    found = []
    for p in infos:
        if p.vid is None:
            continue
        likely = (p.vid, p.pid) in _ESP32_USB
        name = p.product or p.description or "USB serial"
        found.append((not likely, p.device, f"{p.device}: {name}" + (" (likely the logger)" if likely else "")))
    return [(dev, label) for _, dev, label in sorted(found)]


class _Tcp:
    def __init__(self, host: str, port: int, timeout: float):
        self.sock = socket.create_connection((host, port), timeout=timeout)
        self.sock.settimeout(None)
        self.rfile = self.sock.makefile("rb")

    def write(self, b: bytes):
        self.sock.sendall(b)

    def readline(self) -> bytes:
        return self.rfile.readline()

    def close(self):
        try:
            self.sock.shutdown(socket.SHUT_RDWR)
        except OSError:
            pass
        self.sock.close()


class _Serial:
    def __init__(self, port: str, baud: int):
        import serial  # pyserial; only needed for USB

        class Port(serial.Serial):
            # Linux raises both lines on open and pyserial then releases DTR first. RTS alone holds EN low, which
            # resets the board, so release RTS first.
            def _update_dtr_state(self):
                self._update_rts_state()
                super()._update_dtr_state()

        s = Port() if os.name == "posix" else serial.Serial()
        s.port, s.baudrate, s.timeout = port, baud, 0.5
        # The DevKitC wires DTR/RTS to EN/IO0: asserting them on open resets the ESP32, which in inline mode
        # would cut the IMA bus for a second. Open with both released.
        s.dtr = False
        s.rts = False
        s.open()
        self.s = s

    def write(self, b: bytes):
        self.s.write(b)

    def readline(self) -> bytes:
        while self.s.is_open:
            line = self.s.readline()
            if line:
                return line
        return b""

    def close(self):
        self.s.close()


class Link:
    """Thread-safe command channel plus a frame stream."""

    def __init__(self, transport, on_frame: Callable[[Frame], None] | None = None,
                 on_log: Callable[[str], None] | None = None):
        self._t = transport
        self._replies: queue.Queue[str] = queue.Queue()
        self._cmd_lock = threading.Lock()
        self._frame_cbs: list[Callable[[Frame], None]] = [on_frame] if on_frame else []
        self._on_log = on_log
        self._closed = False
        self._interest: dict[str, set[int]] = {}
        self.gap_ms = 100
        self._reader = threading.Thread(target=self._read, daemon=True, name="board-link")
        self._reader.start()

    @classmethod
    def tcp(cls, host: str = DEFAULT_HOST, port: int = CTRL_PORT, timeout: float = 3.0, **kw) -> "Link":
        return cls(_Tcp(host, port, timeout), **kw)

    @classmethod
    def serial(cls, port: str, baud: int = SERIAL_BAUD, **kw) -> "Link":
        return cls(_Serial(port, baud), **kw)

    def add_frame_listener(self, cb: Callable[[Frame], None]):
        self._frame_cbs.append(cb)

    def remove_frame_listener(self, cb: Callable[[Frame], None]):
        if cb in self._frame_cbs:
            self._frame_cbs.remove(cb)

    def _read(self):
        while not self._closed:
            try:
                raw = self._t.readline()
            except (OSError, ValueError, TypeError):   # TypeError: pyserial, when the port closes mid-read
                break
            if not raw:
                break
            line = _ANSI.sub("", raw.decode("ascii", "replace")).strip()
            if line.startswith("f "):
                f = parse_frame(line)
                if f:
                    for cb in list(self._frame_cbs):
                        cb(f)
            elif line.startswith(("ok", "err")):
                self._replies.put(line)
            elif line and self._on_log:
                self._on_log(line)
        self._closed = True
        self._replies.put("err link closed")

    @property
    def closed(self) -> bool:
        return self._closed

    def command(self, cmd: str, timeout: float = 2.0) -> str:
        """Send one command and return its `ok ...` reply; raise BoardError on `err` or silence."""
        with self._cmd_lock:
            while not self._replies.empty():
                self._replies.get_nowait()   # a reply that arrived after an earlier timeout
            if self._closed:
                raise BoardError("not connected")
            self._t.write((cmd + "\n").encode("ascii"))
            try:
                r = self._replies.get(timeout=timeout)
            except queue.Empty:
                raise BoardError(f"no reply to {cmd.split()[0]!r}") from None
        if r.startswith("err"):
            raise BoardError(r[4:] or r)
        return r

    def hello(self, tries: int = 4) -> str:
        """First command on a new connection. The board can miss the first bytes after its USB port has been idle,
        so ask again before giving up. Each try that gets no answer is harmless: hello changes nothing."""
        for left in range(tries, 0, -1):
            try:
                return self.command("hello", timeout=0.7)
            except BoardError as e:
                if left == 1 or self._closed:
                    raise
                if "no reply" not in str(e) and "unknown" not in str(e):
                    raise
        raise BoardError("no reply to 'hello'")

    def set_interest(self, owner: str, ids: set[int] | None):
        """Each feature (live view, diagnostics) names the IDs it needs; the board streams their union.
        Standard IDs below 0x700 are thinned to one frame per gap_ms per bus; diagnostic IDs never are."""
        if ids:
            self._interest[owner] = set(ids)
        else:
            self._interest.pop(owner, None)
        union = sorted(set().union(*self._interest.values())) if self._interest else []
        self.command(f"sub {self.gap_ms} " + " ".join(f"{i:X}" for i in union) if union else "sub")

    def close(self):
        self._closed = True
        self._t.close()
