"""Read-only PCM diagnostics over the OBD port (F-CAN, 500 kbit/s, 29-bit ISO-TP).

Nothing here writes to the PCM. Commands:
    ident   read VIN (F190) and calibration ID (F181)
    seed    open the extended session and request a security seed (0x27 0x01);
            prints the seed only, sends no key
    volts   battery voltage from OBD-II PID 0x42 (control module voltage)
    backup  ident, then copy the stock RWD whose software matches the PCM's
            calibration ID into backups/ with a JSON record and SHA-256.
            That RWD rebuilds the whole reflashable area (0x8000 up); the
            bootloader below 0x8000 is never written by an RWD flash.

    python pcm_diag.py --interface slcan --channel /dev/ttyACM0 ident
    python pcm_diag.py --interface j2534 ident          # OpenPort 2.0 on Linux (canbus.py)
    python pcm_diag.py --interface socketcan --channel can0 backup --rwd-dir ~/rwd
"""
from __future__ import annotations

import argparse
import datetime as dt
import hashlib
import json
import shutil
import sys
from pathlib import Path

import can
import isotp

import canbus
import honda_rwd

TESTER = 0xF1


class Pcm:
    def __init__(self, bus: can.BusABC, addr: int = 0x11, timeout: float = 1.0):
        a = isotp.Address(isotp.AddressingMode.NormalFixed_29bits, source_address=TESTER, target_address=addr)
        self.stack = isotp.CanStack(bus, address=a, params={"tx_padding": 0x00, "blocking_send": True})
        self.timeout = timeout

    def __enter__(self):
        self.stack.start()
        return self

    def __exit__(self, *exc):
        self.stack.stop()

    def request(self, payload: bytes) -> bytes:
        self.stack.send(payload)
        while True:
            resp = self.stack.recv(block=True, timeout=self.timeout)
            if resp is None:
                raise TimeoutError(f"no reply to {payload.hex()}")
            if resp[:1] == b"\x7f" and resp[2:3] == b"\x78":      # response pending
                continue
            if resp[:1] == b"\x7f":
                raise RuntimeError(f"negative response {resp.hex()} to {payload.hex()}")
            if resp[0] != payload[0] + 0x40:
                raise RuntimeError(f"unexpected reply {resp.hex()}")
            return resp

    def did(self, ident: int) -> bytes:
        r = self.request(bytes([0x22, ident >> 8, ident & 0xFF]))
        return r[3:]


def obd_volts(bus: can.BusABC, timeout: float = 1.0) -> float:
    """Control module voltage (OBD-II mode 01 PID 0x42) from the PCM on 7E0/7E8. Read-only."""
    a = isotp.Address(isotp.AddressingMode.Normal_11bits, txid=0x7E0, rxid=0x7E8)
    st = isotp.CanStack(bus, address=a, params={"tx_padding": 0x00, "blocking_send": True})
    st.start()
    try:
        st.send(b"\x01\x42")
        r = st.recv(block=True, timeout=timeout)
    finally:
        st.stop()
    if not r or r[:2] != b"\x41\x42" or len(r) < 4:
        raise RuntimeError(f"no PID 0x42 reply ({r.hex() if r else 'timeout'})")
    return (r[2] << 8 | r[3]) / 1000


def text(b: bytes) -> str:
    return b.rstrip(b"\0 ").decode("ascii", "replace")


def installs(own: str, cal_id: str) -> bool:
    """True if an RWD whose own ID is `own` (e.g. 37805-RBJ-3150) is exactly what a PCM reporting cal_id runs."""
    return own in cal_id or cal_id.endswith(own[-4:]) and own[6:9] in cal_id


def find_rwd(cal_id: str, rwd_dir: Path) -> Path:
    """Return the RWD whose own image carries cal_id (the version it installs)."""
    for p in sorted(rwd_dir.glob("37805-*")):
        try:
            r = honda_rwd.load(p)
        except ValueError:
            continue
        own = r.accepted_ids[-1]                        # e.g. 37805-RBJ-3150
        if installs(own, cal_id):
            return p
    raise FileNotFoundError(f"no RWD in {rwd_dir} installs {cal_id}")


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--interface", default="socketcan", help="board, j2534, slcan, socketcan, gs_usb (see canbus.py)")
    ap.add_argument("--channel", help="port / interface / J2534 library path; default per interface")
    ap.add_argument("--bitrate", type=int, default=500_000)
    ap.add_argument("--addr", type=lambda s: int(s, 0), default=0x11, help="0x11 PCM, 0x1D CVT")
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("ident")
    sub.add_parser("volts")
    sub.add_parser("seed")
    b = sub.add_parser("backup")
    b.add_argument("--rwd-dir", type=Path, required=True)
    b.add_argument("--out", type=Path, default=Path("backups"))
    a = ap.parse_args(argv)

    with canbus.open_bus(f"{a.interface}:{a.channel or ''}", a.bitrate) as bus:
        if a.cmd == "volts":
            print(f"{obd_volts(bus):.2f} V")
            return 0
        with Pcm(bus, a.addr) as pcm:
            return run(pcm, a)


def run(pcm: Pcm, a) -> int:
    if a.cmd == "seed":
        pcm.request(b"\x10\x03")
        r = pcm.request(b"\x27\x01")
        print(f"seed {r[2:].hex()}  (no key sent)")
        return 0
    vin, cal = text(pcm.did(0xF190)), text(pcm.did(0xF181))
    print(f"VIN {vin}\nCAL {cal}")
    if a.cmd == "ident":
        return 0
    src = find_rwd(cal, a.rwd_dir)
    a.out.mkdir(parents=True, exist_ok=True)
    stem = f"{vin or 'novin'}_{cal}_{dt.date.today():%Y%m%d}"
    dst = a.out / f"{stem}{src.suffix}"
    shutil.copy2(src, dst)
    rec = {"vin": vin, "cal_id": cal, "rwd": src.name,
           "sha256": hashlib.sha256(dst.read_bytes()).hexdigest(),
           "image_sha256": hashlib.sha256(honda_rwd.load(dst).image).hexdigest()}
    (a.out / f"{stem}.json").write_text(json.dumps(rec, indent=1) + "\n")
    print(f"backup {dst}\n{json.dumps(rec, indent=1)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
