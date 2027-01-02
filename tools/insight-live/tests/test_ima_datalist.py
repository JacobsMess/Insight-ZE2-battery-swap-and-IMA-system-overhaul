"""HDS IMA data list against real replies: J's ZE2 (Dec 2026 drive) and the bench CR-Z MCM (2 Jan 2027, nothing fitted)."""
import pytest

from insight_live import diag

CAR_03 = {
    0x2012: "fff000004b25056e2bf0dd8d2bf0dd8d",
    0x2001: "fffc00000f7006349e361a77942b00000004",
    0x2010: "ffffff0000572df700003101f402620fa01b1b1b00c200c300c10d00",
    0x2013: "ffff00002ddcfe70feecfeed007d070c000407",
    0x2020: "ff0000001f1707011e001f1e",
}
BENCH_03 = {
    0x2012: "fff000004b18056e",
    0x2001: "ffff00000000ff316a000aff00ff",
    0x2010: "fffffffc9eba0ebd00003201f400000000313131fe70fe70fe7001009ebaec78",
    0x2013: "ffff000000000000000000000000000000470f07",
    0x2020: "ff0000001f0007043e141f1c",
}
BENCH_MODULES = {0x2011: "fe0000003535353535353596969696"}


def reply(records: dict[int, str], layout) -> bytes:
    return b"\x62" + b"".join(d.to_bytes(2, "big") + bytes.fromhex(records[d]).ljust(n, b"\0") for d, n in layout)


def values(d):
    return {k: v for k, (v, _) in d.items()}


def test_car_reply():
    p = reply(CAR_03, diag.LAYOUT_03)
    assert diag._layout_error(p, diag.LAYOUT_03) is None
    v = values(diag.decode_03(p))
    assert (v["SOC"], v["Vehicle speed"], v["Coolant"], v["Distance since DTC clear"]) == (37, 6, 79, 4)
    assert [v[f"Battery temperature {k}"] for k in (1, 2, 3)] == [19.4, 19.5, 19.3]
    assert [v[f"Battery temperature sensor {k} voltage"] for k in (1, 2, 3)] == [2.7, 2.7, 2.7]
    assert v["Battery voltage"] == 117.67 and v["Inverter voltage"] == 117.4
    assert v["Inverter current"] == -4.0 and v["Battery current"] == 0.87     # difference feeds the DC-DC


def test_bench_reply_with_nothing_connected():
    v = values(diag.decode_03(reply(BENCH_03, diag.LAYOUT_03)))
    assert v["Vehicle speed"] is None and v["Coolant"] is None                # FF, not 255 km/h and 215 degC
    assert v["MCM supply"] == 12.65 and v["Battery temperature 1"] == -40     # open sensor: 4.9 V
    assert v["Battery temperature sensor 1 voltage"] == 4.9
    m = values(diag.decode_modules(reply(BENCH_MODULES, diag.LAYOUT_MODULES)))
    assert list(m.values()) == [5.3] * 7
    assert sum(m.values()) == pytest.approx(v["Battery voltage"], abs=1)      # 37.1 V against 37.73 V


def test_layout_is_checked():
    p = reply(CAR_03, diag.LAYOUT_03)
    assert "191" in diag._layout_error(p[:-1], diag.LAYOUT_03)
    swapped = reply(CAR_03, (diag.LAYOUT_03[1], diag.LAYOUT_03[0], *diag.LAYOUT_03[2:]))
    assert "2001 at byte 1" in diag._layout_error(swapped, diag.LAYOUT_03)


class FakeTp:
    def __init__(self, modules):
        self.modules = modules

    def request(self, ecu, req):
        if req == diag.IMA_REQ_MODULES:
            if self.modules is None:
                raise diag.DiagError("negative reply 7f 22 31 (request out of range)", 0x31)
            return self.modules
        if req == diag.IMA_REQ_03:
            return reply(BENCH_03, diag.LAYOUT_03)
        return b"\x62" + b"".join(d.to_bytes(2, "big") + bytes(n) for d, n in diag.LAYOUT_04)


def test_rows():
    rows = {r[0]: r[1:] for r in diag.ima_datalist(FakeTp(reply(BENCH_MODULES, diag.LAYOUT_MODULES)))}
    assert rows["Coolant"] == ("no data", "°C") and rows["Battery module 7 voltage"] == ("5.3", "V")
    rows = {r[0]: r[1] for r in diag.ima_datalist(FakeTp(None))}              # refused: the other rows still show
    assert "out of range" in rows["Battery module voltages"] and "SOC" in rows and "Motor speed (MCM)" in rows
