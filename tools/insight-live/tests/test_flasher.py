"""Flash and Recover hand-off: preflight gates the launch, recovery picks the right stock backup, PCM reads."""
import hashlib
import json
import sys

import pytest

from insight_live import diag, editor, flasher
from test_editor import make_rwd

CAL = "37805-RBJ-3150"


def backup(tmp, src, cal=CAL, stem="VIN_37805-RBJ-3150_20261212"):
    bk = tmp / "bk"
    bk.mkdir(exist_ok=True)
    f = bk / f"{stem}.RWD"
    f.write_bytes(src.read_bytes())
    (bk / f"{stem}.json").write_text(json.dumps(
        {"vin": "VIN", "cal_id": cal, "rwd": src.name, "sha256": hashlib.sha256(f.read_bytes()).hexdigest()}))
    return bk, f


@pytest.fixture
def setup(tmp_path):
    src = make_rwd(tmp_path)
    s = editor.Session(src)
    ev = next(i for i, e in enumerate(editor.calib.CATALOG) if e.addr == 0x1BE6C)
    s.set(ev, "z", 4, 9, 8001)
    out = tmp_path / "edited.RWD"
    s.export(out)
    bk, f = backup(tmp_path, src)
    return out, bk, f


def test_flash_go(setup):
    out, bk, _ = setup
    p = flasher.plan_flash(out, bk, CAL, 13.6)
    assert p.go and p.rwd == out and p.steps is flasher.FLASH_STEPS


@pytest.mark.parametrize("cal,volts", [("37805-RBJ-3160", 13.6), (CAL, 11.9), ("", 13.6), (CAL, None)])
def test_flash_no_go(setup, cal, volts):
    out, bk, _ = setup
    assert not flasher.plan_flash(out, bk, cal, volts).go


def test_flash_refuses_tampered_backup(setup):
    out, bk, f = setup
    d = bytearray(f.read_bytes())
    d[-1] ^= 0xFF
    f.write_bytes(bytes(d))
    assert not flasher.plan_flash(out, bk, CAL, 13.6).go


def test_recover_uses_stock_backup(setup):
    _, bk, f = setup
    p = flasher.plan_recover(bk, CAL, 13.2)
    assert p.go and p.rwd == f and p.steps is flasher.RECOVER_STEPS
    assert next(c for c in p.checks if c.name == "diff").detail.startswith("identical")


@pytest.mark.parametrize("cal,why", [("", "no calibration ID"), ("37805-RBJ-3160", "no backup for")])
def test_recover_no_backup(setup, cal, why):
    _, bk, _ = setup
    p = flasher.plan_recover(bk, cal, 13.2)
    assert not p.go and p.rwd is None and why in p.checks[0].detail


def test_recover_low_volts_no_go(setup):
    _, bk, _ = setup
    assert not flasher.plan_recover(bk, CAL, 12.0).go


class FakeTp:
    def __init__(self, volts_reply):
        self.volts_reply = volts_reply

    def request(self, ecu, payload):
        if ecu == flasher.PCM_UDS:
            assert payload == b"\x22\xf1\x81"
            return b"\x62\xf1\x81" + CAL.encode() + b"\0\0"
        assert ecu == flasher.PCM_OBD and payload == b"\x01\x42"
        if isinstance(self.volts_reply, Exception):
            raise self.volts_reply
        return self.volts_reply


def test_read_pcm():
    assert flasher.read_pcm(FakeTp(b"\x41\x42\x35\x20")) == (CAL, 13.6)
    assert flasher.read_pcm(FakeTp(diag.DiagError("timeout"))) == (CAL, None)


def test_launch(tmp_path, monkeypatch):
    with pytest.raises(FileNotFoundError):
        flasher.launch_hrt(tmp_path / flasher.HRT_EXE)
    exe = tmp_path / "hrt" / flasher.HRT_EXE
    exe.parent.mkdir()
    exe.write_bytes(b"MZ")
    calls = []
    monkeypatch.setattr(flasher.subprocess, "Popen", lambda cmd, cwd: calls.append((cmd, cwd)))
    monkeypatch.setattr(sys, "platform", "win32")
    flasher.launch_hrt(exe)
    assert calls == [([str(exe)], str(exe.parent))]
    monkeypatch.setattr(sys, "platform", "linux")
    with pytest.raises(OSError):
        flasher.launch_hrt(exe)


def test_gui_flash_tab(setup, monkeypatch):
    from PySide6.QtWidgets import QApplication, QMessageBox
    from insight_live import app as gui
    out, bk, _ = setup
    qapp = QApplication.instance() or QApplication([])
    w = gui.MainWindow()
    t = w.flash_tab
    t._planned(flasher.plan_flash(out, bk, "37805-RBJ-3160", 13.6))
    assert t.status.text().startswith("NO-GO") and t.table.item(3, 1).text() == "FAIL"
    launched = []
    monkeypatch.setattr(gui.QMessageBox, "warning", lambda *a, **k: QMessageBox.Ok)
    monkeypatch.setattr(flasher, "launch_hrt", lambda exe: launched.append(exe))
    t.hrt.setText("C:/HRT/FlashToolTest.exe")
    t._planned(flasher.plan_recover(bk, CAL, 13.2))
    assert launched == ["C:/HRT/FlashToolTest.exe"]
    assert qapp.clipboard().text().endswith(".RWD") and "STOCK backup" in t.steps.toPlainText()
    w.close()
