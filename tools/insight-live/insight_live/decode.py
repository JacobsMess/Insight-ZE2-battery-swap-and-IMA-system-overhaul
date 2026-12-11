"""Live decode of the streamed frames with the repository's DBCs (analysis/drive-logs-2026-12-01)."""
from __future__ import annotations

import time
from dataclasses import dataclass, field
from pathlib import Path

import cantools

from .link import Frame

REPO = Path(__file__).resolve().parents[3]
DBC_DIR = REPO / "analysis" / "drive-logs-2026-12-01"

# What each bus carries in each board mode. Inline: the IMA bus is cut at the MCM, bus 0 = PCM side.
BUS_ROLE = {
    "tap": {0: "F-CAN", 1: "IMA-CAN"},
    "diag": {0: "F-CAN", 1: "IMA-CAN"},
    "inline": {0: "IMA-CAN, PCM side", 1: "IMA-CAN, MCM side"},
}
# IDs an override can change (MCM -> PCM, except 0x115 PCM -> MCM).
OVERRIDDEN = {0x231, 0x307, 0x141, 0x115}
SKIP = ("Counter", "Checksum")


@dataclass
class Value:
    bus: int
    msg: str
    can_id: int
    signal: str
    value: float | str
    unit: str
    t: float
    sent: float | str | None = None      # inline: the value the board put on the other side, if it changed
    sent_t: float = 0.0

    def sent_now(self, now: float) -> float | str | None:
        """The rewritten value, while the board is still rewriting it."""
        return self.sent if now - self.sent_t < 0.5 else None


@dataclass
class Decoder:
    dbc_dir: Path = DBC_DIR
    mode: str = "tap"
    values: dict[tuple[int, int, str], Value] = field(default_factory=dict)

    def __post_init__(self):
        self.ima = cantools.database.load_file(self.dbc_dir / "ima_can.dbc")
        self.fcan = cantools.database.load_file(self.dbc_dir / "fcan.dbc")

    def db_for(self, bus: int):
        return self.ima if self.mode == "inline" or bus == 1 else self.fcan

    def ids(self) -> set[int]:
        """Every ID the live view decodes in the current mode."""
        out = {m.frame_id for m in self.ima.messages}
        if self.mode != "inline":
            out |= {m.frame_id for m in self.fcan.messages}
        return out

    def feed(self, f: Frame):
        if f.ext:
            return
        try:
            msg = self.db_for(f.bus).get_message_by_frame_id(f.id)
        except KeyError:
            return
        try:
            sig = msg.decode(f.data, decode_choices=False, allow_truncated=True, allow_excess=True)
        except Exception:   # malformed frame: skip rather than stop the view
            return
        now = time.monotonic()
        if f.flag == "w":
            src_bus = 1 - f.bus   # the copy went out on the other bus; file it with the frame it came from
            for name, v in sig.items():
                key = (src_bus, f.id, name)
                if key in self.values and not name.startswith(SKIP):
                    self.values[key].sent, self.values[key].sent_t = v, now
            return
        for s in msg.signals:
            if s.name.startswith(SKIP) or s.name not in sig:
                continue
            key = (f.bus, f.id, s.name)
            old = self.values.get(key)
            self.values[key] = Value(f.bus, msg.name, f.id, s.name, sig[s.name], s.unit or "", now,
                                     old.sent if old else None, old.sent_t if old else 0.0)
