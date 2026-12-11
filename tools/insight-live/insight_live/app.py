"""Insight Live: desktop GUI for the logger board (live data, diagnostics, calibration viewer, overrides).

    python -m insight_live              # connect over the board's Wi-Fi (192.168.4.1) or USB
    python -m insight_live --sim        # start with the built-in simulated board
"""
from __future__ import annotations

import argparse
import queue
import sys
import threading
import time
from pathlib import Path

from PySide6.QtCore import QObject, Qt, QTimer, Signal
from PySide6.QtGui import QBrush, QColor, QKeySequence, QShortcut
from PySide6.QtWidgets import (QApplication, QButtonGroup, QCheckBox, QComboBox, QDoubleSpinBox, QFileDialog,
                               QFormLayout, QGroupBox, QHBoxLayout, QHeaderView, QLabel, QLineEdit, QMainWindow,
                               QMessageBox, QPlainTextEdit, QPushButton, QRadioButton, QSplitter, QTableWidget,
                               QTableWidgetItem, QTabWidget, QTreeWidget, QTreeWidgetItem, QVBoxLayout, QWidget)

from . import calib, diag
from .decode import BUS_ROLE, OVERRIDDEN, Decoder
from .link import DEFAULT_HOST, BoardError, Frame, Link
from .overrides import Overrides

MODE_HELP = {
    "tap": "Listen only on both buses. Works with the current backprobe wiring. SavvyCAN works as before.",
    "diag": "Bus 0 (F-CAN) acknowledges and can send OBD/UDS read requests; bus 1 stays listen-only. "
            "Works with the backprobe wiring.",
    "inline": "IMA-CAN must be CUT at the MCM: bus 0 to the PCM side, bus 1 to the MCM side. The board forwards "
              "every frame and applies the overrides. Without the cut, this mode puts duplicate frames on the bus.",
}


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
        self.filter = QLineEdit(placeholderText="Filter: message, signal or ID (e.g. SOC, 141, Torque)")
        self.table = QTableWidget(0, len(self.COLS))
        self.table.setHorizontalHeaderLabels(self.COLS)
        self.table.horizontalHeader().setSectionResizeMode(QHeaderView.ResizeToContents)
        self.table.horizontalHeader().setSectionResizeMode(2, QHeaderView.Stretch)
        self.table.verticalHeader().hide()
        self.note = QLabel()
        lay = QVBoxLayout(self)
        lay.addWidget(self.filter)
        lay.addWidget(self.table)
        lay.addWidget(self.note)
        self._keys: list = []

    def refresh(self):
        dec = self.win.decoder
        roles = BUS_ROLE[dec.mode]
        self.note.setText(f"Bus 0 = {roles[0]}, bus 1 = {roles[1]}.  "
                          "'Sent by board' shows a value the board rewrote (inline mode, overrides on).")
        f = self.filter.text().strip().lower()
        now = time.monotonic()
        vals = [v for k, v in sorted(dec.values.items()) if now - v.t < 10
                and (not f or f in v.msg.lower() or f in v.signal.lower() or f in f"{v.can_id:x}")]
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
        lay.addWidget(self.table)
        self.busy = False
        self.poll_timer = QTimer(self, interval=1000, timeout=self._poll)
        self.poll_timer.start()

    def _ecu(self) -> diag.Ecu:
        return diag.ECU_BY_NAME[self.ecu.currentText()]

    def _run(self, title: str, fn):
        if self.busy or not self.win.link:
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


# ---------------------------------------------------------------- calibration viewer

class CalTab(QWidget):
    def __init__(self, win: "MainWindow"):
        super().__init__()
        self.img: calib.Image | None = None
        open_btn = QPushButton("Open PCM RWD...")
        open_btn.clicked.connect(self.open)
        self.file = QLabel("No file. Open a 37805-RBJ RWD (3090/3150/3160 share these addresses).")
        self.raw = QCheckBox("Raw values")
        self.raw.toggled.connect(self.show_current)
        self.tree = QTreeWidget()
        self.tree.setHeaderHidden(True)
        groups: dict[str, QTreeWidgetItem] = {}
        for i, e in enumerate(calib.CATALOG):
            g = groups.get(e.group) or QTreeWidgetItem(self.tree, [e.group])
            groups[e.group] = g
            it = QTreeWidgetItem(g, [e.name])
            it.setData(0, Qt.UserRole, i)
        self.tree.expandAll()
        self.tree.currentItemChanged.connect(self.show_current)
        self.title = QLabel()
        self.title.setWordWrap(True)
        self.table = QTableWidget()
        right = QWidget()
        rl = QVBoxLayout(right)
        rl.addWidget(self.title)
        rl.addWidget(self.table)
        split = QSplitter()
        split.addWidget(self.tree)
        split.addWidget(right)
        split.setSizes([300, 900])
        top = QHBoxLayout()
        top.addWidget(open_btn)
        top.addWidget(self.file, 1)
        top.addWidget(self.raw)
        lay = QVBoxLayout(self)
        lay.addLayout(top)
        lay.addWidget(split)

    def open(self, path: str | None = None):
        if not path:
            path, _ = QFileDialog.getOpenFileName(self, "PCM RWD", str(Path.home()), "Honda RWD (*.RWD *.rwd *.gz);;All (*)")
        if not path:
            return
        try:
            self.img = calib.load_rwd(path)
        except (OSError, ValueError) as e:
            QMessageBox.warning(self, "Calibration viewer", f"{path}:\n{e}")
            return
        own = self.img.accepted[-1] if self.img.accepted else "?"
        self.file.setText(f"{self.img.name}: installs {own}, image 0x{self.img.start:X}-0x"
                          f"{self.img.start + len(self.img.data) - 1:X} (read-only view)")
        self.show_current()

    def show_current(self, *_):
        it = self.tree.currentItem()
        idx = it.data(0, Qt.UserRole) if it else None
        if idx is None:
            return
        e = calib.CATALOG[idx]
        if not self.img:
            self.title.setText(f"<b>{e.name}</b><br>{e.note}<br><i>Open an RWD to see the values.</i>")
            self.table.clear()
            return
        try:
            t = calib.read(self.img, e)
        except ValueError as err:
            self.title.setText(f"<b>{e.name}</b><br>Not readable in this file: {err}")
            self.table.clear()
            return
        raw = self.raw.isChecked()
        rows = t.raw if raw else t.z
        zu = "raw" if raw else calib.unit(e.z)
        axes = {"1d": f"x: {calib.unit(e.x)}", "2d": f"columns: {calib.unit(e.x)}, rows: {calib.unit(e.y)}",
                "words": ""}[e.kind]
        self.title.setText(f"<b>{e.name}</b> &nbsp; values in {zu}. {axes}<br>{e.note}")
        self.table.clear()
        self.table.setRowCount(len(rows))
        self.table.setColumnCount(len(t.x_labels))
        self.table.setHorizontalHeaderLabels(t.x_labels)
        self.table.setVerticalHeaderLabels([f"{v:g}" for v in t.y] if t.y else [zu])
        flat = [v for r in rows for v in r]
        lo, hi = min(flat), max(flat)
        for r, row in enumerate(rows):
            for c, v in enumerate(row):
                item = table_item(fmt(v), True)
                if hi > lo and e.kind != "words":
                    k = (v - lo) / (hi - lo)
                    item.setBackground(QBrush(QColor.fromHsvF(0.6 - 0.6 * k, 0.35, 1.0)))
                self.table.setItem(r, c, item)
        self.table.resizeColumnsToContents()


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

        self.soc_on = QCheckBox("SOC remap: 0x231 and 0x307 B2B3, MCM to PCM")
        self.soc = [pct() for _ in range(4)]
        srow = QHBoxLayout()
        for lab, w in zip(("real from", "to", "reported from", "to"), self.soc):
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
        for w, v in zip(self.soc, (o.soc_in_lo, o.soc_in_hi, o.soc_out_lo, o.soc_out_hi)):
            w.setValue(v / 100)
        self.lim_on.setChecked(o.lim_on)
        self.lim_max.setValue(o.lim_max * 0.02)
        self.lim_min.setValue(o.lim_min * 0.02)
        self.req_on.setChecked(o.req_on)
        self.req_gain.setValue(o.req_gain / 256)
        self.preview()

    def current(self) -> Overrides:
        return Overrides(self.master.isChecked(), self.soc_on.isChecked(),
                         *(round(w.value() * 100) for w in self.soc), self.lim_on.isChecked(),
                         round(self.lim_max.value() / 0.02), round(self.lim_min.value() / 0.02),
                         self.req_on.isChecked(), round(self.req_gain.value() * 256))

    def preview(self):
        o = self.current()
        pts = ", ".join(f"{r} % -> {o.map_soc(r * 100) / 100:g} %" for r in (20, 30, 45, 60, 75, 85, 95))
        self.soc_preview.setText(f"real -> reported: {pts}")

    def show_board(self, o: Overrides):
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
            self.show_board(Overrides.parse(self.win.link.command(o.command())))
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
    def __init__(self, sim: bool = False, rwd: str | None = None):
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

        # connection bar
        self.transport = QComboBox()
        self.transport.addItems(["Wi-Fi", "USB", "Simulator"])
        self.host = QLineEdit(DEFAULT_HOST)
        self.port = QComboBox(editable=True)
        self.refresh_ports()
        self.connect_btn = QPushButton("Connect")
        self.connect_btn.clicked.connect(self.toggle_connection)
        self.status = QLabel("Not connected")
        self.off_btn = QPushButton("OVERRIDES OFF  (F12)")
        self.off_btn.setStyleSheet("background:#c62828;color:white;font-weight:bold;padding:6px 14px")
        self.off_btn.clicked.connect(self.instant_off)
        QShortcut(QKeySequence("F12"), self, activated=self.instant_off)
        bar = QHBoxLayout()
        for w in (QLabel("Connect via"), self.transport, QLabel("Host"), self.host, QLabel("Serial port"),
                  self.port, self.connect_btn):
            bar.addWidget(w)
        bar.addWidget(self.status, 1)
        bar.addWidget(self.off_btn)
        self.banner = QLabel("OVERRIDES ACTIVE: the board is rewriting frames. F12 or the red button turns them off.")
        self.banner.setStyleSheet("background:#ff9800;color:black;font-weight:bold;padding:4px")
        self.banner.hide()

        self.tabs = QTabWidget()
        self.live_tab = LiveTab(self)
        self.diag_tab = DiagTab(self)
        self.cal_tab = CalTab(self)
        self.overrides_tab = OverridesTab(self)
        self.log = QPlainTextEdit(readOnly=True, maximumBlockCount=2000)
        self.tabs.addTab(self.live_tab, "Live data")
        self.tabs.addTab(self.diag_tab, "Diagnostics")
        self.tabs.addTab(self.cal_tab, "Calibration")
        self.tabs.addTab(self.overrides_tab, "Mode and overrides")
        self.tabs.addTab(self.log, "Board log")

        root = QWidget()
        lay = QVBoxLayout(root)
        lay.addLayout(bar)
        lay.addWidget(self.banner)
        lay.addWidget(self.tabs)
        self.setCentralWidget(root)

        QTimer(self, interval=50, timeout=self.drain).start()
        QTimer(self, interval=250, timeout=self.live_tab.refresh).start()
        QTimer(self, interval=1000, timeout=self.poll_stats).start()
        self._stat_busy = False

        if sim:
            self.transport.setCurrentText("Simulator")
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
            from serial.tools import list_ports
            self.port.clear()
            self.port.addItems([p.device for p in list_ports.comports()])
        except ImportError:
            pass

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
        try:
            if kind == "Simulator":
                if not self.sim_server:
                    from .sim import serve
                    self.sim_server, _ = serve(port=0)
                host, port = self.sim_server.server_address
                link = Link.tcp(host, port, on_frame=self.frames.put, on_log=self.on_log)
            elif kind == "USB":
                link = Link.serial(self.port.currentText(), on_frame=self.frames.put, on_log=self.on_log)
            else:
                link = Link.tcp(self.host.text().strip(), on_frame=self.frames.put, on_log=self.on_log)
            hello = link.command("hello")
        except (OSError, BoardError) as e:
            QMessageBox.warning(self, "Connect", f"Could not reach the board: {e}\n\nWi-Fi: join InsightCAN, "
                                "host 192.168.4.1. USB: pick the DevKitC's port. The board needs the v2 logger "
                                "firmware (tools/insight-can-logger).")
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

    def set_override_banner(self, on: bool):
        self.banner.setVisible(on)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Insight Live: GUI for the Insight CAN logger board")
    ap.add_argument("--sim", action="store_true", help="connect to a built-in simulated board")
    ap.add_argument("--rwd", help="open this PCM RWD in the calibration viewer")
    a = ap.parse_args(argv)
    app = QApplication(sys.argv[:1])
    w = MainWindow(sim=a.sim, rwd=a.rwd)
    w.show()
    return app.exec()


if __name__ == "__main__":
    sys.exit(main())
