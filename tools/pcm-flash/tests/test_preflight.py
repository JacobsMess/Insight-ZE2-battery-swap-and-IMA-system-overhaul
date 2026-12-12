"""preflight.py: every safeguard passes on a good setup and each one fails on its own fault."""
import hashlib
import json
import struct
import threading

import pytest

import honda_rwd
import patch_rwd
import preflight
from test_pcm_flash import make_rwd, spec


def backup(tmp, src, cal="37805-RBJ-3150"):
    bk = tmp / "bk"
    bk.mkdir(exist_ok=True)
    f = bk / f"VIN_{cal}_20261212.RWD"
    f.write_bytes(src.read_bytes())
    (bk / f"VIN_{cal}_20261212.json").write_text(json.dumps(
        {"vin": "VIN", "cal_id": cal, "rwd": src.name, "sha256": hashlib.sha256(f.read_bytes()).hexdigest()}))
    return bk


@pytest.fixture
def setup(tmp_path):
    src = make_rwd(tmp_path)
    out = tmp_path / "edited.RWD"
    patch_rwd.write(honda_rwd.load(src), spec(), out)
    return tmp_path, src, out, backup(tmp_path, src)


def by_name(checks):
    return {c.name: c for c in checks}


def test_all_pass(setup):
    _, _, out, bk = setup
    checks = preflight.run(out, bk, "37805-RBJ-3150", 13.6)
    assert all(c.ok for c in checks) and len(checks) == 5
    assert preflight.main([str(out), "--backups", str(bk), "--cal-id", "37805-RBJ-3150", "--volts", "13.6"]) == 0


def test_stock_reflash_passes(setup):
    _, src, _, bk = setup
    assert by_name(preflight.run(src, bk, "37805-RBJ-3150", 13.0))["diff"].detail.startswith("identical")


@pytest.mark.parametrize("cal,volts,fails", [
    ("37805-RBJ-3160", 13.6, "pcm"),        # PCM runs another version: exact-match refusal
    ("", 13.6, "pcm"),                      # PCM not checked at all
    ("37805-RBJ-3150", 12.1, "battery"),
    ("37805-RBJ-3150", 15.2, "battery"),
    ("37805-RBJ-3150", None, "battery"),
])
def test_live_checks_refuse(setup, cal, volts, fails):
    _, _, out, bk = setup
    c = by_name(preflight.run(out, bk, cal, volts))
    assert not c[fails].ok and all(v.ok for k, v in c.items() if k != fails)
    assert preflight.main([str(out), "--backups", str(bk), "--cal-id", cal] +
                          (["--volts", str(volts)] if volts else [])) == 1


def test_backup_missing_or_tampered(setup):
    tmp, _, out, bk = setup
    assert not by_name(preflight.run(out, tmp / "none", "37805-RBJ-3150", 13.6))["backup"].ok
    f = next(bk.glob("*.RWD"))
    d = bytearray(f.read_bytes()); d[-1] ^= 1
    f.write_bytes(d)
    c = by_name(preflight.run(out, bk, "37805-RBJ-3150", 13.6))["backup"]
    assert not c.ok and "SHA-256" in c.detail


def test_backup_for_other_version_is_not_used(tmp_path):
    src = make_rwd(tmp_path)
    bk = backup(tmp_path, src, cal="37805-RBJ-3160")
    assert not by_name(preflight.run(src, bk, "37805-RBJ-3150", 13.6))["backup"].ok


def test_changes_outside_calibration_refused(setup):
    tmp, src, _, bk = setup
    r = honda_rwd.load(src)
    img = bytearray(r.image)
    img[0x8800 - r.start] ^= 0x55           # below the calibration area
    honda_rwd.balance(img, r.start)
    bad = tmp / "bad.RWD"
    bad.write_bytes(honda_rwd.build(r, bytes(img)))
    c = by_name(preflight.run(bad, bk, "37805-RBJ-3150", 13.6))["diff"]
    assert not c.ok and "outside" in c.detail


def test_corrupt_file_refused(setup):
    tmp, _, out, bk = setup
    d = bytearray(out.read_bytes()); d[200] ^= 1
    (tmp / "c.RWD").write_bytes(d)
    assert not preflight.run(tmp / "c.RWD", bk)[0].ok


def test_obd_volts_on_virtual_bus():
    can = pytest.importorskip("can"); isotp = pytest.importorskip("isotp")
    import pcm_diag
    with can.Bus(interface="virtual", channel="v") as ecu_bus, can.Bus(interface="virtual", channel="v") as bus:
        a = isotp.Address(isotp.AddressingMode.Normal_11bits, txid=0x7E8, rxid=0x7E0)
        ecu = isotp.CanStack(ecu_bus, address=a, params={"tx_padding": 0})
        ecu.start()
        stop = threading.Event()

        def serve():
            while not stop.is_set():
                if ecu.recv(block=True, timeout=0.05) == b"\x01\x42":
                    ecu.send(b"\x41\x42" + struct.pack(">H", 13580))

        t = threading.Thread(target=serve, daemon=True); t.start()
        try:
            assert pcm_diag.obd_volts(bus) == 13.58
        finally:
            stop.set(); t.join(); ecu.stop()
