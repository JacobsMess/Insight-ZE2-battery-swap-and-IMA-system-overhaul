"""Tabs added for the EV cruise slider, the battery panel, the test checklists, and the DID scan box.

Board-side logic lives in the firmware (rewrite.c) and its Python copy (overrides.py); these widgets only send
settings, the 200 ms keep-alive (MainWindow.keepalive) and show what the board reports.
"""
from __future__ import annotations

import csv
import time
from pathlib import Path
from typing import TYPE_CHECKING

from PySide6.QtCore import Qt, QTimer
from PySide6.QtGui import QBrush, QColor, QKeySequence, QShortcut
from PySide6.QtWidgets import (QCheckBox, QComboBox, QDoubleSpinBox, QFileDialog, QFormLayout, QGroupBox,
                               QHBoxLayout, QHeaderView, QLabel, QLineEdit, QListWidget, QListWidgetItem,
                               QMessageBox, QPlainTextEdit, QPushButton, QSlider, QTableWidget, QTableWidgetItem,
                               QVBoxLayout, QWidget)

from . import battery, checklists, diag
from .link import BoardError
from .overrides import WHY_TEXT, Overrides

if TYPE_CHECKING:
    from .app import MainWindow

NM = 0.02   # 0x115 units


# ---------------------------------------------------------------- EV cruise slider

class EvCruiseTab(QWidget):
    SAFETY = ("EV cruise slider: the board replaces the PCM's 0x115 torque request with the slider's, only while "
              "the PCM is already coasting with every cylinder idle (which also means above its 22-25 km/h floor), "
              "in D, foot off, brake released, battery allowance > 2 kW and SOC above your floor.\n\n"
              "It passes the PCM's request straight back on the brake (opto on GPIO33), the accelerator, any fault "
              "flag or missing frame, and F12. It ramps out over 0.3 s if the PCM is about to refuel, you disarm, "
              "or this window stops talking to the board for 0.5 s.\n\nArming switches the overrides master on, so any rule ticked "
              "on the Mode and overrides tab becomes active too.\n\nNeeds: inline mode (IMA-CAN cut, bypass plug "
              "to hand) and the brake opto wired. Start with a 10 Nm cap. Arm?")

    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.win = win
        self.armed = False
        self._sent: tuple | None = None
        self._confirmed = False
        self.cap = QDoubleSpinBox(minimum=2, maximum=100, value=10, decimals=1, singleStep=2, suffix=" Nm")
        self.floor = QDoubleSpinBox(minimum=0, maximum=100, value=30, decimals=1, singleStep=1, suffix=" %")
        self.cap.valueChanged.connect(self._cap_changed)
        self.slider = QSlider(Qt.Horizontal, minimum=0, maximum=100, pageStep=10)
        self.slider.setEnabled(False)
        self.slider.valueChanged.connect(lambda v: self.target_lbl.setText(f"{self._target_nm():.1f} Nm"))
        self.target_lbl = QLabel("0.0 Nm")
        self.arm_btn = QPushButton("ARM")
        self.arm_btn.clicked.connect(self.arm)
        self.cancel_btn = QPushButton("CANCEL  (Esc)")
        self.cancel_btn.setStyleSheet("background:#c62828;color:white;font-weight:bold;padding:10px 24px")
        self.cancel_btn.clicked.connect(self.cancel)
        QShortcut(QKeySequence(Qt.Key_Escape), self, activated=self.cancel)
        zero = QPushButton("Slider to 0")
        zero.clicked.connect(lambda: self.slider.setValue(0))

        self.state = QLabel("Not connected")
        self.state.setStyleSheet("font-size:20pt;font-weight:bold;padding:8px")
        self.detail = QLabel()
        self.detail.setWordWrap(True)
        self.out = QLabel()
        self.out.setStyleSheet("font-size:16pt")
        self.brake = QLabel()

        form = QFormLayout()
        form.addRow("Torque cap", self.cap)
        form.addRow("SOC floor", self.floor)
        srow = QHBoxLayout()
        srow.addWidget(self.slider, 1)
        srow.addWidget(self.target_lbl)
        srow.addWidget(zero)
        brow = QHBoxLayout()
        brow.addWidget(self.arm_btn)
        brow.addWidget(self.cancel_btn)
        brow.addStretch()
        lay = QVBoxLayout(self)
        lay.addLayout(form)
        lay.addWidget(QLabel("Slider (drive torque while coasting)"))
        lay.addLayout(srow)
        lay.addLayout(brow)
        lay.addWidget(self.state)
        lay.addWidget(self.out)
        lay.addWidget(self.brake)
        lay.addWidget(self.detail)
        note = QLabel("Brake input: PC817 opto, LED from the brake switch's normally-closed cruise-cancel contact "
                      "(12 V with the pedal up) through 2.2 kΩ, transistor pulling GPIO33 to GND. Unwired reads as "
                      "braking, so the slider can't engage without it. See analysis/firmware-j-series/"
                      "ev-cruise-slider.md and the 'EV cruise slider' checklist.")
        note.setWordWrap(True)
        note.setStyleSheet("color:#555")
        lay.addWidget(note)
        lay.addStretch()

    def _target_nm(self) -> float:
        return self.slider.value() / 100 * self.cap.value()

    def _cap_changed(self):
        self.slider.setValue(min(self.slider.value(), 100))
        self.target_lbl.setText(f"{self._target_nm():.1f} Nm")

    def desired(self) -> Overrides:
        return Overrides(on=True, evc_on=self.armed, evc_target=round(self._target_nm() / NM) if self.armed else 0,
                         evc_cap=round(self.cap.value() / NM), evc_soc_floor=round(self.floor.value() * 100))

    def pending_command(self) -> str | None:
        """Called by the keep-alive: the ovr command to send first, if the slider settings changed."""
        d = self.desired()
        key = (d.evc_on, d.evc_target, d.evc_cap, d.evc_soc_floor)
        if key == self._sent:
            return None
        self._sent = key
        return d.command(("on", "evc") if self.armed else ("evc",))

    def arm(self):
        w = self.win
        if not w.link:
            return
        if w.mode != "inline":
            QMessageBox.information(self, "EV cruise", "The slider needs the board in inline mode (Mode and overrides).")
            return
        if not self._confirmed and QMessageBox.warning(self, "Arm EV cruise slider", self.SAFETY,
                                                       QMessageBox.Ok | QMessageBox.Cancel) != QMessageBox.Ok:
            return
        self._confirmed = True
        self.slider.setValue(0)          # the board also insists on seeing zero first
        self.armed = True
        self.slider.setEnabled(True)
        self.win.on_log(f"EV cruise armed, cap {self.cap.value():g} Nm, SOC floor {self.floor.value():g} %")

    def cancel(self):
        self.slider.setValue(0)
        if not self.armed:
            return
        self.armed = False
        self.slider.setEnabled(False)
        if self.win.link:                 # send now, don't wait for the next keep-alive
            try:
                self.win.link.command(self.desired().command(("evc",)), timeout=1.0)
                self._sent = None
            except BoardError as e:
                self.win.on_log(f"EV cruise cancel: {e} (the keep-alive will retry; F12 turns everything off)")

    def disarmed_locally(self):
        """F12 or the board turned it off."""
        self.armed = False
        self.slider.setValue(0)
        self.slider.setEnabled(False)
        self._sent = None

    def show_status(self, r):
        if isinstance(r, Exception):
            self.state.setText("No answer from the board")
            self.state.setStyleSheet("font-size:20pt;font-weight:bold;padding:8px;background:#ffcdd2")
            self._sent = None           # resend settings once it answers
            return
        kv = dict(p.split("=", 1) for p in r.split()[2:] if "=" in p)
        st, why = kv.get("evc", "idle"), kv.get("why", "ok")
        if self.armed and kv.get("ovr") == "0":
            self.disarmed_locally()
            self.win.on_log("EV cruise: the board reports overrides off (F12, link watchdog or mode change)")
        colour = {"active": "#c8e6c9", "rampout": "#fff9c4"}.get(st, "#eeeeee")
        self.state.setText({"active": "DRIVING", "rampout": "RAMPING OUT"}.get(st, "ARMED, WAITING" if self.armed
                                                                               else "OFF"))
        self.state.setStyleSheet(f"font-size:20pt;font-weight:bold;padding:8px;background:{colour}")
        self.detail.setText(f"Board says: {WHY_TEXT.get(why, why)}")
        try:
            self.out.setText(f"Torque to the MCM: {int(kv.get('out', 0)) * NM:.1f} Nm")
        except ValueError:
            pass
        self.brake.setText("Brake input: " + ("BRAKING / not wired" if kv.get("brake") == "1" else "released"))


# ---------------------------------------------------------------- battery panel

class BatteryTab(QWidget):
    COLOURS = {battery.OK: "white", battery.NOTE: "#fff9c4", battery.WARN: "#ffcdd2", battery.MISSING: "#eeeeee"}

    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.win = win
        self.table = QTableWidget(0, 4)
        self.table.setHorizontalHeaderLabels(["Item", "Value", "Unit", "Note"])
        self.table.horizontalHeader().setSectionResizeMode(QHeaderView.ResizeToContents)
        self.table.horizontalHeader().setSectionResizeMode(3, QHeaderView.Stretch)
        self.table.verticalHeader().hide()
        lay = QVBoxLayout(self)
        hint = QLabel("BECM frames decoded with the contributed J550 map (analysis/becm-can-map). IMA-CAN on bus 1: "
                      "tap mode on the backprobe, or the MCM side in inline mode. Yellow = known-open meaning, "
                      "red = differs from every logged drive.")
        hint.setWordWrap(True)
        lay.addWidget(hint)
        lay.addWidget(self.table)

    def refresh(self):
        if not self.isVisible():
            return
        rows = battery.rows(self.win.decoder.values)
        self.table.setRowCount(len(rows))
        for i, r in enumerate(rows):
            for c, t in enumerate((r.item, r.value, r.unit, r.note)):
                it = self.table.item(i, c)
                if it is None:
                    it = QTableWidgetItem()
                    it.setFlags(it.flags() & ~Qt.ItemIsEditable)
                    self.table.setItem(i, c, it)
                it.setText(t)
                it.setBackground(QBrush(QColor(self.COLOURS[r.status])))


# ---------------------------------------------------------------- test checklists

class ChecklistTab(QWidget):
    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.win = win
        self.pick = QComboBox()
        for c in checklists.LISTS:
            self.pick.addItem(c.title, c.key)
        self.pick.currentIndexChanged.connect(self.show_list)
        self.why = QLabel()
        self.why.setWordWrap(True)
        self.steps = QListWidget()
        self.notes = QPlainTextEdit(placeholderText="Notes: times, what you saw, DTCs read afterwards")
        self.log_btn = QPushButton("Set up logging and start CSV log...")
        self.log_btn.clicked.connect(self.start_log)
        save = QPushButton("Save ticks and notes...")
        save.clicked.connect(self.save)
        row = QHBoxLayout()
        row.addWidget(self.log_btn)
        row.addWidget(save)
        row.addStretch()
        lay = QVBoxLayout(self)
        lay.addWidget(self.pick)
        lay.addWidget(self.why)
        lay.addWidget(self.steps, 2)
        lay.addLayout(row)
        lay.addWidget(self.notes, 1)
        self.show_list()

    def current(self) -> checklists.Checklist:
        return checklists.BY_KEY[self.pick.currentData()]

    def show_list(self, *_):
        c = self.current()
        log = (f"  Logging: {c.log.mode} mode, {c.log.rate_hz} Hz, signals '{c.log.filter[:60]}...'"
               if c.log else "  (no logging: bench flash steps)")
        self.why.setText(f"<b>Proves:</b> {c.why}.{log}")
        self.steps.clear()
        for s in c.steps:
            it = QListWidgetItem(s)
            it.setFlags(it.flags() | Qt.ItemIsUserCheckable)
            it.setCheckState(Qt.Unchecked)
            self.steps.addItem(it)
        self.log_btn.setEnabled(c.log is not None)

    def run(self) -> checklists.Run:
        c = self.current()
        ticks = [self.steps.item(i).checkState() == Qt.Checked for i in range(self.steps.count())]
        return checklists.Run(c.key, ticks, self.notes.toPlainText())

    def start_log(self):
        c, w = self.current(), self.win
        if not c.log:
            return
        if not w.link:
            QMessageBox.information(self, c.title, "Connect to the board first.")
            return
        if w.mode != c.log.mode:
            w.overrides_tab.set_mode(c.log.mode)        # asks before entering or leaving inline
            if w.mode != c.log.mode:
                return
        lt = w.live_tab
        lt.filter.setText(c.log.filter)
        i = lt.rate.findText(f"{c.log.rate_hz} Hz")
        if i >= 0:
            lt.rate.setCurrentIndex(i)
        lt.with_pids.setChecked(c.log.pids)
        if lt.csv:
            lt.toggle_log()   # stop the running log first
        lt.toggle_log()
        w.tabs.setCurrentWidget(lt)

    def save(self):
        r = self.run()
        default = Path.home() / f"checklist_{r.key}_{time.strftime('%Y%m%d_%H%M%S')}.json"
        path, _ = QFileDialog.getSaveFileName(self, "Save checklist", str(default), "JSON (*.json)")
        if path:
            r.save(path)
            self.win.on_log(f"{self.current().title}: {sum(r.ticks)}/{len(r.ticks)} ticked, saved to {path}")


# ---------------------------------------------------------------- DID scan / poll (from MCMreader)

class DidScanBox(QGroupBox):
    """Read-only 0x22 DID scan and poll through the board (diag mode), the same as MCMreader's did_scan.exe
    without a J2534 adapter. The firmware lets only read services through."""

    def __init__(self, tab):
        super().__init__("DID scan / poll (ReadDataByIdentifier only)")
        self.tab = tab
        self.module = QComboBox()
        self.module.addItems(list(diag.SCAN_MODULES))
        self.first = QLineEdit("2000", maximumWidth=70)
        self.last = QLineEdit("2FFF", maximumWidth=70)
        self.dids = QLineEdit(placeholderText="poll: DIDs in hex, e.g. 2012 2001", maximumWidth=260)
        self.period = QComboBox()
        self.period.addItems(["1000 ms", "500 ms", "2000 ms"])
        self._stop = False
        self._csv = None
        self._poll_timer = QTimer(self, timeout=self._poll_once)
        row = QHBoxLayout(self)
        for w in (QLabel("Module"), self.module, QLabel("from"), self.first, QLabel("to"), self.last):
            row.addWidget(w)
        for label, fn in (("Scan", self.scan), ("Stop", self.stop)):
            b = QPushButton(label)
            b.clicked.connect(fn)
            row.addWidget(b)
        row.addWidget(self.dids)
        row.addWidget(self.period)
        self.poll_btn = QPushButton("Poll to CSV...")
        self.poll_btn.clicked.connect(self.toggle_poll)
        row.addWidget(self.poll_btn)
        row.addStretch()

    def _addr(self) -> int:
        return diag.SCAN_MODULES[self.module.currentText()]

    def scan(self):
        try:
            a, b = int(self.first.text(), 16), int(self.last.text(), 16)
        except ValueError:
            self.tab.status.setText("DID range: hex, e.g. 2000 to 2FFF")
            return
        if not 0 <= a <= b <= 0xFFFF:
            self.tab.status.setText("DID range: from <= to, 0000-FFFF")
            return
        self._stop = False
        addr, win = self._addr(), self.tab.win

        def progress(did, found):
            win.bridge.done.emit(self.tab.status.setText, f"DID scan {addr:02X}: at {did:04X}, {found} answered")

        self.tab._run(f"DID scan {addr:02X} {a:04X}-{b:04X}", lambda tp: diag.did_scan(
            diag.IsoTp(tp.link, timeout=0.15), addr, a, b, stop=lambda: self._stop, progress=progress))

    def stop(self):
        self._stop = True
        if self._poll_timer.isActive():
            self.toggle_poll()

    def toggle_poll(self):
        if self._poll_timer.isActive():
            self._poll_timer.stop()
            if self._csv:
                self._csv[0].close()
                self.tab.status.setText(f"DID poll saved to {self._csv[2]}")
            self._csv = None
            self.poll_btn.setText("Poll to CSV...")
            return
        try:
            dids = [int(x, 16) for x in self.dids.text().replace(",", " ").split()]
        except ValueError:
            dids = []
        if not dids:
            self.tab.status.setText("Poll: list the DIDs in hex first")
            return
        default = Path.home() / f"did_poll_{self._addr():02X}_{time.strftime('%Y%m%d_%H%M%S')}.csv"
        path, _ = QFileDialog.getSaveFileName(self, "DID poll CSV", str(default), "CSV (*.csv)")
        if not path:
            return
        f = open(path, "w", newline="")
        w = csv.writer(f)
        w.writerow(["ms"] + [f"{d:04X}" for d in dids])
        self._csv = (f, w, path, dids, time.monotonic())
        self._poll_timer.start(int(self.period.currentText().split()[0]))
        self.poll_btn.setText("Stop poll")

    def _poll_once(self):
        if not self._csv or self.tab.busy:
            return
        f, w, path, dids, t0 = self._csv
        addr = self._addr()

        def write_rows(tp):
            vals = diag.did_poll(tp, addr, dids)
            w.writerow([int((time.monotonic() - t0) * 1000)] + [v.hex(" ").upper() if v is not None else ""
                                                                 for v in vals.values()])
            f.flush()
            return [(f"{d:04X}", v.hex(" ").upper() if v is not None else "no reply", "") for d, v in vals.items()]
        self.tab._run(f"DID poll {addr:02X}", write_rows)
