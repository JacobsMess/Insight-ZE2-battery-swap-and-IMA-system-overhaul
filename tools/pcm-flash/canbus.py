"""Open a CAN adapter on the OBD port (or a bench PCM's F-CAN) as a python-can bus, the same way on every tool.

    open_bus("j2534")                     Tactrix OpenPort 2.0 through a J2534 library (Linux: dschultzca/j2534)
    open_bus("j2534:/path/lib.so")        ... with an explicit library path (Windows: the Tactrix DLL)
    open_bus("slcan:/dev/ttyACM0")        CANable / any slcan adapter
    open_bus("socketcan:can0")            anything Linux exposes as a CAN network (CANable gs_usb, PEAK, ...)
    open_bus("board")                     the Insight logger board in diag mode, over its Wi-Fi (192.168.4.1)
    open_bus("board:/dev/ttyUSB0")        ... or its USB port; the board's own read-only guard still applies
    open_bus("virtual:test")              tests

Bit rate is 500 kbit/s (Honda F-CAN). Nothing here decides what may be sent; the callers only send reads.
"""
from __future__ import annotations

import ctypes
import ctypes.util
import os
import sys
import time
from pathlib import Path

import can

BITRATE = 500_000

# J2534-1 v04.04 constants
_CAN = 5
_CAN_29BIT_ID = 0x100
_CAN_ID_BOTH = 0x800
_PASS_FILTER = 1
_TX_MSG_TYPE = 0x01            # RxStatus: echo of our own transmission
_ERR_TIMEOUT, _ERR_BUFFER_EMPTY = 9, 16
_READ_VBATT = 3

LINUX_LIBS = ("/usr/local/lib/j2534.so", "/usr/local/lib/libj2534.so", "/usr/lib/j2534.so")
WINDOWS_DLLS = (r"C:\Program Files (x86)\OpenECU\OpenPort 2.0\drivers\openport 2.0\op20pt32.dll",
                r"C:\Windows\SysWOW64\op20pt32.dll", r"C:\Windows\System32\j2534.dll")


class _Msg(ctypes.Structure):
    _fields_ = [("ProtocolID", ctypes.c_ulong), ("RxStatus", ctypes.c_ulong), ("TxFlags", ctypes.c_ulong),
                ("Timestamp", ctypes.c_ulong), ("DataSize", ctypes.c_ulong), ("ExtraDataIndex", ctypes.c_ulong),
                ("Data", ctypes.c_ubyte * 4128)]


def find_j2534_library() -> str:
    env = os.environ.get("J2534_LIB")
    cands = [env] if env else []
    cands += list(WINDOWS_DLLS if sys.platform == "win32" else LINUX_LIBS)
    for c in cands:
        if c and os.path.exists(c):
            return c
    found = ctypes.util.find_library("j2534")
    if found:
        return found
    raise can.CanInitializationError(
        "no J2534 library found. Linux: build and `sudo make install` https://github.com/dschultzca/j2534 "
        "(OpenPort 2.0), or set J2534_LIB=/path/to/j2534.so")


def _load(path: str) -> ctypes.CDLL:
    lib = ctypes.CDLL(path)
    ul, p, msg_p = ctypes.c_ulong, ctypes.c_void_p, ctypes.POINTER(_Msg)
    sig = {"PassThruOpen": [p, ctypes.POINTER(ul)], "PassThruClose": [ul],
           "PassThruConnect": [ul, ul, ul, ul, ctypes.POINTER(ul)], "PassThruDisconnect": [ul],
           "PassThruReadMsgs": [ul, msg_p, ctypes.POINTER(ul), ul],
           "PassThruWriteMsgs": [ul, msg_p, ctypes.POINTER(ul), ul],
           "PassThruStartMsgFilter": [ul, ul, msg_p, msg_p, msg_p, ctypes.POINTER(ul)],
           "PassThruIoctl": [ul, ul, p, p], "PassThruGetLastError": [ctypes.c_char_p]}
    for name, args in sig.items():
        f = getattr(lib, name, None)
        if f is not None:
            f.argtypes, f.restype = args, ctypes.c_int32
    return lib


class J2534Bus(can.BusABC):
    """Raw CAN (protocol 5) on a J2534 pass-thru device, 11- and 29-bit IDs, all frames passed in."""

    def __init__(self, channel: str | None = None, bitrate: int = BITRATE, **kw):
        self.lib = _load(channel or find_j2534_library())
        self.dev, self.chan = ctypes.c_ulong(), ctypes.c_ulong()
        self._check(self.lib.PassThruOpen(None, ctypes.byref(self.dev)), "PassThruOpen (is the OpenPort plugged in?)")
        try:
            self._check(self.lib.PassThruConnect(self.dev, _CAN, _CAN_ID_BOTH, bitrate, ctypes.byref(self.chan)),
                        "PassThruConnect")
            for flags in (0, _CAN_29BIT_ID):                 # pass everything, both ID lengths
                mask, pattern, fid = _Msg(_CAN, 0, flags, 0, 4), _Msg(_CAN, 0, flags, 0, 4), ctypes.c_ulong()
                self._check(self.lib.PassThruStartMsgFilter(self.chan, _PASS_FILTER, ctypes.byref(mask),
                                                            ctypes.byref(pattern), None, ctypes.byref(fid)),
                            "PassThruStartMsgFilter")
        except can.CanError:
            self.lib.PassThruClose(self.dev)
            raise
        self.channel_info = f"J2534 {channel or 'default library'}"
        super().__init__(channel=channel, **kw)

    def _check(self, rc: int, what: str):
        if rc:
            buf = ctypes.create_string_buffer(256)
            try:
                self.lib.PassThruGetLastError(buf)
            except (AttributeError, ctypes.ArgumentError):
                pass
            raise can.CanOperationError(f"{what} failed ({rc}): {buf.value.decode(errors='replace')}")

    def send(self, msg: can.Message, timeout: float | None = None) -> None:
        m = _Msg(_CAN, 0, _CAN_29BIT_ID if msg.is_extended_id else 0, 0, 4 + len(msg.data))
        m.Data[0:4] = list(msg.arbitration_id.to_bytes(4, "big"))
        m.Data[4:4 + len(msg.data)] = list(msg.data)
        n = ctypes.c_ulong(1)
        self._check(self.lib.PassThruWriteMsgs(self.chan, ctypes.byref(m), ctypes.byref(n),
                                               int((timeout or 0.1) * 1000)), "PassThruWriteMsgs")

    def _recv_internal(self, timeout: float | None):
        deadline = None if timeout is None else time.monotonic() + timeout
        m, n = _Msg(), ctypes.c_ulong()
        while True:
            left = 100 if deadline is None else max(0, int((deadline - time.monotonic()) * 1000))
            n.value = 1
            rc = self.lib.PassThruReadMsgs(self.chan, ctypes.byref(m), ctypes.byref(n), left)
            if rc not in (0, _ERR_TIMEOUT, _ERR_BUFFER_EMPTY):
                self._check(rc, "PassThruReadMsgs")
            if n.value and m.DataSize >= 4 and not m.RxStatus & _TX_MSG_TYPE:
                d = bytes(m.Data[:m.DataSize])
                return can.Message(timestamp=time.time(), arbitration_id=int.from_bytes(d[:4], "big"),
                                   is_extended_id=bool(m.RxStatus & _CAN_29BIT_ID), data=d[4:],
                                   dlc=len(d) - 4), False
            if deadline is not None and time.monotonic() >= deadline:
                return None, False

    def battery_volts(self) -> float | None:
        """Voltage on the OBD port's pin 16, as the adapter measures it (READ_VBATT), or None."""
        mv = ctypes.c_uint32()
        if self.lib.PassThruIoctl(self.dev, _READ_VBATT, None, ctypes.byref(mv)):
            return None
        return mv.value / 1000

    def shutdown(self) -> None:
        super().shutdown()
        self.lib.PassThruDisconnect(self.chan)
        self.lib.PassThruClose(self.dev)


class BoardBus(can.BusABC):
    """The logger board as a python-can bus for the diagnostic IDs only (it must already be in diag mode).

    Frames go out with the board's `tx 0` command, which its firmware only accepts for read services, and the
    replies come back through a subscription to the diagnostic reply IDs.
    """

    RX_IDS = {0x7E8, 0x18DAF111, 0x18DAF110, 0x18DAF11D, 0x18DAF103, 0x18DAF104}   # PCM (OBD, 11, 10), CVT, IMA

    def __init__(self, channel: str | None = None, **kw):
        import queue
        live = Path(__file__).resolve().parents[1] / "insight-live"
        if str(live) not in sys.path:
            sys.path.insert(0, str(live))
        from insight_live.link import DEFAULT_HOST, BoardError, Link
        self._q: "queue.Queue" = queue.Queue()
        self._err = BoardError
        ch = channel or DEFAULT_HOST
        try:
            if ch.startswith(("/dev/", "COM")):
                self.link = Link.serial(ch, on_frame=self._frame)
            else:
                host, _, port = ch.partition(":")
                self.link = Link.tcp(host, int(port) if port else 2323, on_frame=self._frame)
            mode = self.link.command("mode").split("=")[-1]
        except (OSError, BoardError) as e:
            raise can.CanInitializationError(f"logger board at {ch}: {e}") from e
        if mode != "diag":
            self.link.close()
            raise can.CanInitializationError(f"the logger board is in {mode} mode; switch it to diag mode first "
                                             "(Insight Live, Mode and overrides tab)")
        self.link.set_interest("pcm-tools", self.RX_IDS)
        self.channel_info = f"logger board {ch}"
        super().__init__(channel=ch, **kw)

    def _frame(self, f):
        if f.flag == "r" and f.bus == 0:
            self._q.put(can.Message(timestamp=time.time(), arbitration_id=f.id, is_extended_id=f.ext,
                                    data=f.data, dlc=len(f.data)))

    def send(self, msg: can.Message, timeout: float | None = None) -> None:
        try:
            self.link.command(f"tx 0 {msg.arbitration_id:X} {bytes(msg.data).hex().upper()}")
        except self._err as e:
            raise can.CanOperationError(f"board refused or didn't answer: {e}") from e

    def _recv_internal(self, timeout: float | None):
        import queue
        try:
            return self._q.get(timeout=timeout), False
        except queue.Empty:
            return None, False

    def shutdown(self) -> None:
        super().shutdown()
        self.link.close()


def open_bus(spec: str, bitrate: int = BITRATE) -> can.BusABC:
    """`kind[:channel]` -> python-can bus. kind is board, j2534, slcan, socketcan, gs_usb, virtual or any python-can
    name."""
    kind, _, channel = spec.partition(":")
    if kind == "j2534":
        return J2534Bus(channel or None, bitrate)
    if kind == "board":
        return BoardBus(channel or None)
    if kind == "slcan":
        return can.Bus(interface="slcan", channel=channel or "/dev/ttyACM0", bitrate=bitrate)
    if kind == "socketcan":
        return can.Bus(interface="socketcan", channel=channel or "can0")   # bit rate is set with `ip link`
    if kind == "gs_usb":
        return can.Bus(interface="gs_usb", channel=channel or "0", index=int(channel or 0), bitrate=bitrate)
    return can.Bus(interface=kind, channel=channel or kind, bitrate=bitrate)
