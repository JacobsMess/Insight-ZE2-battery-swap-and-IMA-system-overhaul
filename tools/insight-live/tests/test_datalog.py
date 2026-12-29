"""CSV datalogging and PID polling against the simulated board; GUI smoke test of the new tabs."""
import csv
import os
import time

import pytest

from insight_live import datalog, diag
from insight_live.decode import Decoder
from insight_live.link import Link
from insight_live.sim import serve


@pytest.fixture()
def board():
    srv, b = serve(port=0)
    dec = Decoder()
    link = Link.tcp(*srv.server_address, on_frame=dec.feed)
    link.set_interest("live", dec.ids())
    yield link, dec
    link.close()
    srv.stop_event.set()
    srv.shutdown()


def test_columns_follow_mode_and_filter():
    dec = Decoder()
    cols = datalog.columns(dec, "soc")
    assert {(c.bus, c.msg, c.signal) for c in cols} >= {(1, "IMA_SOC", "SOC"), (1, "IMA_SOC2", "SOC")}
    assert all(c.bus == 1 for c in cols)               # tap mode: IMA-CAN is bus 1
    dec.mode = "inline"
    assert {c.bus for c in datalog.columns(dec, "IMA_SOC")} == {0, 1}
    assert not any("Counter" in c.signal for c in datalog.columns(dec))


def test_csv_log_and_pid_poller(board, tmp_path):
    link, dec = board
    link.command("mode diag")
    dec.mode = "diag"
    poller = datalog.PidPoller(link).start()
    log = datalog.CsvLog(tmp_path / "l.csv", datalog.columns(dec, "SOC"), list(datalog.LOG_PIDS))
    deadline = time.monotonic() + 5
    while time.monotonic() < deadline and (0x0C not in poller.values or not dec.values):
        time.sleep(0.1)
    for _ in range(5):
        log.sample(dec, poller.values)
        time.sleep(0.05)
    poller.stop()
    log.close()
    assert poller.pids == [0x0C, 0x0D, 0x04, 0x05]     # trimmed to what the (simulated) PCM supports
    rows = list(csv.DictReader((tmp_path / "l.csv").open()))
    assert len(rows) == 5
    last = rows[-1]
    assert 0 < float(last["b1 IMA_SOC.SOC [%]"]) <= 100
    assert float(last["PID 0C Engine speed [rpm]"]) >= 0
    assert last["PID 42 Control module voltage [V]"] == ""   # unsupported: empty, not an error


def test_stale_values_are_blank(tmp_path):
    dec = Decoder()
    log = datalog.CsvLog(tmp_path / "s.csv", datalog.columns(dec, "IMA_SOC"))
    log.sample(dec)
    log.close()
    row = list(csv.reader((tmp_path / "s.csv").open()))[1]
    assert row[2:] == [""] * (len(row) - 2)


@pytest.mark.skipif(not os.environ.get("QT_QPA_PLATFORM"), reason="set QT_QPA_PLATFORM=offscreen for GUI tests")
def test_gui_tabs_smoke(tmp_path):
    from PySide6.QtWidgets import QApplication
    from insight_live.app import MainWindow
    from test_editor import EV, make_rwd
    app = QApplication.instance() or QApplication([])
    w = MainWindow(sim=True, rwd=str(make_rwd(tmp_path)))
    ct = w.cal_tab
    ct.tree.setCurrentItem(ct.items[EV])
    ct.table.item(5, 10).setText("9000")                  # 80 % row, 100 km/h column
    assert [(c.cell, c.new) for c in ct.session.changes()] == [("80 %, 100 km/h", 9000)]
    assert ct.changes.topLevelItemCount() == 1
    assert ct._plot.delta()[4][9] == 9000 - 8000 and ct.fig.axes      # chart follows the edit
    for view in ("Heatmaps", "Difference", "3D"):
        ct.view.setCurrentText(view)
        assert view.lower() in ct.fig._suptitle.get_text()
    ct.undo()
    assert not ct.session.changes()
    t0 = time.monotonic()
    while time.monotonic() - t0 < 3:
        app.processEvents()
        w.drain()
        time.sleep(0.05)
    w.tabs.setCurrentWidget(w.gauges_tab)
    w.show()
    w.gauges_tab.refresh()
    assert w.gauges_tab.gauges[0].value.text().endswith("%")
    w.toggle_connection()
    w.close()
