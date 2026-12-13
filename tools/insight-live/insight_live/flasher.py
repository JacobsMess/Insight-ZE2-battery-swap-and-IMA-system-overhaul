"""Flash and Recover: our preflight checks, then a hand-off to HondaReflashTool (HRT), PCM only.

We never write to the PCM ourselves: no security access (seed/key), no bootloader protocol, no transfer code.
HRT does the write over the OBD port's CAN pins (ISO-TP, 29-bit, 500 kbit/s) with a J2534 adapter (OpenPort 2.0).
HRT's Main() takes no command-line arguments, so the hand-off is: run every preflight check, start HRT, put the
file's full path on the clipboard, and show the person which HRT buttons to press.

HRT only addresses the engine ECU (0x10/0x11/0x0E), so this covers the PCM. The CVT (0x1D) and MCM (0x03/0x04)
are out of reach of HRT and of our patch tooling.

    Flash   = an edited (or stock) RWD for the version the PCM runs, after all five preflight checks pass
    Recover = the stock backup made by `pcm_diag.py backup` for that version, through the same checks
"""
from __future__ import annotations

import json
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

from . import diag
from .editor import PCM_FLASH  # noqa: F401  (puts tools/pcm-flash on sys.path)

import preflight  # noqa: E402

HRT_EXE = "FlashToolTest.exe"   # HRT's assembly name (FlashToolTest.csproj), in bin/Debug or a release zip
PCM_UDS = diag.Ecu("PCM, Honda 29-bit (11)", 0x18DA11F1, 0x18DAF111)
PCM_OBD = diag.Ecu("PCM, OBD-II (7E0)", 0x7E0, 0x7E8)

FLASH_STEPS = [
    "Disconnect anything else from the OBD port (logger board, CANable). Plug in the OpenPort 2.0.",
    "Charger / bench supply on, ignition ON, engine OFF, lights, fan and radio off.",
    "HRT: \"Scan for J2534 Devices\", then \"Select Adapter\" (OpenPort 2.0).",
    "HRT: \"Connect ECU\". It must show the VIN and calibration ID.",
    "HRT: \"Flash Firmware (.bin|.rwd|.gz)\". In the Open box, paste the path (Ctrl+V) and press Enter.",
    "Don't touch anything until HRT says it's done. Then ignition OFF 30 s, ON, and check the ID and DTCs "
    "(docs/pcm-flash-guide.md steps 8-9).",
]
RECOVER_STEPS = [
    "Leave the PCM powered. Don't turn the ignition off or pull the supply.",
    "Close and restart HRT if it is still open; re-plug the OpenPort USB if Windows lost it.",
] + FLASH_STEPS[2:4] + [
    "HRT: \"Flash Firmware (.bin|.rwd|.gz)\". Paste the path of the STOCK backup (Ctrl+V) and press Enter.",
    "If HRT can't see the PCM: power-cycle once and retry, then follow docs/pcm-flash-guide.md section 5 "
    "(HDS J2534 Rewrite, another adapter, HTS).",
]


@dataclass
class Plan:
    action: str                    # "flash" or "recover"
    rwd: Path | None               # the file HRT is given
    checks: list[preflight.Check]

    @property
    def go(self) -> bool:
        return self.rwd is not None and len(self.checks) == 5 and all(c.ok for c in self.checks)

    @property
    def steps(self) -> list[str]:
        return RECOVER_STEPS if self.action == "recover" else FLASH_STEPS


def plan_flash(rwd: Path, backups: Path, cal_id: str, volts: float | None) -> Plan:
    return Plan("flash", Path(rwd), preflight.run(Path(rwd), Path(backups), cal_id, volts))


def stock_backup(backups: Path, cal_id: str) -> Path | None:
    """Newest backup file recorded for exactly this calibration ID (preflight then re-verifies its SHA-256)."""
    recs = sorted(Path(backups).glob("*.json"), key=lambda p: p.stat().st_mtime, reverse=True)
    for rec_path in recs:
        try:
            rec = json.loads(rec_path.read_text())
        except (OSError, ValueError):
            continue
        if rec.get("cal_id") != cal_id:
            continue
        f = next((p for p in rec_path.parent.glob(rec_path.stem + ".*") if p.suffix != ".json"), None)
        if f is not None:
            return f
    return None


def plan_recover(backups: Path, cal_id: str, volts: float | None) -> Plan:
    """Re-flash the stock backup. cal_id is what the PCM reported (or reported before the failed write)."""
    if not cal_id:
        return Plan("recover", None, [preflight.Check(
            "backup", False, "no calibration ID: read it from the PCM, or enter the one from your backup's name")])
    f = stock_backup(backups, cal_id)
    if f is None:
        return Plan("recover", None, [preflight.Check(
            "backup", False, f"no backup for {cal_id} in {backups}. Get Honda's stock RWD for that exact "
                             f"version from the RWD library (docs/pcm-flash-guide.md section 2)")])
    return Plan("recover", f, preflight.run(f, Path(backups), cal_id, volts))


def read_pcm(tp: diag.IsoTp) -> tuple[str, float | None]:
    """Calibration ID (UDS 22 F181) and supply voltage (OBD PID 0x42). Read-only services."""
    r = tp.request(PCM_UDS, bytes([0x22, 0xF1, 0x81]))
    cal_id = r[3:].rstrip(b"\0 ").decode("ascii", "replace")
    try:
        v = tp.request(PCM_OBD, bytes([0x01, 0x42]))
        volts = (v[2] << 8 | v[3]) / 1000 if v[:2] == b"\x41\x42" and len(v) >= 4 else None
    except diag.DiagError:
        volts = None
    return cal_id, volts


def hrt_ok(exe: str | Path | None) -> bool:
    return bool(exe) and Path(exe).is_file() and Path(exe).name.lower().endswith(".exe")


def launch_hrt(exe: str | Path) -> subprocess.Popen:
    """Start HRT from its own folder (it loads its definitions and key lists relative to it)."""
    exe = Path(exe)
    if not hrt_ok(exe):
        raise FileNotFoundError(f"HondaReflashTool not found at {exe} (looking for {HRT_EXE})")
    if sys.platform != "win32":
        raise OSError("HondaReflashTool and the OpenPort J2534 driver run on Windows only")
    return subprocess.Popen([str(exe)], cwd=str(exe.parent))

