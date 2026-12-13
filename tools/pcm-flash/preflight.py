"""Pre-flash safeguards: run immediately before every flash. Exit 0 only when everything passes.

    python preflight.py edited.RWD --backups backups --interface slcan --channel /dev/ttyACM0
    python preflight.py edited.RWD --backups backups --cal-id 37805-RBJ-3150 --volts 13.6   # no CAN adapter

Checks (all read-only; nothing here writes to the PCM):
  file      the RWD to flash parses, its file sum and image byte sum are valid, and it re-builds byte-for-byte
  backup    a backup made by `pcm_diag.py backup` exists for this exact version, its SHA-256 still matches,
            and it is the same version with the same headers as the file to flash (so it can recover the PCM)
  diff      every byte that differs from that stock backup is inside the calibration area or the balance byte
  pcm       the connected PCM's calibration ID (F181) is exactly the version both files are for
  battery   12.5 to 14.8 V (charger on): read from OBD PID 0x42, or measured with a meter and passed as --volts
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sys
from dataclasses import dataclass
from pathlib import Path

import honda_rwd
import patch_rwd
from pcm_diag import installs

V_MIN, V_MAX = 12.5, 14.8


@dataclass
class Check:
    name: str
    ok: bool
    detail: str


def check_file(path: Path) -> tuple[Check, honda_rwd.Rwd | None]:
    try:
        r = honda_rwd.load(path)
    except (OSError, ValueError) as e:
        return Check("file", False, f"{path.name}: {e}"), None
    if sum(r.image) & 0xFF:
        return Check("file", False, "image byte sum is not 0 mod 256: the PCM would reject or brick on it"), None
    if honda_rwd.build(r, r.image) != r.raw:
        return Check("file", False, "does not rebuild byte-for-byte; don't flash it"), None
    return Check("file", True, f"{path.name} installs {r.accepted_ids[-1]}, sums valid"), r


def find_backup(backups: Path, version: str) -> tuple[Check, honda_rwd.Rwd | None, str]:
    """The newest backup record for `version` whose file still hashes to what was recorded."""
    tried = []
    for rec_path in sorted(backups.glob("*.json"), key=lambda p: p.stat().st_mtime, reverse=True):
        try:
            rec = json.loads(rec_path.read_text())
        except (OSError, ValueError):
            continue
        if not installs(version, rec.get("cal_id", "")):
            continue
        f = next((p for p in backups.glob(rec_path.stem + ".*") if p.suffix != ".json"), None)
        if f is None:
            tried.append(f"{rec_path.name}: backup file missing")
            continue
        if hashlib.sha256(f.read_bytes()).hexdigest() != rec.get("sha256"):
            tried.append(f"{f.name}: SHA-256 doesn't match its record")
            continue
        try:
            b = honda_rwd.load(f)
        except ValueError as e:
            tried.append(f"{f.name}: {e}")
            continue
        return Check("backup", True, f"{f.name} (VIN {rec.get('vin') or '?'}, cal {rec['cal_id']}), "
                                     f"SHA-256 verified"), b, rec["cal_id"]
    why = "; ".join(tried) or f"no record for {version} in {backups}"
    return Check("backup", False, f"{why}. Run `pcm_diag.py backup` on this PCM first"), None, ""


def check_diff(stock: honda_rwd.Rwd, new: honda_rwd.Rwd) -> Check:
    if stock.headers != new.headers or stock.start != new.start or len(stock.image) != len(new.image):
        return Check("diff", False, "headers or layout differ from the stock backup: not the same version")
    bal = honda_rwd.BALANCE_ADDR - stock.start
    lo, hi = patch_rwd.CAL_START - stock.start, patch_rwd.CAL_END - stock.start
    diffs = [o for o, (a, b) in enumerate(zip(stock.image, new.image)) if a != b]
    stray = [o for o in diffs if o != bal and not lo <= o < hi]
    if stray:
        return Check("diff", False, f"{len(stray)} changed bytes outside the calibration area "
                                    f"(first at 0x{stray[0] + stock.start:X})")
    if not diffs:
        return Check("diff", True, "identical to stock (a stock re-flash)")
    return Check("diff", True, f"{len(diffs)} bytes differ from stock, all in calibration area/balance byte")


def check_pcm(cal_id: str, version: str) -> Check:
    if not cal_id:
        return Check("pcm", False, "PCM not checked: connect a CAN adapter or pass --cal-id from `pcm_diag.py ident`")
    if not installs(version, cal_id):
        return Check("pcm", False, f"PCM reports {cal_id}, file is for {version}. Refused: flash only the exact "
                                   f"version the PCM runs")
    return Check("pcm", True, f"PCM reports {cal_id}")


def check_volts(v: float | None) -> Check:
    if v is None:
        return Check("battery", False, "voltage not checked: connect a CAN adapter or measure and pass --volts")
    if not V_MIN <= v <= V_MAX:
        return Check("battery", False, f"{v:.2f} V outside {V_MIN}-{V_MAX} V: fit a charger/bench PSU (13-14 V)")
    return Check("battery", True, f"{v:.2f} V")


def run(rwd: Path, backups: Path, cal_id: str = "", volts: float | None = None) -> list[Check]:
    c, new = check_file(rwd)
    out = [c]
    if new is None:
        return out
    version = new.accepted_ids[-1]
    c, stock, _ = find_backup(backups, version)
    out.append(c)
    if stock is not None:
        out.append(check_diff(stock, new))
    out.append(check_pcm(cal_id, version))
    out.append(check_volts(volts))
    return out


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("rwd", type=Path, help="the RWD you are about to flash")
    ap.add_argument("--backups", type=Path, default=Path("backups"))
    ap.add_argument("--interface", help="board, j2534, slcan, socketcan, gs_usb (canbus.py) for the live checks")
    ap.add_argument("--channel", help="port / interface / J2534 library path; default per interface")
    ap.add_argument("--bitrate", type=int, default=500_000)
    ap.add_argument("--addr", type=lambda s: int(s, 0), default=0x11)
    ap.add_argument("--cal-id", default="", help="F181 from `pcm_diag.py ident`, if no adapter is connected")
    ap.add_argument("--volts", type=float, help="battery voltage measured at the PCM/bench supply")
    a = ap.parse_args(argv)
    cal_id, volts = a.cal_id, a.volts
    if a.interface:
        import canbus
        import pcm_diag
        with canbus.open_bus(f"{a.interface}:{a.channel or ''}", a.bitrate) as bus:
            with pcm_diag.Pcm(bus, a.addr) as pcm:
                cal_id = pcm_diag.text(pcm.did(0xF181))
            if volts is None:
                try:
                    volts = pcm_diag.obd_volts(bus)
                except RuntimeError as e:
                    volts = bus.battery_volts() if hasattr(bus, "battery_volts") else None
                    print(f"PID 0x42: {e}; " + (f"using the adapter's OBD pin 16 reading" if volts else
                                                  "measure with a meter and pass --volts"))
    checks = run(a.rwd, a.backups, cal_id, volts)
    for c in checks:
        print(f"{'PASS' if c.ok else 'FAIL'}  {c.name:8} {c.detail}")
    ok = all(c.ok for c in checks) and len(checks) == 5
    print("\nGO: flash with HondaReflashTool (docs/pcm-flash-guide.md)." if ok else
          "\nNO-GO: fix the FAIL lines before flashing.")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
