"""One-click calibration presets for the editor, built from the open PCM's own version.

Each preset is one undo step on an editor.Session, so "Export patched RWD" (patch_rwd: exact stock match, balance
byte, re-decrypt check) and HondaReflashTool stay the only way anything reaches the car.

- Stage 1 EV budget: tools/pcm-flash/patches/motor-first-stage1.json, relocated from 3150 onto this version.
- Auto-stop off: both auto-stop SOC permit tables (189B8 enter, 189C4 stay) set above 100 %, so SOC can never
  reach them (analysis/crz-forum ZF1 thread; compare at 0x84B78 against SOC FFFF4646).
- Stock: every edit reverted.
"""
from __future__ import annotations

import json
from pathlib import Path

from . import calib, editor

PATCHES = editor.PCM_FLASH / "patches"
AUTOSTOP_OFF_PCT = 101.0
AUTOSTOP_TABLES = ("189B8", "189C4")


def _index(tag: str) -> int:
    for i, e in enumerate(calib.CATALOG):
        if tag in e.name:
            return i
    raise KeyError(tag)


def _as_one_step(s: editor.Session, n_before: int) -> None:
    """Merge the undo groups added since n_before into one, so Undo takes the whole preset back."""
    if len(s._undo) - n_before > 1:
        merged = [c for g in s._undo[n_before:] for c in g]
        del s._undo[n_before:]
        s._undo.append(merged)


def stage1_ev_budget(s: editor.Session) -> list[str]:
    spec = json.loads((PATCHES / "motor-first-stage1.json").read_text())
    return s.load_patch(spec)


def autostop_off(s: editor.Session) -> list[str]:
    n = len(s._undo)
    done = []
    for tag in AUTOSTOP_TABLES:
        i = _index(tag)
        if not s.available(i):
            raise ValueError(f"{calib.CATALOG[i].name}: {s.entries[i][1]}")
        t = s.table(i)
        for c in range(len(t.z[0])):
            s.set(i, "z", 0, c, AUTOSTOP_OFF_PCT)
        done.append(f"{calib.CATALOG[i].name}: all {len(t.z[0])} cells -> {AUTOSTOP_OFF_PCT:g} %")
    _as_one_step(s, n)
    return done


def stock(s: editor.Session) -> list[str]:
    s.revert_all()
    return ["every edit reverted to this file's stock values"]


PRESETS = {
    "Stage 1 EV budget": (stage1_ev_budget, "SOC-scaled EV power budget in both budget tables (the DMCM's ~10 kW "
                                            "still binds). From motor-first-stage1.json, relocated to this version."),
    "Auto-stop off": (autostop_off, "Auto-stop SOC permits 189B8/189C4 set to 101 %: the engine never auto-stops. "
                                    "Useful while the IMA restart path is untested."),
    "Stock": (stock, "Revert every edit in this session."),
}


def apply(s: editor.Session, name: str) -> list[str]:
    fn, _ = PRESETS[name]
    return fn(s)
