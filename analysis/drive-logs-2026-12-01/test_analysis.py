"""pytest -q test_analysis.py"""
import os

import cantools
import numpy as np
import pandas as pd

import hds_uds_decode
import savvy_csv

HERE = os.path.dirname(os.path.abspath(__file__))


def test_honda_checksum_matches_logged_frames():
    # Real frames from the IMA-CAN log (id, bytes).
    assert savvy_csv.honda_checksum(0x115, bytes.fromhex("22FEA1000041103C")) == 0xC
    assert savvy_csv.honda_checksum(0x12F, bytes.fromhex("00F502550000183A")) == 0xA


def test_unwrap_drops_presync_and_unwraps():
    presync = 4365320499 + np.arange(2) * 1000
    synced = 4295155583 + np.arange(400, dtype=np.int64) * 2_000_000_000 // 100  # 20 s steps
    wrapped = np.where(synced >= (1 << 32) * 2, synced - (1 << 32), synced)  # SavvyCAN wraps here
    out, start = savvy_csv.unwrap_us(np.concatenate([presync, wrapped]))
    assert start == 2
    assert np.array_equal(out, synced)


def test_isotp_reassembly_and_decode():
    resp = bytearray(191)
    resp[0] = 0x62
    resp[45:47] = (3392).to_bytes(2, "big")         # 848 rpm
    resp[47] = 16
    resp[83:85] = (-556 & 0xFFFF).to_bytes(2, "big")
    resp[85:87] = (10892).to_bytes(2, "big")
    resp[125:127] = (-564 & 0xFFFF).to_bytes(2, "big")
    resp[8] = 75
    frames, seq = [], 1
    frames.append(bytes([0x10 | (191 >> 8), 191 & 0xFF]) + resp[:6])
    for i in range(6, 191, 7):
        frames.append(bytes([0x20 | (seq & 0xF)]) + resp[i:i + 7])
        seq += 1
    rows = [{"t": n * 1e-3, "id": hds_uds_decode.RESP_03, "ext": True, "len": len(f),
             **{f"D{k + 1}": (f[k] if k < len(f) else 0) for k in range(8)}} for n, f in enumerate(frames)]
    msgs = hds_uds_decode.isotp_messages(pd.DataFrame(rows), {hds_uds_decode.RESP_03})
    assert len(msgs) == 1 and msgs[0][2] == bytes(resp)
    d = hds_uds_decode.decode_03(msgs[0][2])
    assert d["engine_rpm"] == 848 and d["vss_kph"] == 16
    assert d["batt_current_A"] == -5.56 and d["batt_voltage_V"] == 108.92
    assert abs(d["torque_target_Nm"] + 11.28) < 1e-9
    assert d["soc_pct"] == 75


def test_dbc_decodes_known_frame():
    db = cantools.database.load_file(os.path.join(HERE, "ima_can.dbc"))
    m = db.decode_message(0x261, bytes.fromhex("1388EC783F"))
    assert m["TorqueLimitPos"] == 100.0 and m["TorqueLimitNeg"] == -100.0
    m = db.decode_message(0x115, bytes.fromhex("22FEA1000041103C"), decode_choices=False)
    assert m["Mode"] == 0x22 and abs(m["TorqueRequest"] + 7.02) < 1e-9


def test_dbc_fuel_cut_and_vcm_flags():
    db = cantools.database.load_file(os.path.join(HERE, "ima_can.dbc"))
    # Real frames logged at video1 631 s, mid EV cruise.
    eng = db.decode_message(0x17D, bytes.fromhex("0478017c0000001b"), decode_choices=False)
    assert eng["FuelCut"] == 1 and eng["EngineSpeed"] == 1144 and eng["CoolantTemp"] == 84
    assert db.decode_message(0x173, bytes.fromhex("1082ee028afb7cab"), decode_choices=False)["AllCylinderIdle"] == 1
    assert db.decode_message(0x231, bytes.fromhex("3000182c021302"))["SOC"] == 61.88
    for fid, hexdata in ((0x17D, "0478017c0000001b"), (0x173, "1082ee028afb7cab"), (0x231, "3000182c021302")):
        data = bytes.fromhex(hexdata)
        assert savvy_csv.honda_checksum(fid, data) == data[-1] & 0xF


def test_becm_frames_decode():
    """BECM layouts from analysis/becm-can-map, on real frames logged at can1 630 s / can2."""
    db = cantools.database.load_file(os.path.join(HERE, "ima_can.dbc"))
    lim = db.decode_message(0x179, bytes.fromhex("dfdf2cec40030727"))
    assert lim["ChargeLimit"] == -8225 and lim["DischargeLimit"] == 11500
    assert lim["Flag_D5b6"] == 1 and lim["BecmState"] == 3 and lim["Flags_D7"] == 7
    pw = db.decode_message(0x169, bytes.fromhex("fcf6dfdf2cec0422"))
    assert pw["BatteryPower"] == -778 and pw["ChargeLimitTarget"] == -8225 and pw["DischargeLimitTarget"] == 11500
    slow = db.decode_message(0x307, bytes.fromhex("32b914b51f"))
    assert slow["BatteryTemp"] == 17 and slow["Flag_D2b7"] == 1 and slow["SOC"] == 53.01
    fdb = cantools.database.load_file(os.path.join(HERE, "fcan.dbc"))
    st = fdb.decode_message(0x166, bytes.fromhex("1013263b"))
    assert st["Flags_D1"] == 1 and st["BatteryValue"] == 0x1326
    for fid, hexdata in ((0x179, "dfdf2cec40030727"), (0x169, "fcf6dfdf2cec0422"), (0x307, "32b914b51f"), (0x166, "1013263b")):
        data = bytes.fromhex(hexdata)
        assert savvy_csv.honda_checksum(fid, data) == data[-1] & 0xF


def test_fcan_dbc_gear_and_speed():
    db = cantools.database.load_file(os.path.join(HERE, "fcan.dbc"))
    assert db.decode_message(0x191, bytes([0x02, 0, 0x01, 0xA1, 0xA1, 0, 0x00]), decode_choices=False)["SelectedR"] == 1
    assert db.decode_message(0x191, bytes([0x20, 0, 0, 0, 0, 0, 0]), decode_choices=False)["SelectedL"] == 1
    assert db.decode_message(0x158, bytes([0x04, 0x4A, 0, 0, 0x04, 0x4A, 0, 0]))["VehicleSpeed"] == 10.98


def test_hds_indicator_detection_on_synthetic_frame():
    import hds_indicators
    f = np.zeros((640, 360, 3), np.uint8)
    for k, colour in enumerate([(240, 110, 40), (240, 110, 40), (20, 160, 20), (20, 160, 20)]):
        y = 300 + 11 * k
        f[y - 3:y + 4, 200:207] = colour
    lights = hds_indicators.find_lights(f)
    assert [on for _, on in lights] == [False, False, True, True]


def test_gear_on_imacan_and_econ_handbrake_on_fcan():
    ima = cantools.database.load_file(os.path.join(HERE, "ima_can.dbc"))
    assert ima.decode_message(0x13D, bytes.fromhex("0eba4def80222e2e"))["GearPosition"] == "P"
    fcan = cantools.database.load_file(os.path.join(HERE, "fcan.dbc"))
    assert fcan.decode_message(0x320, bytes([0, 0, 0x20, 0, 0x01]))["EconOn"] == 1
    assert fcan.decode_message(0x164, bytes([0x06, 0, 0, 0x41, 0x16, 0, 0, 0]))["Handbrake"] == 1
    gauge = fcan.decode_message(0x1CF, bytes([0x80, 0x26, 0, 0, 0, 0x00, 0, 0]), decode_choices=False)
    assert gauge["BatteryBars"] == 6 and gauge["AutoStopLamp"] == 1


def test_review_fields_hds_03_and_04():
    p = bytearray(191)
    p[0] = 0x62
    p[52], p[54] = 124, 27                          # coolant 84 degC, throttle raw
    p[129:131] = (-823 & 0xFFFF).to_bytes(2, "big")  # battery power
    p[132] = 0xFC                                   # -4 %
    p[136] = 0x04                                   # brake on
    d = hds_uds_decode.decode_03(bytes(p))
    assert d["coolant_C"] == 84 and d["throttle_raw"] == 27
    assert d["batt_power_W"] == -823 and d["chg_dis_pct"] == -4 and d["brake"] == 1
    q = bytearray(142)
    q[0], q[28] = 0x62, 0x81
    q[29:31] = (7868).to_bytes(2, "big")
    q[31:33] = (-8752 & 0xFFFF).to_bytes(2, "big")
    e = hds_uds_decode.decode_04(bytes(q))
    assert e["fuel_cut"] == 1
    assert abs(e["torque_max_avail_Nm"] - 78.68) < 1e-9 and abs(e["torque_min_avail_Nm"] + 87.52) < 1e-9


def test_dtc_decode_p0a7f():
    assert hds_uds_decode.dtc_name(0x0A, 0x7F) == "P0A7F"
    assert hds_uds_decode.dtc_name(0xC1, 0x23) == "U0123"
    rows = []
    for t, fid, payload in ((0.0, 0x18DA03F1, "190204"), (0.01, 0x18DAF103, "59024e0a7f0306"),
                            (0.02, 0x18DA03F1, "190208"), (0.03, 0x18DAF103, "59024e")):
        b = bytes.fromhex(payload)
        f = bytes([len(b)]) + b
        rows.append({"t": t, "id": fid, "ext": True, "len": len(f), **{f"D{k + 1}": (f[k] if k < len(f) else 0)
                                                                      for k in range(8)}})
    d = hds_uds_decode.decode_dtcs(pd.DataFrame(rows))
    assert list(d["mask"]) == ["04", "08"]
    assert d.dtcs.iloc[0] == "P0A7F-03 status 06" and d.dtcs.iloc[1] == ""


def test_fcan_brake_pressure_and_coolant():
    db = cantools.database.load_file(os.path.join(HERE, "fcan.dbc"))
    assert db.decode_message(0x1AA, bytes([0x7F, 0xFF, 0, 0, 0, 0x00, 0x67, 0x00]))["BrakePressureRaw"] == 103
    assert db.decode_message(0x324, bytes([124, 70, 20, 0, 0, 0, 0, 0]))["CoolantTemp"] == 84
