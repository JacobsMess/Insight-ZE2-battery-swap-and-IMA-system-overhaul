"""USB port list, and releasing the port after a failed connect."""
import os
import queue
from types import SimpleNamespace as P

import pytest

from insight_live.link import BoardError, Link, serial_ports

PORTS = [
    P(device="/dev/ttyS0", vid=None, pid=None, product=None, description="n/a"),
    P(device="/dev/ttyACM0", vid=0x18E1, pid=0x0104, product="Drew Technologies Inc.", description=""),
    P(device="/dev/ttyUSB0", vid=0x10C4, pid=0xEA60, product="CP2102 USB to UART Bridge Controller", description=""),
]


def test_logger_first_and_no_dead_ports():
    ports = serial_ports(PORTS)
    assert [d for d, _ in ports] == ["/dev/ttyUSB0", "/dev/ttyACM0"]
    assert "likely the logger" in ports[0][1] and "likely" not in ports[1][1]


def test_failed_connect_closes_the_port(monkeypatch):
    os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")
    from PySide6.QtWidgets import QApplication, QMessageBox

    from insight_live import app

    QApplication.instance() or QApplication([])
    opened = []

    class Silent:
        closed = False

        def hello(self):
            raise BoardError("no reply to 'hello'")

        def close(self):
            self.closed = True

    def fake_serial(port, **kw):
        opened.append((port, Silent()))
        return opened[-1][1]

    monkeypatch.setattr(app, "serial_ports", lambda: serial_ports(PORTS))
    monkeypatch.setattr(app.Link, "serial", fake_serial)
    monkeypatch.setattr(QMessageBox, "warning", lambda *a: None)
    w = app.MainWindow()
    w.transport.setCurrentText("USB")
    w.toggle_connection()
    w.port.setEditText("/dev/ttyUSB7")
    w.toggle_connection()
    assert [p for p, _ in opened] == ["/dev/ttyUSB0", "/dev/ttyUSB7"]
    assert all(link.closed for _, link in opened) and w.link is None
    w.close()


class Lossy:
    """Transport that loses the first `lost` commands, as the board's USB port can after sitting idle."""

    def __init__(self, lost):
        self.lost, self.sent, self.q = lost, 0, queue.Queue()

    def write(self, b):
        self.sent += 1
        if self.sent > self.lost:
            self.q.put(b"ok insight-can-logger proto=2 mode=tap\n")

    def readline(self):
        return self.q.get()

    def close(self):
        self.q.put(b"")


def test_hello_survives_a_lost_first_command():
    t = Lossy(1)
    link = Link(t)
    assert link.hello().startswith("ok") and t.sent == 2
    link.close()


def test_hello_gives_up():
    t = Lossy(99)
    link = Link(t)
    with pytest.raises(BoardError, match="no reply"):
        link.hello(tries=2)
    assert t.sent == 2
    link.close()
