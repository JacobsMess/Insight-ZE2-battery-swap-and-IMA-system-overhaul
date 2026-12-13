"""Datalogging: wide CSV of the decoded bus signals at a fixed rate, plus optional OBD-II PID polling of the PCM.

Columns are fixed when a log starts (every DBC signal for the current board mode that matches the filter), so a
file always has the same header for the whole drive. A cell is empty when the signal hasn't been seen for over a
second. PID polling needs the board in diag mode and only sends OBD mode 01 reads.
"""
from __future__ import annotations

import csv
import threading
import time
from dataclasses import dataclass
from pathlib import Path

from . import diag
from .decode import BUS_ROLE, SKIP, Decoder
from .link import BoardError

STALE_S = 1.0
# Engine/IMA PIDs worth logging next to the bus data (the set HTS-style engine logging covers that the bus doesn't)
LOG_PIDS = [0x0C, 0x0D, 0x04, 0x0B, 0x0E, 0x06, 0x07, 0x05, 0x0F, 0x11, 0x49, 0x42, 0x5B]
PCM_OBD = diag.ECUS[0]


@dataclass(frozen=True)
class Column:
    bus: int
    can_id: int
    msg: str
    signal: str
    unit: str

    @property
    def label(self) -> str:
        u = f" [{self.unit}]" if self.unit else ""
        return f"b{self.bus} {self.msg}.{self.signal}{u}"


def columns(dec: Decoder, text_filter: str = "") -> list[Column]:
    """Every decodable signal on both buses in the decoder's mode, optionally filtered like the live view."""
    f = text_filter.strip().lower()
    out = []
    for bus in sorted(BUS_ROLE[dec.mode]):
        db = dec.db_for(bus)
        for m in sorted(db.messages, key=lambda m: m.frame_id):
            for s in m.signals:
                if s.name.startswith(SKIP):
                    continue
                if f and f not in m.name.lower() and f not in s.name.lower() and f not in f"{m.frame_id:x}":
                    continue
                out.append(Column(bus, m.frame_id, m.name, s.name, s.unit or ""))
    return out


def pid_label(pid: int) -> str:
    name, unit, _, _ = diag.PIDS[pid]
    return f"PID {pid:02X} {name} [{unit}]"


class CsvLog:
    def __init__(self, path: str | Path, cols: list[Column], pids: list[int] | None = None):
        self.path = Path(path)
        self.cols, self.pids = cols, pids or []
        self._fh = self.path.open("w", newline="")
        self._w = csv.writer(self._fh)
        self._w.writerow(["time_s", "wall_clock"] + [c.label for c in cols] + [pid_label(p) for p in self.pids])
        self.t0 = time.monotonic()
        self.rows = 0

    def sample(self, dec: Decoder, pid_values: dict[int, float] | None = None, now: float | None = None):
        now = time.monotonic() if now is None else now
        row = [f"{now - self.t0:.3f}", time.strftime("%H:%M:%S")]
        for c in self.cols:
            v = dec.values.get((c.bus, c.can_id, c.signal))
            row.append("" if v is None or now - v.t > STALE_S else v.value)
        pv = pid_values or {}
        row += [pv.get(p, "") for p in self.pids]
        self._w.writerow(row)
        self.rows += 1

    def close(self):
        self._fh.close()


class PidPoller:
    """Background loop reading LOG_PIDS from the PCM over the board (diag mode). Latest values in .values."""

    def __init__(self, link, pids: list[int] | None = None, period_s: float = 0.0):
        self.link, self.pids, self.period = link, list(LOG_PIDS if pids is None else pids), period_s
        self.values: dict[int, float] = {}
        self.error = ""
        self._stop = threading.Event()
        self._t = threading.Thread(target=self._run, daemon=True)

    def start(self):
        self._t.start()
        return self

    def stop(self):
        self._stop.set()

    @property
    def running(self) -> bool:
        return self._t.is_alive()

    def _run(self):
        self.link.set_interest("diag", diag.DIAG_RX_IDS)
        tp = diag.IsoTp(self.link, timeout=0.3)
        try:
            supported = diag.supported_pids(tp, PCM_OBD)
        except (diag.DiagError, BoardError):
            supported = []
        if supported:
            self.pids = [p for p in self.pids if p in supported]
        while not self._stop.is_set():
            for pid in list(self.pids):
                if self._stop.is_set():
                    return
                try:
                    r = tp.request(PCM_OBD, bytes([0x01, pid]))[2:]
                    _, _, n, fn = diag.PIDS[pid]
                    self.values[pid] = round(fn(r[:n]), 3)
                    self.error = ""
                except (diag.DiagError, BoardError, IndexError) as e:
                    self.values.pop(pid, None)
                    self.error = f"PID {pid:02X}: {e}"
                    if "negative reply" in str(e):      # not supported by this PCM: stop asking
                        self.pids.remove(pid)
            self._stop.wait(self.period)
