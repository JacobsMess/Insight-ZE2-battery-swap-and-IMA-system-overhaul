"""Test checklists: the bench flash order B1-B4 and the coast / EV cruise log runs, each with the logging it needs.

Sources: docs/pcm-flash-guide.md §4 (bench order), analysis/firmware-j-series/ev-cruise-slider.md §6 (tests),
docs/open-sight-integration.md (SOC MITM test first). Ticks are saved next to the log so a run can be reviewed.
"""
from __future__ import annotations

import json
import time
from dataclasses import dataclass, field
from pathlib import Path


@dataclass(frozen=True)
class LogSetup:
    mode: str                       # board mode the run needs: tap, diag or inline
    filter: str                     # Live data filter (signals logged); "" = all
    rate_hz: int
    pids: bool = False              # also poll engine PIDs (diag mode only)


@dataclass(frozen=True)
class Checklist:
    key: str
    title: str
    why: str
    steps: tuple[str, ...]
    log: LogSetup | None = None


# Signals for coast / EV runs: cut flags, cylinder idle, torque request and actual, SOC, limits, speed proxies
COAST = "FuelCut|AllCylinderIdle|Flags_D1|TorqueRequest|TorqueActual|TorqueMax|SOC|DischargeLimit|ChargeLimit|" \
        "BatteryPower|EngineSpeed|MotorSpeed|GearPosition|Load_D7|Mode"

LISTS = [
    Checklist("B1", "Bench B1: flash the stock RWD", "Harness, OpenPort and HondaReflashTool work",
              ("Bench PCM only (eBay 37820-RBJ-E76), never the car",
               "Bench supply set to 13.5 V, 10 A capable; meter on the PCM supply",
               "pcm_diag.py backup done; backup SHA-256 recorded",
               "Flash and recover tab: Read from PCM shows the expected F181 and 12.5-14.8 V",
               "Flash... with the stock RWD from the backup: preflight GO",
               "HRT: Scan, Select Adapter, Connect ECU, Flash Firmware; logger board unplugged from the DLC",
               "Write completes; PCM answers F181 again with the same ID")),
    Checklist("B2", "Bench B2: flash the canary", "The PCM accepts a rebuilt file (header-1 question)",
              ("B1 passed",
               "Export canary (1 cell 8000 -> 8001 W) or use canary-<ver>.RWD from pcm-flash/",
               "Flash... preflight GO (cal-area-only diff, balance byte)",
               "Write completes; F181 reads back",
               "If HRT refuses the file: stop, note the exact message, flash stock (B4)")),
    Checklist("B3", "Bench B3: flash your edited file", "Your calibration flashes",
              ("B2 passed",
               "Calibration editor: preset or edits applied, Changes from stock reviewed",
               "Export patched RWD; keep the .json patch set beside it",
               "Flash... preflight GO; write completes; F181 reads back")),
    Checklist("B4", "Bench B4: recover to stock", "The recovery path works; do this before ever flashing the car",
              ("B3 done",
               "Flash and recover tab: Recover (re-flash stock backup)... preflight GO",
               "Write completes; F181 = the stock ID again",
               "Only now: car flash, charger on, its own PCM")),
    Checklist("SOC", "SOC MITM drive", "Does the bottom-only SOC remap widen EV availability? (first car test)",
              ("IMA-CAN cut at the MCM, bypass plug in the glovebox",
               "Board in inline mode, overrides off: drive 5 min, no DTCs, live data normal",
               "Mode and overrides: SOC remap on with the defaults (30 % -> 52 %, knee 72 %, 0.5 %/s)",
               "Write to board; watch 'SOC the PCM sees' on the Battery tab climb slowly",
               "Same route as the baseline log; note EV episodes and how they end",
               "F12 at the end; confirm the overrides read off",
               "DTC read on PCM 11 and IMA 03/04 after the drive"),
              LogSetup("inline", COAST, 10)),
    Checklist("CAP", "Coast time-cap run", "Measure the cylinder-idle time cap (480 ticks) for free",
              ("Board in tap mode, backprobe wiring (no cut needed)",
               "Long gentle downhill, steady > 30 km/h, pedal fully off, no brake",
               "Start the log before the top; mark the start time",
               "Hold the coast 60 s or until cylinder idle (AllCylinderIdle) drops on its own",
               "Note the time it dropped and whether anything else changed",
               "Repeat once; if it never drops in 60 s the cap doesn't matter"),
              LogSetup("tap", COAST, 20)),
    Checklist("RATIO", "Highway coast ratio run", "CVT ratio in coast at 60/80/100 km/h (unmeasured above 40)",
              ("Board in tap mode, F-CAN and IMA-CAN backprobed",
               "On a quiet dual carriageway: coast 5 s each at 60, 80 and 100 km/h",
               "Log speed (0x158), engine rpm and the cut flags"),
              LogSetup("tap", COAST + "|VehicleSpeed", 20)),
    Checklist("EVC", "EV cruise slider: bench then road", "Stage 1 slider on the stock MCM",
              ("Brake opto wired to GPIO33 from the brake switch's normally-closed contact",
               "Bench/parked: EV cruise tab shows brake=released with the pedal up, braking with it pressed",
               "Board in inline mode; arm with the slider at 0: status 'slider at zero'",
               "Parked: raise the slider: it must refuse (not in coast)",
               "Road, 40+ km/h, foot off: status shows 'driving' only in all-cylinder idle",
               "Cap 10 Nm first run, then 20, then 40; watch 0x141 actual follows",
               "Touch the brake: torque drops at once, needs slider to zero to re-arm",
               "Touch the accelerator: same",
               "Close the laptop lid / drop Wi-Fi: slider ramps out within 0.8 s",
               "DTC read on PCM 11 and IMA 03/04 after the drive"),
              LogSetup("inline", COAST, 20)),
]
BY_KEY = {c.key: c for c in LISTS}


@dataclass
class Run:
    key: str
    ticks: list[bool] = field(default_factory=list)
    notes: str = ""
    started: str = field(default_factory=lambda: time.strftime("%Y-%m-%d %H:%M:%S"))

    def __post_init__(self):
        n = len(BY_KEY[self.key].steps)
        self.ticks = (self.ticks + [False] * n)[:n]

    @property
    def done(self) -> bool:
        return all(self.ticks)

    def save(self, path: str | Path) -> Path:
        c = BY_KEY[self.key]
        p = Path(path)
        p.write_text(json.dumps({"checklist": c.title, "started": self.started, "saved": time.strftime(
            "%Y-%m-%d %H:%M:%S"), "steps": [{"step": s, "done": t} for s, t in zip(c.steps, self.ticks)],
            "notes": self.notes}, indent=1))
        return p

    @classmethod
    def load(cls, path: str | Path) -> "Run":
        d = json.loads(Path(path).read_text())
        c = next(c for c in LISTS if c.title == d["checklist"])
        return cls(c.key, [s["done"] for s in d["steps"]], d.get("notes", ""), d.get("started", ""))
