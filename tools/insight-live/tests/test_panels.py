"""EV cruise, battery, checklists and DID scan: back ends, and the tabs against the simulated board."""
import json
import time

from insight_live import battery, checklists, diag
from insight_live.decode import Value
from insight_live.sim import serve
from insight_live.link import Link


def _v(can_id, sig, val, t):
    return (1, can_id, sig), Value(1, "m", can_id, sig, val, "", t)


def test_battery_rows_and_flags():
    t = 100.0
    vals = dict([_v(0x231, "SOC", 55.0, t), _v(0x111, "HV_DC_Voltage", 150.0, t), _v(0x169, "BatteryPower", 3000, t),
                 _v(0x179, "DischargeLimit", 9000, t), _v(0x179, "ChargeLimit", -8000, t),
                 _v(0x179, "BecmState", 3, t), _v(0x179, "Flags_D7", 7, t), _v(0x261, "TorqueLimitPos", 100.0, t)])
    rows = {r.item: r for r in battery.rows(vals, now=t)}
    assert rows["Pack current (power ÷ voltage)"].value == "20.0"
    assert rows["Assist headroom (allowance - power)"].value == "6000"
    assert rows["BECM flags (0x179 B6)"].status == battery.OK
    vals.update([_v(0x179, "Flags_D7", 15, t), _v(0x179, "BecmState", 2, t), _v(0x261, "TorqueLimitPos", 0.0, t)])
    rows = {r.item: r for r in battery.rows(vals, now=t)}
    assert rows["BECM flags (0x179 B6)"].status == battery.NOTE
    assert rows["BECM state (0x179 B5)"].status == battery.WARN
    assert any("no assist" in f for f in battery.faults(vals, now=t))
    assert battery.b6_text(0x87)[0] == battery.WARN
    stale = {r.item: r for r in battery.rows(vals, now=t + 5)}
    assert stale["SOC (real, from the BECM)"].status == battery.MISSING


def test_checklist_run_round_trip(tmp_path):
    r = checklists.Run("B2", [True, True])
    assert len(r.ticks) == len(checklists.BY_KEY["B2"].steps) and not r.done
    p = r.save(tmp_path / "c.json")
    assert json.loads(p.read_text())["steps"][0]["done"]
    assert checklists.Run.load(p).ticks == r.ticks
    assert {c.key for c in checklists.LISTS} >= {"B1", "B2", "B3", "B4", "SOC", "CAP", "EVC"}


def test_did_scan_and_poll_on_sim():
    srv, b = serve(port=0)
    link = Link.tcp(*srv.server_address)
    try:
        link.command("mode diag")
        link.set_interest("diag", diag.DIAG_RX_IDS)
        tp = diag.IsoTp(link, timeout=0.3)
        rows = diag.did_scan(tp, 0x03, 0x1FFE, 0x2002)
        assert [r[0] for r in rows] == ["2001"] and rows[0][1] == "12 34"     # 0x31 replies not listed
        rows = diag.did_scan(tp, 0x03, 0x25FF, 0x2600)
        assert rows[0][0] == "2600" and "SIM-BECM" in rows[0][2]
        assert diag.did_poll(tp, 0x04, [0x2700, 0x2701]) == {0x2700: bytes([1, 2, 3]), 0x2701: None}
        sent = [d for i, d in b.sent if i == 0x18DA03F1]
        assert all((d[0] == 3 and d[1] == 0x22) or d[0] >> 4 == 3 for d in sent)   # only 0x22, plus flow control
        rows = diag.did_scan(diag.IsoTp(link, timeout=0.05), 0x3A, 0x0000, 0x00FF)     # nobody there
        assert rows[-1][0] == "stopped" and "timeouts" in rows[-1][1]
    finally:
        link.close()
        srv.stop_event.set()
        srv.shutdown()


def test_gui_new_tabs_smoke(monkeypatch):
    from PySide6.QtWidgets import QApplication, QMessageBox
    from insight_live.app import MainWindow
    app = QApplication.instance() or QApplication([])
    monkeypatch.setattr(QMessageBox, "warning", lambda *a, **k: QMessageBox.Ok)
    w = MainWindow(sim=True)

    def pump(s):
        t0 = time.monotonic()
        while time.monotonic() - t0 < s:
            app.processEvents()
            w.drain()
            time.sleep(0.02)

    w.link.command("mode inline")
    w.refresh_mode()
    w.show()
    w.tabs.setCurrentWidget(w.battery_tab)
    pump(1.0)
    w.battery_tab.refresh()
    assert w.battery_tab.table.rowCount() > 8
    ev = w.evc_tab
    ev.cap.setValue(30)
    ev.arm()
    assert ev.armed and ev.slider.isEnabled()
    pump(0.6)
    assert ev.detail.text().startswith("Board says:") and ev.state.text() in ("ARMED, WAITING", "DRIVING")
    ev.slider.setValue(50)                                   # 15 Nm
    pump(0.6)
    o = w.link.command("ovr")
    assert "evc=1,750,1500,3000" in o
    w.instant_off()
    assert not ev.armed
    pump(0.5)
    assert "ovr on=0" in w.link.command("ovr")
    ck = w.checklist_tab
    ck.pick.setCurrentIndex([c.key for c in checklists.LISTS].index("CAP"))
    assert ck.log_btn.isEnabled() and ck.steps.count() == len(checklists.BY_KEY["CAP"].steps)
    w.toggle_connection()
    w.close()
