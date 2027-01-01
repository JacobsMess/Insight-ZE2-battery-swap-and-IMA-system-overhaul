"""Insight Live: desktop GUI for the logger board (live data, gauges, CSV logging, diagnostics, calibration editor,
overrides, flash and recover via HondaReflashTool).

    python -m insight_live              # connect over the board's Wi-Fi (192.168.4.1) or USB
    python -m insight_live --sim        # start with the built-in simulated board
"""
from __future__ import annotations

import argparse
import json
import queue
import sys
import threading
import time
from pathlib import Path

from PySide6.QtCore import QObject, QSettings, Qt, QTimer, Signal
from PySide6.QtGui import QBrush, QColor, QKeySequence, QShortcut
from PySide6.QtWidgets import (QApplication, QButtonGroup, QCheckBox, QComboBox, QDoubleSpinBox, QFileDialog,
                               QFormLayout, QGridLayout, QGroupBox, QHBoxLayout, QHeaderView, QLabel, QLineEdit, QMainWindow,
                               QMessageBox, QPlainTextEdit, QProgressBar, QPushButton, QRadioButton, QSplitter, QTableWidget,
                               QTableWidgetItem, QTabWidget, QTreeWidget, QTreeWidgetItem, QVBoxLayout, QWidget)

from matplotlib.backends.backend_qtagg import FigureCanvasQTAgg
from matplotlib.figure import Figure

from . import calib, datalog, diag, editor, flasher, plot, presets
from .decode import BUS_ROLE, OVERRIDDEN, Decoder
from .link import DEFAULT_HOST, BoardError, Frame, Link, serial_ports
from .overrides import Overrides
from .panels import BatteryTab, ChecklistTab, DidScanBox, EvCruiseTab

MODE_HELP = {
    "tap": "Listen only on both buses. Works with the current backprobe wiring. SavvyCAN works as before.",
    "diag": "Bus 0 (F-CAN) acknowledges and can send OBD/UDS read requests; bus 1 stays listen-only. "
            "Works with the backprobe wiring.",
    "inline": "IMA-CAN must be CUT at the MCM: bus 0 to the PCM side, bus 1 to the MCM side. The board forwards "
              "every frame and applies the overrides. Without the cut, this mode puts duplicate frames on the bus.",
}


HB_MS = 200


class Bridge(QObject):
    """Carries results from worker threads to the GUI thread."""
    done = Signal(object, object)      # (callback, result or exception)


def table_item(text, align_right=False) -> QTableWidgetItem:
    it = QTableWidgetItem(str(text))
    it.setFlags(it.flags() & ~Qt.ItemIsEditable)
    if align_right:
        it.setTextAlignment(Qt.AlignRight | Qt.AlignVCenter)
    return it


def fmt(v) -> str:
    if isinstance(v, float):
        return f"{v:.3f}".rstrip("0").rstrip(".")
    return str(v)


# ---------------------------------------------------------------- live data

class LiveTab(QWidget):
    COLS = ["Bus", "ID", "Message", "Signal", "Value", "Unit", "Sent by board", "Age (s)"]

    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.win = win
        self.filter = QLineEdit(placeholderText="Filter: message, signal or ID (e.g. SOC, 141, Torque; a|b for either)")
        self.table = QTableWidget(0, len(self.COLS))
        self.table.setHorizontalHeaderLabels(self.COLS)
        self.table.horizontalHeader().setSectionResizeMode(QHeaderView.ResizeToContents)
        self.table.horizontalHeader().setSectionResizeMode(2, QHeaderView.Stretch)
        self.table.verticalHeader().hide()
        self.note = QLabel()
        self.log_btn = QPushButton("Start CSV log...")
        self.log_btn.clicked.connect(self.toggle_log)
        self.rate = QComboBox()
        self.rate.addItems(["10 Hz", "20 Hz", "5 Hz", "1 Hz"])
        self.with_pids = QCheckBox("Also poll engine PIDs from the PCM (diag mode)")
        self.log_status = QLabel("Logs every signal that matches the filter (empty filter = all).")
        logrow = QHBoxLayout()
        for w in (self.log_btn, QLabel("Rate"), self.rate, self.with_pids):
            logrow.addWidget(w)
        logrow.addWidget(self.log_status, 1)
        lay = QVBoxLayout(self)
        lay.addWidget(self.filter)
        lay.addLayout(logrow)
        lay.addWidget(self.table)
        lay.addWidget(self.note)
        self._keys: list = []
        self.csv: datalog.CsvLog | None = None
        self.log_timer = QTimer(self, timeout=self.log_tick)

    def toggle_log(self):
        win = self.win
        if self.csv:
            self.log_timer.stop()
            self.csv.close()
            if win.pid_poller:
                win.pid_poller.stop()
                win.pid_poller = None
            self.log_status.setText(f"Saved {self.csv.rows} rows to {self.csv.path}")
            self.csv = None
            self.log_btn.setText("Start CSV log...")
            return
        pids = []
        if self.with_pids.isChecked():
            if not win.link or win.mode != "diag":
                QMessageBox.information(self, "CSV log", "PID polling needs a connected board in diag mode.")
                return
            win.pid_poller = datalog.PidPoller(win.link).start()
            pids = list(datalog.LOG_PIDS)
        cols = datalog.columns(win.decoder, self.filter.text())
        default = Path.home() / f"insight_{time.strftime('%Y%m%d_%H%M%S')}.csv"
        path, _ = QFileDialog.getSaveFileName(self, "CSV log", str(default), "CSV (*.csv)")
        if not path:
            if win.pid_poller:
                win.pid_poller.stop()
                win.pid_poller = None
            return
        self.csv = datalog.CsvLog(path, cols, pids)
        hz = int(self.rate.currentText().split()[0])
        self.log_timer.start(int(1000 / hz))
        self.log_btn.setText("Stop CSV log")
        self.log_status.setText(f"Logging {len(cols)} signals{' + PIDs' if pids else ''} to {path}")

    def log_tick(self):
        if not self.csv:
            return
        p = self.win.pid_poller
        self.csv.sample(self.win.decoder, p.values if p else None)
        if self.csv.rows % 50 == 0:
            err = f"  ({p.error})" if p and p.error else ""
            self.log_status.setText(f"Logging to {self.csv.path.name}: {self.csv.rows} rows{err}")

    def refresh(self):
        dec = self.win.decoder
        roles = BUS_ROLE[dec.mode]
        self.note.setText(f"Bus 0 = {roles[0]}, bus 1 = {roles[1]}.  "
                          "'Sent by board' shows a value the board rewrote (inline mode, overrides on).")
        f = self.filter.text()
        now = time.monotonic()
        vals = [v for k, v in sorted(dec.values.items()) if now - v.t < 10
                and datalog.matches(f, v.msg, v.signal, v.can_id)]
        keys = [(v.bus, v.can_id, v.signal) for v in vals]
        if keys != self._keys:
            self.table.setRowCount(len(vals))
            for r, v in enumerate(vals):
                for c, t in enumerate([v.bus, f"{v.can_id:03X}", v.msg, v.signal, "", v.unit, "", ""]):
                    self.table.setItem(r, c, table_item(t, c in (4, 6, 7)))
            self._keys = keys
        for r, v in enumerate(vals):
            sent = v.sent_now(now)
            sent = None if sent == v.value else sent
            self.table.item(r, 4).setText(fmt(v.value))
            self.table.item(r, 6).setText("" if sent is None else fmt(sent))
            self.table.item(r, 7).setText(f"{now - v.t:.1f}")
            stale = now - v.t > 1.0
            self.table.item(r, 4).setForeground(QBrush(QColor("gray" if stale else "black")))
            if v.can_id in OVERRIDDEN:
                self.table.item(r, 6).setBackground(QBrush(QColor("#ffe0b2" if sent is not None else "white")))


# ---------------------------------------------------------------- gauges

# (message, signal) -> (min, max) for the bar; anything else scales to what it has seen
GAUGE_RANGES = {
    ("IMA_SOC", "SOC"): (0, 100), ("IMA_TorqueStatus", "TorqueActual"): (-100, 100),
    ("PCM_IMA_TorqueRequest", "TorqueRequest"): (-100, 100), ("IMA_BatteryPower", "BatteryPower"): (-15000, 15000),
    ("IMA_MotorStatus", "HV_DC_Voltage"): (100, 220), ("IMA_PowerLimits", "DischargeLimit"): (0, 15000),
    ("IMA_PowerLimits", "ChargeLimit"): (-15000, 0), ("VehicleSpeed_158", "VehicleSpeed"): (0, 180),
    ("PCM_Engine", "EngineSpeed"): (0, 6500), ("PCM_Status173", "AllCylinderIdle"): (0, 1),
    ("IMA_SOC2", "BatteryTemp"): (-10, 60), ("IMA_MotorStatus", "MotorSpeed"): (0, 6500),
}
DEFAULT_GAUGES = ["IMA_SOC.SOC", "IMA_TorqueStatus.TorqueActual", "PCM_IMA_TorqueRequest.TorqueRequest",
                  "IMA_BatteryPower.BatteryPower", "IMA_MotorStatus.HV_DC_Voltage", "IMA_PowerLimits.DischargeLimit",
                  "VehicleSpeed_158.VehicleSpeed", "PCM_Engine.EngineSpeed", "PCM_Status173.AllCylinderIdle"]


class Gauge(QGroupBox):
    def __init__(self, choices: list[str], current: str):
        super().__init__()
        self.pick = QComboBox()
        self.pick.addItems(choices)
        self.pick.setCurrentText(current)
        self.value = QLabel("--")
        self.value.setAlignment(Qt.AlignCenter)
        self.value.setStyleSheet("font-size:34px;font-weight:bold")
        self.bar = QProgressBar(textVisible=False)
        self.range_lbl = QLabel()
        lay = QVBoxLayout(self)
        lay.addWidget(self.pick)
        lay.addWidget(self.value)
        lay.addWidget(self.bar)
        lay.addWidget(self.range_lbl)
        self.lo = self.hi = None

    def show_value(self, v, unit: str):
        key = tuple(self.pick.currentText().split(".", 1))
        if v is None:
            self.value.setText("--")
            self.value.setStyleSheet("font-size:34px;font-weight:bold;color:gray")
            return
        self.value.setStyleSheet("font-size:34px;font-weight:bold")
        self.value.setText(f"{fmt(v)} {unit}")
        if not isinstance(v, (int, float)):
            return
        lo, hi = GAUGE_RANGES.get(key, (None, None))
        if lo is None:
            self.lo = v if self.lo is None else min(self.lo, v)
            self.hi = v if self.hi is None else max(self.hi, v)
            lo, hi = self.lo, self.hi
        span = (hi - lo) or 1
        self.bar.setValue(int(max(0, min(1, (v - lo) / span)) * 1000))
        self.bar.setMaximum(1000)
        self.range_lbl.setText(f"{fmt(lo)} .. {fmt(hi)}")


class GaugesTab(QWidget):
    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.win = win
        self.settings = QSettings("open-sight", "insight-live")
        dec = win.decoder
        sigs = sorted({f"{m.name}.{s.name}" for db in (dec.ima, dec.fcan) for m in db.messages for s in m.signals
                       if not s.name.startswith(("Counter", "Checksum"))})
        self.units = {f"{m.name}.{s.name}": s.unit or "" for db in (dec.ima, dec.fcan) for m in db.messages
                      for s in m.signals}
        for pid in datalog.LOG_PIDS:
            name, unit, _, _ = diag.PIDS[pid]
            sigs.append(f"PID.{pid:02X} {name}")
            self.units[f"PID.{pid:02X} {name}"] = unit
        saved = self.settings.value("gauges", DEFAULT_GAUGES)
        grid = QGridLayout(self)
        self.gauges = []
        for i in range(9):
            g = Gauge(sigs, saved[i] if i < len(saved) else DEFAULT_GAUGES[i])
            g.pick.currentTextChanged.connect(self.save)
            grid.addWidget(g, i // 3, i % 3)
            self.gauges.append(g)
        grid.addWidget(QLabel("PID gauges update while a CSV log polls PIDs. Grey = not seen for 1 s."), 3, 0, 1, 3)

    def save(self, *_):
        self.settings.setValue("gauges", [g.pick.currentText() for g in self.gauges])

    def refresh(self):
        if not self.isVisible():
            return
        now = time.monotonic()
        latest: dict[str, tuple[float, object]] = {}
        for v in self.win.decoder.values.values():
            k = f"{v.msg}.{v.signal}"
            if now - v.t <= 1.0 and (k not in latest or v.t > latest[k][0]):
                latest[k] = (v.t, v.value)
        p = self.win.pid_poller
        for pid, val in (p.values.items() if p else ()):
            latest[f"PID.{pid:02X} {diag.PIDS[pid][0]}"] = (now, val)
        for g in self.gauges:
            k = g.pick.currentText()
            g.show_value(latest[k][1] if k in latest else None, self.units.get(k, ""))


# ---------------------------------------------------------------- diagnostics

class DiagTab(QWidget):
    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.win = win
        self.ecu = QComboBox()
        self.ecu.addItems([e.name for e in diag.ECUS])
        self.buttons = []
        row = QHBoxLayout()
        row.addWidget(QLabel("ECU"))
        row.addWidget(self.ecu)
        for label, fn in (("Live PIDs", self.pids), ("DTCs", self.dtcs), ("Identifiers", self.ids),
                          ("IMA data list", self.ima), ("Discover modules", self.discover),
                          ("Clear DTCs...", self.clear)):
            b = QPushButton(label)
            b.clicked.connect(fn)
            row.addWidget(b)
            self.buttons.append(b)
        self.poll = QCheckBox("Repeat IMA data list every 1 s")
        row.addWidget(self.poll)
        row.addStretch()
        self.to_diag = QPushButton("Switch board to diag mode")
        self.to_diag.clicked.connect(lambda: win.overrides_tab.set_mode("diag"))
        self.status = QLabel("Diagnostics need the board in diag mode (bus 0 on F-CAN or the OBD port).")
        self.table = QTableWidget(0, 3)
        self.table.setHorizontalHeaderLabels(["Item", "Value", "Unit"])
        self.table.horizontalHeader().setSectionResizeMode(QHeaderView.ResizeToContents)
        self.table.horizontalHeader().setSectionResizeMode(1, QHeaderView.Stretch)
        self.table.verticalHeader().hide()
        lay = QVBoxLayout(self)
        lay.addLayout(row)
        top = QHBoxLayout()
        top.addWidget(self.status)
        top.addStretch()
        top.addWidget(self.to_diag)
        lay.addLayout(top)
        self.did_box = DidScanBox(self)
        lay.addWidget(self.did_box)
        lay.addWidget(self.table)
        self.busy = False
        self.poll_timer = QTimer(self, interval=1000, timeout=self._poll)
        self.poll_timer.start()

    def _ecu(self) -> diag.Ecu:
        return diag.ECU_BY_NAME[self.ecu.currentText()]

    def _run(self, title: str, fn):
        if self.busy or not self.win.link:
            return
        if self.win.pid_poller:
            self.status.setText("Stop the CSV log's PID polling first (Live data tab).")
            return
        if self.win.mode != "diag":
            self.status.setText("Switch the board to diag mode first.")
            return
        self.busy = True
        self.status.setText(f"{title}...")
        link = self.win.link

        def job():
            link.set_interest("diag", diag.DIAG_RX_IDS)
            return fn(diag.IsoTp(link))

        self.win.run_async(job, lambda r: self._show(title, r))

    def _show(self, title: str, result):
        self.busy = False
        if isinstance(result, Exception):
            self.status.setText(f"{title}: {result}")
            return
        self.status.setText(f"{title}: {len(result)} rows, {time.strftime('%H:%M:%S')}")
        self.table.setRowCount(len(result))
        for r, row in enumerate(result):
            row = list(row) + [""] * (3 - len(row))
            for c in range(3):
                self.table.setItem(r, c, table_item(row[c], c == 1))

    def pids(self):
        e = self._ecu()
        self._run("Live PIDs", lambda tp: diag.read_pids(tp, e))

    def dtcs(self):
        e = self._ecu()
        if e.tx == 0x7E0:
            self._run("DTCs", lambda tp: diag.obd_dtcs(tp, e))
        else:
            self._run("DTCs", lambda tp: diag.uds_dtcs(tp, e))

    def ids(self):
        e = self._ecu()
        self._run("Identifiers", lambda tp: diag.read_ids(tp, e))

    def ima(self):
        self._run("IMA data list", diag.ima_datalist)

    def discover(self):
        self._run("Discover modules (about 10 s)", diag.discover)

    def clear(self):
        e = self._ecu()
        if QMessageBox.question(self, "Clear DTCs", f"Clear stored DTCs and freeze frames in {e.name}?\n"
                                "Read and note them first; readiness monitors also reset.") != QMessageBox.Yes:
            return
        self._run("Clear DTCs", lambda tp: [("result", diag.clear_dtcs(tp, e))])

    def _poll(self):
        if self.poll.isChecked() and not self.busy and self.win.mode == "diag":
            self.ima()


# ---------------------------------------------------------------- calibration editor

class CalTab(QWidget):
    """Calibration editor: labelled tables for any 1 MB J-series version, diff vs stock, undo, export."""

    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.win = win
        self.session: editor.Session | None = None
        self.settings = QSettings("open-sight", "insight-live")
        self._filling = False
        self.file = QLabel("No file. Open a stock 37805-RBJ RWD (any 1 MB J-series version).")
        self.file.setWordWrap(True)
        self.raw = QCheckBox("Raw values (read-only)")
        self.raw.toggled.connect(self.show_current)
        bar = QHBoxLayout()
        for label, fn in (("Open stock RWD...", self.open), ("Reference RWD...", self.choose_ref),
                          ("Load patch set...", self.load_patch), ("Undo", self.undo), ("Redo", self.redo),
                          ("Revert all", self.revert_all), ("Export patched RWD...", self.export)):
            b = QPushButton(label)
            b.clicked.connect(lambda _=False, f=fn: f())
            bar.addWidget(b)
        bar.addWidget(QLabel("  One-click:"))
        for name, (_, tip) in presets.PRESETS.items():
            b = QPushButton(name)
            b.setToolTip(tip)
            b.clicked.connect(lambda _=False, n=name: self.preset(n))
            bar.addWidget(b)
        bar.addStretch()
        bar.addWidget(self.raw)
        QShortcut(QKeySequence.Undo, self, activated=self.undo)
        QShortcut(QKeySequence.Redo, self, activated=self.redo)

        self.tree = QTreeWidget()
        self.tree.setHeaderHidden(True)
        self.items: list[QTreeWidgetItem] = []
        groups: dict[str, QTreeWidgetItem] = {}
        for i, e in enumerate(calib.CATALOG):
            g = groups.get(e.group) or QTreeWidgetItem(self.tree, [e.group])
            groups[e.group] = g
            it = QTreeWidgetItem(g, [e.name])
            it.setData(0, Qt.UserRole, i)
            self.items.append(it)
        self.tree.expandAll()
        self.tree.currentItemChanged.connect(self.show_current)
        self.title = QLabel()
        self.title.setWordWrap(True)
        self.table = QTableWidget()
        self.table.itemChanged.connect(self.edited)
        self.view = QComboBox()
        self.view.addItems(plot.VIEWS)
        self.view.setCurrentText(self.settings.value("chart_view", "Curves"))
        self.view.currentTextChanged.connect(self._view_changed)
        self.fig = Figure(figsize=(5, 4), dpi=100, layout="constrained")
        self.canvas = FigureCanvasQTAgg(self.fig)
        self._plot: plot.Data | None = None
        self.changes = QTreeWidget()
        self.changes.setHeaderLabels(["Table", "Cell", "Stock", "New", "Unit"])
        self.changes.header().setSectionResizeMode(QHeaderView.ResizeToContents)
        self.warn = QLabel()
        self.warn.setWordWrap(True)
        self.warn.setStyleSheet("color:#b71c1c")
        right = QSplitter(Qt.Vertical)
        top = QWidget()
        tl = QVBoxLayout(top)
        tl.addWidget(self.title)
        chart = QWidget()
        cl = QVBoxLayout(chart)
        cl.setContentsMargins(0, 0, 0, 0)
        vr = QHBoxLayout()
        vr.addWidget(QLabel("Chart vs stock:"))
        vr.addWidget(self.view)
        vr.addStretch()
        cl.addLayout(vr)
        cl.addWidget(self.canvas, 1)
        table_chart = QSplitter()
        table_chart.addWidget(self.table)
        table_chart.addWidget(chart)
        table_chart.setSizes([500, 450])
        tl.addWidget(table_chart, 1)
        bottom = QWidget()
        bl = QVBoxLayout(bottom)
        bl.addWidget(QLabel("Changes from stock"))
        bl.addWidget(self.changes)
        bl.addWidget(self.warn)
        right.addWidget(top)
        right.addWidget(bottom)
        right.setSizes([550, 250])
        split = QSplitter()
        split.addWidget(self.tree)
        split.addWidget(right)
        split.setSizes([300, 900])
        lay = QVBoxLayout(self)
        lay.addLayout(bar)
        lay.addWidget(self.file)
        lay.addWidget(split, 1)

    # ---- files ----
    def _ref_for(self, path: Path) -> str | None:
        for name in ("37805-RBJ-3150-M1", "37805-RBJ-3160-M1"):
            for p in path.parent.glob(f"{name}.[Rr][Ww][Dd]*"):
                return str(p)
        saved = self.settings.value("ref_rwd", "")
        return saved if saved and Path(saved).exists() else None

    def open(self, path: str | None = None, ref: str | None = None):
        if self.session and self.session.changes() and QMessageBox.question(
                self, "Calibration", "Discard the current edits?") != QMessageBox.Yes:
            return
        if not path:
            path, _ = QFileDialog.getOpenFileName(self, "Stock PCM RWD", str(Path.home()),
                                                  "Honda RWD (*.RWD *.rwd *.gz);;All (*)")
        if not path:
            return
        try:
            s = editor.Session(path, ref or self._ref_for(Path(path)))
        except (OSError, ValueError) as e:
            QMessageBox.warning(self, "Calibration", f"{path}:\n{e}")
            return
        self.session = s
        self.refresh_all()

    def choose_ref(self):
        path, _ = QFileDialog.getOpenFileName(self, "Reference RWD: stock 37805-RBJ-3150 or 3160", str(Path.home()),
                                              "Honda RWD (*.RWD *.rwd *.gz);;All (*)")
        if not path:
            return
        self.settings.setValue("ref_rwd", path)
        if self.session:
            self.open(str(self.session.path), path)

    def load_patch(self):
        if not self.session:
            return
        path, _ = QFileDialog.getOpenFileName(self, "Patch set", str(editor.PCM_FLASH / "patches"), "JSON (*.json)")
        if not path:
            return
        try:
            report = self.session.load_patch(json.loads(Path(path).read_text()))
        except (OSError, ValueError, KeyError) as e:
            QMessageBox.warning(self, "Load patch set", str(e))
            return
        self.win.on_log("\n".join(report))
        self.refresh_all()

    def preset(self, name: str):
        if not self.session:
            QMessageBox.information(self, name, "Open the stock RWD for your PCM's version first.")
            return
        try:
            report = presets.apply(self.session, name)
        except (OSError, ValueError, KeyError) as e:
            QMessageBox.warning(self, name, f"{e}\n\nPresets apply to stock cells; Stock first, then the preset.")
            return
        self.win.on_log(f"{name} on {self.session.version}: " + "; ".join(report))
        self.refresh_all()

    def export(self):
        s = self.session
        if not s:
            return
        ch = s.changes()
        if not ch and not s.patch_spec()["patches"]:
            QMessageBox.information(self, "Export", "No changes from stock.")
            return
        warn = s.warnings()
        text = (f"{len(ch)} cells differ from stock {s.version}.\n\n" +
                ("\n".join(f"WARNING: {w}" for w in warn) + "\n\n" if warn else "") +
                "The export is checked against the stock file's exact values, rebalanced, rebuilt and "
                "re-decrypted before it's kept. Flash it on the bench PCM first (docs/pcm-flash-guide.md) and run "
                "preflight.py before every flash.")
        if QMessageBox.warning(self, "Export patched RWD", text, QMessageBox.Ok | QMessageBox.Cancel) != QMessageBox.Ok:
            return
        default = s.path.parent / f"{s.version}-edited.RWD"
        out, _ = QFileDialog.getSaveFileName(self, "Patched RWD", str(default), "Honda RWD (*.RWD)")
        if not out:
            return
        try:
            report = s.export(out)
        except (OSError, ValueError, RuntimeError) as e:
            QMessageBox.critical(self, "Export refused", str(e))
            return
        self.win.flash_tab.rwd.setText(out)
        self.win.on_log("\n".join(report))
        QMessageBox.information(self, "Export", report[-2] + "\n" + report[-1])

    # ---- edits ----
    def undo(self):
        if self.session and self.session.undo():
            self.refresh_all()

    def redo(self):
        if self.session and self.session.redo():
            self.refresh_all()

    def revert_all(self):
        if self.session:
            self.session.revert_all()
            self.refresh_all()

    def edited(self, item: QTableWidgetItem):
        if self._filling or not self.session:
            return
        cell = item.data(Qt.UserRole)
        if cell is None:
            return
        try:
            self.session.set(self._idx(), *cell, float(item.text()))
        except ValueError as e:
            QMessageBox.warning(self, "Edit refused", str(e))
        self.refresh_all()

    # ---- display ----
    def _idx(self):
        it = self.tree.currentItem()
        return it.data(0, Qt.UserRole) if it else None

    def refresh_all(self):
        s = self.session
        if s:
            relocated = "" if s.version in calib.BASE_IDS else (
                f", tables located via {s.ref_path.name}" if s.ref_path else ", no reference RWD: choose one")
            n = sum(1 for e, _ in s.entries if e)
            self.file.setText(f"{s.path.name}: stock {s.version}{relocated}. {n} of {len(s.entries)} tables found.")
            for i, it in enumerate(self.items):
                e, why = s.entries[i]
                it.setForeground(0, QBrush(QColor("black" if e else "gray")))
                it.setToolTip(0, why or f"0x{e.addr:X} in this version")
            self.changes.clear()
            for c in s.changes():
                QTreeWidgetItem(self.changes, [c.table, c.cell, fmt(c.stock), fmt(c.new), c.unit])
            self.warn.setText("\n".join(s.warnings()))
        self.show_current()

    def show_current(self, *_):
        idx = self._idx()
        if idx is None:
            return
        e = calib.CATALOG[idx]
        s = self.session
        if not s:
            self.title.setText(f"<b>{e.name}</b><br>{e.note}<br><i>Open an RWD to see the values.</i>")
            self.table.clear()
            self._draw(None)
            return
        try:
            t, st = s.table(idx), s.stock_table(idx)
        except ValueError as err:
            self.title.setText(f"<b>{e.name}</b><br>Not available in {s.version}: {err}")
            self.table.clear()
            self._draw(None)
            return
        raw = self.raw.isChecked()
        zu = "raw" if raw else calib.unit(e.z)
        axes = {"1d": f"top row: {calib.unit(e.x)}", "2d": f"top row: {calib.unit(e.x)}, left column: "
                f"{calib.unit(e.y)}", "words": ""}[e.kind]
        self.title.setText(f"<b>{e.name}</b> &nbsp; values in {zu}. {axes} "
                           f"{'' if raw else '(double-click a cell to edit; axes too)'}<br>{e.note}")
        rows = t.raw if raw else t.z
        stock_rows = st.raw if raw else st.z
        cells = []          # (row, col, text, (axis, r, c) or None, stock text or None)
        if e.kind == "words":
            for k, lab in enumerate(t.x_labels):
                cells.append((k, 0, lab, None, None))
                cells.append((k, 1, rows[0][k], ("z", 0, k), stock_rows[0][k]))
            shape = (len(t.x_labels), 2)
        else:
            xs = t.x
            for c, v in enumerate(xs):
                cells.append((0, c + 1, v, ("x", 0, c), st.x[c]))
            if e.kind == "1d":
                cells.append((0, 0, calib.unit(e.x), None, None))
                cells.append((1, 0, zu, None, None))
                for c, v in enumerate(rows[0]):
                    cells.append((1, c + 1, v, ("z", 0, c), stock_rows[0][c]))
                shape = (2, len(xs) + 1)
            else:
                cells.append((0, 0, f"{calib.unit(e.y)} \\ {calib.unit(e.x)}", None, None))
                for r, v in enumerate(t.y):
                    cells.append((r + 1, 0, v, ("y", r, 0), st.y[r]))
                for r, row in enumerate(rows):
                    for c, v in enumerate(row):
                        cells.append((r + 1, c + 1, v, ("z", r, c), stock_rows[r][c]))
                shape = (len(rows) + 1, len(xs) + 1)
        flat = [v for r in rows for v in r]
        lo, hi = min(flat), max(flat)
        self._filling = True
        self.table.clear()
        self.table.setRowCount(shape[0])
        self.table.setColumnCount(shape[1])
        self.table.horizontalHeader().hide()
        self.table.verticalHeader().hide()
        for r, c, v, cell, stock in cells:
            item = QTableWidgetItem(fmt(v))
            item.setTextAlignment(Qt.AlignRight | Qt.AlignVCenter)
            if cell is None or raw:
                item.setFlags(item.flags() & ~Qt.ItemIsEditable)
            item.setData(Qt.UserRole, None if raw else cell)
            if cell is None:
                item.setBackground(QBrush(QColor("#eeeeee")))
            elif stock is not None and stock != v:
                item.setBackground(QBrush(QColor("#ffb74d")))
                item.setToolTip(f"stock: {fmt(stock)}")
                f = item.font(); f.setBold(True); item.setFont(f)
            elif cell[0] != "z":
                item.setBackground(QBrush(QColor("#e3f2fd")))
            elif hi > lo and e.kind != "words":
                k = (v - lo) / (hi - lo)
                item.setBackground(QBrush(QColor.fromHsvF(0.6 - 0.6 * k, 0.35, 1.0)))
            self.table.setItem(r, c, item)
        self.table.resizeColumnsToContents()
        self._filling = False
        words = e.kind == "words"
        self._draw(plot.Data(e.name, e.kind, t.x_labels if words else t.x, t.y, rows,
                             st.x_labels if words else st.x, st.y, stock_rows,
                             "" if words else calib.unit(e.x), calib.unit(e.y) if e.kind == "2d" else "", zu))

    # ---- chart ----
    def _view_changed(self, view: str):
        self.settings.setValue("chart_view", view)
        self._draw(self._plot)

    def _draw(self, d: "plot.Data | None"):
        self._plot = d
        if d is None:
            self.fig.clear()
        else:
            allowed = plot.views(d.kind)
            for i in range(self.view.count()):          # 3D only for 2D tables
                self.view.model().item(i).setEnabled(self.view.itemText(i) in allowed)
            plot.draw(self.fig, d, self.view.currentText())
        self.canvas.draw_idle()


# ---------------------------------------------------------------- flash and recover (hand-off to HondaReflashTool)

class FlashTab(QWidget):
    """Preflight checks, then HondaReflashTool does the write. We never unlock or program the PCM ourselves."""

    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.win = win
        self.settings = QSettings("open-sight", "insight-live")
        self.hrt = QLineEdit(self.settings.value("hrt_exe", ""))
        self.backups = QLineEdit(self.settings.value("backups", ""))
        self.rwd = QLineEdit()
        self.cal_id = QLineEdit(self.settings.value("pcm_cal_id", ""))
        self.cal_id.setPlaceholderText("37805-RBJ-xxxx (Read from PCM, or from your backup's file name)")
        self.volts = QLineEdit()
        self.volts.setPlaceholderText("read from PCM, or measured with a meter")
        form = QFormLayout()
        for label, edit, pick in (("HondaReflashTool", self.hrt, self._pick_hrt),
                                  ("Backups folder", self.backups, self._pick_backups),
                                  ("File to flash", self.rwd, self._pick_rwd)):
            row = QHBoxLayout()
            row.addWidget(edit, 1)
            b = QPushButton("Browse...")
            b.clicked.connect(pick)
            row.addWidget(b)
            form.addRow(label, row)
        row = QHBoxLayout()
        row.addWidget(self.cal_id, 1)
        row.addWidget(QLabel("Supply V"))
        row.addWidget(self.volts)
        read = QPushButton("Read from PCM")
        read.clicked.connect(self.read_pcm)
        row.addWidget(read)
        form.addRow("PCM calibration ID", row)
        self.flash_btn = QPushButton("Flash...")
        self.flash_btn.clicked.connect(lambda: self.start("flash"))
        self.recover_btn = QPushButton("Recover (re-flash stock backup)...")
        self.recover_btn.clicked.connect(lambda: self.start("recover"))
        btns = QHBoxLayout()
        btns.addWidget(self.flash_btn)
        btns.addWidget(self.recover_btn)
        btns.addStretch()
        self.status = QLabel("PCM only (HondaReflashTool can't address the CVT or MCM). "
                             "Bench PCM first: docs/pcm-flash-guide.md.")
        self.table = QTableWidget(0, 3)
        self.table.setHorizontalHeaderLabels(["Check", "Result", "Detail"])
        self.table.horizontalHeader().setSectionResizeMode(QHeaderView.ResizeToContents)
        self.table.horizontalHeader().setSectionResizeMode(2, QHeaderView.Stretch)
        self.table.verticalHeader().hide()
        self.steps = QPlainTextEdit(readOnly=True)
        lay = QVBoxLayout(self)
        lay.addLayout(form)
        lay.addLayout(btns)
        lay.addWidget(self.status)
        lay.addWidget(self.table, 1)
        lay.addWidget(QLabel("In HondaReflashTool"))
        lay.addWidget(self.steps, 1)
        self.busy = False

    def _pick_hrt(self):
        f, _ = QFileDialog.getOpenFileName(self, "HondaReflashTool", self.hrt.text(), f"HRT ({flasher.HRT_EXE});;*.exe")
        if f:
            self.hrt.setText(f)

    def _pick_backups(self):
        d = QFileDialog.getExistingDirectory(self, "Backups made by pcm_diag.py backup", self.backups.text())
        if d:
            self.backups.setText(d)

    def _pick_rwd(self):
        f, _ = QFileDialog.getOpenFileName(self, "RWD to flash", self.rwd.text(), "Honda RWD (*.RWD *.rwd *.gz)")
        if f:
            self.rwd.setText(f)

    def read_pcm(self):
        if self.busy or not self.win.link:
            self.status.setText("Connect the board in diag mode, or type the ID and a meter reading.")
            return
        if self.win.mode != "diag" or self.win.pid_poller:
            self.status.setText("Switch the board to diag mode and stop CSV PID polling first.")
            return
        self.busy = True
        link = self.win.link

        def job():
            link.set_interest("diag", diag.DIAG_RX_IDS)
            return flasher.read_pcm(diag.IsoTp(link))

        self.win.run_async(job, self._got_pcm)

    def _got_pcm(self, r):
        self.busy = False
        if isinstance(r, Exception):
            self.status.setText(f"Read from PCM: {r}")
            return
        cal_id, volts = r
        self.cal_id.setText(cal_id)
        self.settings.setValue("pcm_cal_id", cal_id)
        if volts is not None:
            self.volts.setText(f"{volts:.2f}")
        self.status.setText(f"PCM reports {cal_id}" + (f", {volts:.2f} V" if volts is not None else ""))

    def start(self, action: str):
        if self.busy:
            return
        try:
            volts = float(self.volts.text()) if self.volts.text().strip() else None
        except ValueError:
            self.status.setText("Supply V must be a number.")
            return
        backups, cal_id = Path(self.backups.text()), self.cal_id.text().strip()
        for k, v in (("hrt_exe", self.hrt.text()), ("backups", self.backups.text()), ("pcm_cal_id", cal_id)):
            self.settings.setValue(k, v)
        if action == "flash" and not self.rwd.text():
            self.status.setText("Pick the file to flash (the Calibration editor's export fills it in).")
            return
        self.busy = True
        self.status.setText("Running preflight checks...")
        if action == "flash":
            fn = lambda: flasher.plan_flash(Path(self.rwd.text()), backups, cal_id, volts)  # noqa: E731
        else:
            fn = lambda: flasher.plan_recover(backups, cal_id, volts)  # noqa: E731
        self.win.run_async(fn, self._planned)

    def _planned(self, plan):
        self.busy = False
        if isinstance(plan, Exception):
            self.status.setText(f"Preflight: {plan}")
            return
        self.table.setRowCount(len(plan.checks))
        for r, c in enumerate(plan.checks):
            for col, text in enumerate((c.name, "PASS" if c.ok else "FAIL", c.detail)):
                it = table_item(text)
                if col == 1:
                    it.setForeground(QBrush(QColor("#2e7d32" if c.ok else "#c62828")))
                self.table.setItem(r, col, it)
        if not plan.go:
            self.status.setText("NO-GO: fix the FAIL lines. Nothing was started.")
            return
        what = "RECOVER with the stock backup" if plan.action == "recover" else "FLASH"
        steps = "\n".join(f"{i}. {s}" for i, s in enumerate(plan.steps, 1))
        if QMessageBox.warning(self, what, f"All preflight checks pass.\n\nFile: {plan.rwd}\n\n"
                               f"Insight Live will disconnect from the board, put the file path on the clipboard "
                               f"and start HondaReflashTool. Then in HondaReflashTool:\n\n{steps}",
                               QMessageBox.Ok | QMessageBox.Cancel) != QMessageBox.Ok:
            self.status.setText("Cancelled.")
            return
        if self.win.link:
            self.win.toggle_connection()          # nothing of ours talks on the bus during the write
        QApplication.clipboard().setText(str(plan.rwd))
        self.steps.setPlainText(f"File (on the clipboard): {plan.rwd}\n\n{steps}")
        try:
            flasher.launch_hrt(self.hrt.text())
            self.status.setText("HondaReflashTool started. Follow the steps below.")
        except OSError as e:
            self.status.setText(f"Couldn't start HondaReflashTool ({e}). Start it yourself; the path is on "
                                f"the clipboard.")
        self.win.on_log(f"{plan.action}: preflight GO for {plan.rwd}; handed to HondaReflashTool")


# ---------------------------------------------------------------- board mode and overrides

class OverridesTab(QWidget):
    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.win = win
        # mode
        mode_box = QGroupBox("Board mode (kept by the board across resets)")
        ml = QVBoxLayout(mode_box)
        self.mode_group = QButtonGroup(self)
        for m in ("tap", "diag", "inline"):
            rb = QRadioButton(f"{m}: {MODE_HELP[m]}")
            rb.setProperty("mode", m)
            self.mode_group.addButton(rb)
            ml.addWidget(rb)
        apply_mode = QPushButton("Apply mode")
        apply_mode.clicked.connect(lambda: self.set_mode(self.mode_group.checkedButton().property("mode")
                                                         if self.mode_group.checkedButton() else None))
        ml.addWidget(apply_mode)

        # overrides
        ob = QGroupBox("Overrides (inline mode only; always off after a reset)")
        form = QFormLayout(ob)
        self.master = QCheckBox("Overrides on (master switch)")
        form.addRow(self.master)

        def pct(lo=0.0, hi=100.0, step=0.5):
            s = QDoubleSpinBox(minimum=lo, maximum=hi, singleStep=step, decimals=2, maximumWidth=110)
            s.valueChanged.connect(self.preview)
            return s

        self.soc_on = QCheckBox("SOC remap, bottom of the range only: 0x231 and 0x307 B2B3, MCM to PCM. Above the "
                                "knee the real SOC passes through, so the PCM's charge stop and regen cut-off stay stock")
        self.soc = [pct(0, 75), pct(0, 75), pct(0, 75), pct(0, 10, 0.1)]
        srow = QHBoxLayout()
        for lab, w in zip(("real", "reported as", "knee (identity above)", "slew %/s"), self.soc):
            srow.addWidget(QLabel(lab))
            srow.addWidget(w)
        srow.addStretch()
        self.soc_preview = QLabel()
        form.addRow(self.soc_on)
        form.addRow("  SOC %", srow)
        form.addRow("", self.soc_preview)

        self.lim_on = QCheckBox("Limit rewrite: 0x141 max/min available torque, MCM to PCM (actual torque untouched)")
        self.lim_max = QDoubleSpinBox(minimum=0, maximum=100, decimals=2, singleStep=1, maximumWidth=110)
        self.lim_min = QDoubleSpinBox(minimum=-100, maximum=0, decimals=2, singleStep=1, maximumWidth=110)
        lrow = QHBoxLayout()
        lrow.addWidget(QLabel("max Nm"))
        lrow.addWidget(self.lim_max)
        lrow.addWidget(QLabel("min Nm"))
        lrow.addWidget(self.lim_min)
        lrow.addStretch()
        form.addRow(self.lim_on)
        form.addRow("  Limits", lrow)

        self.req_on = QCheckBox("Torque rewrite: 0x115 assist request x gain, PCM to MCM, drive mode only, "
                                "capped at the MCM's own 0x141 max")
        self.req_gain = QDoubleSpinBox(minimum=1.0, maximum=1.30, decimals=2, singleStep=0.01, maximumWidth=110)
        form.addRow(self.req_on)
        form.addRow("  Gain", self.req_gain)

        btns = QHBoxLayout()
        read = QPushButton("Read from board")
        read.clicked.connect(self.read)
        write = QPushButton("Write to board")
        write.clicked.connect(self.write)
        btns.addWidget(read)
        btns.addWidget(write)
        btns.addStretch()
        form.addRow(btns)
        self.readback = QLabel()
        self.readback.setTextInteractionFlags(Qt.TextSelectableByMouse)
        form.addRow("Board has", self.readback)

        lay = QVBoxLayout(self)
        lay.addWidget(mode_box)
        lay.addWidget(ob)
        lay.addStretch()
        self.load(Overrides())

    def load(self, o: Overrides):
        self.master.setChecked(o.on)
        self.soc_on.setChecked(o.soc_on)
        self.board_evc = o                       # the slider's fields belong to the EV cruise tab
        for w, v in zip(self.soc, (o.soc_in_lo, o.soc_out_lo, o.soc_knee, o.soc_slew)):
            w.setValue(v / 100)
        self.lim_on.setChecked(o.lim_on)
        self.lim_max.setValue(o.lim_max * 0.02)
        self.lim_min.setValue(o.lim_min * 0.02)
        self.req_on.setChecked(o.req_on)
        self.req_gain.setValue(o.req_gain / 256)
        self.preview()

    def current(self) -> Overrides:
        b = getattr(self, "board_evc", Overrides())
        return Overrides(self.master.isChecked(), self.soc_on.isChecked(),
                         *(round(w.value() * 100) for w in self.soc), self.lim_on.isChecked(),
                         round(self.lim_max.value() / 0.02), round(self.lim_min.value() / 0.02),
                         self.req_on.isChecked(), round(self.req_gain.value() * 256),
                         b.evc_on, b.evc_target, b.evc_cap, b.evc_soc_floor)

    def preview(self):
        o = self.current()
        pts = ", ".join(f"{r} % -> {o.map_soc(r * 100) / 100:g} %" for r in (20, 25, 30, 45, 60, 72, 85))
        self.soc_preview.setText(f"real -> reported: {pts}")

    def show_board(self, o: Overrides):
        self.board_evc = o
        self.readback.setText(o.command().replace("ovr ", ""))
        self.win.set_override_banner(o.on and self.win.mode == "inline")

    def read(self):
        if not self.win.link:
            return
        try:
            o = Overrides.parse(self.win.link.command("ovr"))
        except BoardError as e:
            QMessageBox.warning(self, "Overrides", str(e))
            return
        self.load(o)
        self.show_board(o)

    def write(self):
        if not self.win.link:
            return
        o = self.current()
        if o.check():
            QMessageBox.warning(self, "Overrides", o.check())
            return
        if o.on and self.win.mode != "inline":
            QMessageBox.information(self, "Overrides", "Saved on the board, but nothing is rewritten until the "
                                    "board is in inline mode.")
        try:
            self.show_board(Overrides.parse(self.win.link.command(o.command(("on", "soc", "lim", "req")))))
        except BoardError as e:
            QMessageBox.warning(self, "Overrides", str(e))

    def set_mode(self, m: str | None):
        if not m or not self.win.link:
            return
        if m == "inline" or self.win.mode == "inline":
            text = (MODE_HELP["inline"] + "\n\nOnly switch to inline with the IMA-CAN cut in place (or on the bench). "
                    "Leaving inline stops forwarding: with the cut still in place the PCM loses the MCM until the "
                    "wiring is restored." if m == "inline" else
                    "Leaving inline stops forwarding between the PCM and the MCM. Do this only after the IMA-CAN "
                    "wiring is joined again (bypass plug fitted), or with the key off.")
            if QMessageBox.warning(self, f"Switch to {m}", text, QMessageBox.Ok | QMessageBox.Cancel) != QMessageBox.Ok:
                self.sync_mode()
                return
        try:
            self.win.link.command(f"mode {m}")
        except BoardError as e:
            QMessageBox.warning(self, "Board mode", f"{e}\n\n(Inline needs bus 1's crystal confirmed: run once "
                                "in tap mode with IMA-CAN connected, so the board can find and store it.)")
        self.win.refresh_mode()

    def sync_mode(self):
        for b in self.mode_group.buttons():
            b.setChecked(b.property("mode") == self.win.mode)


# ---------------------------------------------------------------- main window

class MainWindow(QMainWindow):
    def __init__(self, sim: bool = False, rwd: str | None = None, obd: str | None = None):
        super().__init__()
        self.setWindowTitle("Insight Live")
        self.resize(1250, 800)
        self.link: Link | None = None
        self.mode = "tap"
        self.decoder = Decoder()
        self.frames: queue.SimpleQueue[Frame] = queue.SimpleQueue()
        self.bridge = Bridge()
        self.bridge.done.connect(lambda cb, r: cb(r))
        self.sim_server = None
        self.pid_poller: datalog.PidPoller | None = None

        # connection bar
        self.transport = QComboBox()
        self.transport.addItems(["Wi-Fi", "USB", "OBD adapter", "Simulator"])
        self.host = QLineEdit(DEFAULT_HOST)
        self.adapter = QComboBox(editable=True)
        self.adapter.addItems(["j2534", "slcan:/dev/ttyACM0", "socketcan:can0", "gs_usb"])
        self.adapter.setToolTip("OBD adapter: j2534 = Tactrix OpenPort 2.0 (Linux: dschultzca/j2534 library), "
                                "slcan:<port> = CANable, socketcan:<if>, gs_usb")
        self.adapter.setCurrentText(QSettings("open-sight", "insight-live").value("adapter", "j2534"))
        self.port = QComboBox(editable=True)
        self.refresh_ports()
        self.refresh_btn = QPushButton("Refresh ports")
        self.refresh_btn.clicked.connect(self.refresh_ports)
        self.connect_btn = QPushButton("Connect")
        self.connect_btn.clicked.connect(self.toggle_connection)
        self.status = QLabel("Not connected")
        self.off_btn = QPushButton("OVERRIDES OFF  (F12)")
        self.off_btn.setStyleSheet("background:#c62828;color:white;font-weight:bold;padding:6px 14px")
        self.off_btn.clicked.connect(self.instant_off)
        QShortcut(QKeySequence("F12"), self, activated=self.instant_off)
        bar = QHBoxLayout()
        for w in (QLabel("Connect via"), self.transport, QLabel("Host"), self.host, QLabel("Logger USB port"),
                  self.port, self.refresh_btn, QLabel("Adapter"), self.adapter, self.connect_btn):
            bar.addWidget(w)
        bar.addWidget(self.status, 1)
        bar.addWidget(self.off_btn)
        self.banner = QLabel("OVERRIDES ACTIVE: the board is rewriting frames. F12 or the red button turns them off.")
        self.banner.setStyleSheet("background:#ff9800;color:black;font-weight:bold;padding:4px")
        self.banner.hide()

        self.tabs = QTabWidget()
        self.live_tab = LiveTab(self)
        self.gauges_tab = GaugesTab(self)
        self.diag_tab = DiagTab(self)
        self.cal_tab = CalTab(self)
        self.overrides_tab = OverridesTab(self)
        self.flash_tab = FlashTab(self)
        self.evc_tab = EvCruiseTab(self)
        self.battery_tab = BatteryTab(self)
        self.checklist_tab = ChecklistTab(self)
        self.log = QPlainTextEdit(readOnly=True, maximumBlockCount=2000)
        self.tabs.addTab(self.live_tab, "Live data")
        self.tabs.addTab(self.gauges_tab, "Gauges")
        self.tabs.addTab(self.diag_tab, "Diagnostics")
        self.tabs.addTab(self.cal_tab, "Calibration editor")
        self.tabs.addTab(self.flash_tab, "Flash and recover")
        self.tabs.addTab(self.overrides_tab, "Mode and overrides")
        self.tabs.addTab(self.evc_tab, "EV cruise")
        self.tabs.addTab(self.battery_tab, "Battery")
        self.tabs.addTab(self.checklist_tab, "Test checklists")
        self.tabs.addTab(self.log, "Board log")

        root = QWidget()
        lay = QVBoxLayout(root)
        lay.addLayout(bar)
        lay.addWidget(self.banner)
        lay.addWidget(self.tabs)
        self.setCentralWidget(root)

        QTimer(self, interval=50, timeout=self.drain).start()
        QTimer(self, interval=250, timeout=self.live_tab.refresh).start()
        QTimer(self, interval=100, timeout=self.gauges_tab.refresh).start()
        QTimer(self, interval=1000, timeout=self.poll_stats).start()
        QTimer(self, interval=250, timeout=self.battery_tab.refresh).start()
        QTimer(self, interval=HB_MS, timeout=self.keepalive).start()
        self._stat_busy = False
        self._hb_busy = False

        if sim:
            self.transport.setCurrentText("Simulator")
            self.toggle_connection()
        elif obd:
            self.transport.setCurrentText("OBD adapter")
            self.adapter.setCurrentText(obd)
            self.toggle_connection()
        if rwd:
            self.cal_tab.open(rwd)

    # -- helpers --
    def run_async(self, fn, cb):
        def work():
            try:
                r = fn()
            except Exception as e:   # shown to the user, never raised into Qt
                r = e
            self.bridge.done.emit(cb, r)
        threading.Thread(target=work, daemon=True).start()

    def refresh_ports(self):
        try:
            ports = serial_ports()
        except ImportError:
            return
        self.port.clear()
        for device, label in ports:
            self.port.addItem(label, device)

    def serial_port(self) -> str:
        """The picked port's device name, or whatever was typed."""
        text = self.port.currentText().strip()
        i = self.port.findText(text)
        return self.port.itemData(i) if i >= 0 and self.port.itemData(i) else text

    # -- connection --
    def toggle_connection(self):
        if self.link:
            self.link.close()
            self.link = None
            self.connect_btn.setText("Connect")
            self.status.setText("Not connected")
            self.set_override_banner(False)
            return
        kind = self.transport.currentText()
        link = None
        try:
            if kind == "Simulator":
                if not self.sim_server:
                    from .sim import serve
                    self.sim_server, _ = serve(port=0)
                host, port = self.sim_server.server_address
                link = Link.tcp(host, port, on_frame=self.frames.put, on_log=self.on_log)
            elif kind == "USB":
                link = Link.serial(self.serial_port(), on_frame=self.frames.put, on_log=self.on_log)
            elif kind == "OBD adapter":
                from .obd import CanLink
                spec = self.adapter.currentText().strip()
                link = CanLink.open(spec, on_frame=self.frames.put, on_log=self.on_log)
                QSettings("open-sight", "insight-live").setValue("adapter", spec)
            else:
                link = Link.tcp(self.host.text().strip(), on_frame=self.frames.put, on_log=self.on_log)
            hello = link.command("hello")
        except (OSError, BoardError) as e:
            if link:
                link.close()     # or the port stays held, and a second try shares the board's replies with this one
            QMessageBox.warning(self, "Connect", f"Could not connect: {e}\n\nWi-Fi: join InsightCAN, "
                                "host 192.168.4.1. USB: pick the logger's port (a CP2102 or CH340). \"No reply\" on "
                                "the right port means the board has the first logger firmware (30 Nov 2026), which "
                                "has no USB control: flash the current one (tools/insight-can-logger). "
                                "OBD adapter: see docs/linux-obd.md.")
            return
        self.link = link
        self.connect_btn.setText("Disconnect")
        self.on_log(hello)
        self.refresh_mode()
        self.overrides_tab.read()

    def refresh_mode(self):
        if not self.link:
            return
        try:
            self.mode = self.link.command("mode").split("=")[1]
        except (BoardError, IndexError):
            return
        self.decoder.mode = self.mode
        self.decoder.values.clear()
        self.overrides_tab.sync_mode()
        self.link.set_interest("live", self.decoder.ids())
        self.diag_tab.to_diag.setVisible(self.mode != "diag")
        if self.mode != "inline":
            self.set_override_banner(False)

    def drain(self):
        for _ in range(5000):
            try:
                f = self.frames.get_nowait()
            except queue.Empty:
                break
            self.decoder.feed(f)
        if self.link and self.link.closed:
            self.toggle_connection()
            self.status.setText("Connection lost")

    def poll_stats(self):
        if not self.link or self._stat_busy:
            return
        self._stat_busy = True
        link = self.link

        def show(r):
            self._stat_busy = False
            if isinstance(r, Exception):
                self.status.setText(f"Board: {r}")
                return
            kv = dict(p.split("=") for p in r.split()[2:])
            self.status.setText(f"Mode {kv.get('mode')} | bus 0 {'up' if kv.get('up0') == '1' else 'DOWN'}, "
                                f"bus 1 {'up' if kv.get('up1') == '1' else 'DOWN'} | frames {kv.get('rx0')}/"
                                f"{kv.get('rx1')} | rewritten {kv.get('rw')} | dropped {kv.get('drop')}")
            if kv.get("mode") and kv["mode"] != self.mode:
                self.refresh_mode()
            self.set_override_banner(kv.get("ovr") == "1" and kv.get("mode") == "inline")
        self.run_async(lambda: link.command("stat"), show)

    def keepalive(self):
        """Every 200 ms: the board's link watchdog needs this while any override or the slider is on (1.5 s
        silence = all off, 0.5 s = slider ramps out). Also carries slider changes and reads its status."""
        if not self.link or self._hb_busy:
            return
        self._hb_busy = True
        link, pending = self.link, self.evc_tab.pending_command()

        def work():
            if pending:
                link.command(pending)
            return link.command("hb")

        def done(r):
            self._hb_busy = False
            self.evc_tab.show_status(r)
        self.run_async(work, done)

    def on_log(self, line: str):
        # called from the link thread: hand it to the GUI thread
        self.bridge.done.emit(self.log.appendPlainText, line)

    # -- overrides --
    def instant_off(self):
        if not self.link:
            return
        try:
            o = Overrides.parse(self.link.command("off", timeout=1.0))
        except BoardError as e:
            QMessageBox.critical(self, "Overrides off", f"The board did not confirm: {e}\nUnplug the board's "
                                 "power to stop it (refit the IMA-CAN bypass first if wired inline).")
            return
        self.overrides_tab.master.setChecked(False)
        self.overrides_tab.show_board(o)
        self.evc_tab.disarmed_locally()

    def set_override_banner(self, on: bool):
        self.banner.setVisible(on)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Insight Live: GUI for the Insight CAN logger board")
    ap.add_argument("--sim", action="store_true", help="connect to a built-in simulated board")
    ap.add_argument("--rwd", help="open this stock PCM RWD in the calibration editor")
    ap.add_argument("--obd", metavar="ADAPTER", help="connect straight to an OBD adapter: j2534, "
                    "slcan:/dev/ttyACM0, socketcan:can0, gs_usb")
    a = ap.parse_args(argv)
    app = QApplication(sys.argv[:1])
    w = MainWindow(sim=a.sim, rwd=a.rwd, obd=a.obd)
    w.show()
    return app.exec()


if __name__ == "__main__":
    sys.exit(main())
