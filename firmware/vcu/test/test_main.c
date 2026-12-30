// PC tests. ./test runs everything and prints the failures.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/stream.h"
#include "plant.h"

static int fails, checks;
static const char *name;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FAIL %s line %d: %s\n", name, __LINE__, #c); } } while (0)
#define NEAR(a, b, tol) do { float a_ = (float)(a), b_ = (float)(b); checks++; if (!(fabsf(a_ - b_) <= (tol))) { fails++; printf("FAIL %s line %d: %s = %g, want %g\n", name, __LINE__, #a, (double)a_, (double)b_); } } while (0)

static bool on(fault_t f) { return fault_on(&V.faults, f); }
static bool any_coil(void) { return V.out.coil[0] || V.out.coil[1]; }
static bool inverter_powered(void)
{
#ifdef BOARD_DUAL
    if (plant_mpi) return V.out.mini_12v;
#endif
    return V.out.inverter_12v;
}
static float max_limit(void) { return (int16_t)be16(P.last[0x141].d) * 0.02f; }

static void frame(const char *hex, uint8_t *d) { for (int i = 0; hex[2 * i]; i++) { unsigned x; sscanf(hex + 2 * i, "%2x", &x); d[i] = (uint8_t)x; } }

// Key on and drive to a running motor with the engine idling
static void start(int stage, bool commissioning, float max_rpm)
{
    plant_reset(stage, commissioning, max_rpm);
    run(100);
    P.ign = true;
    run(1000);
    P.rpm = 900;
    CHECK(run_until(S_RUN, 20000));
    P.mode = MODE_DRIVE;
    P.kph = 30;
    run(3000);
}

// ------------------------------------------------------------------ messages
static void t_honda(void)
{
    // frames from the 1 December log
    static const struct { uint32_t id; const char *hex; int len; } LOG[] = {
        {0x115, "22FEA1000041103C", 8}, {0x141, "11A9EDFFFEA20119", 8}, {0x179, "E3F4219440030723", 8},
        {0x231, "30000BAA01C60D", 7}, {0x261, "1388EC7802", 5}, {0x307, "32B50BAA37", 5}, {0x111, "02F22E0E018812", 7}};
    for (unsigned i = 0; i < sizeof LOG / sizeof LOG[0]; i++) {
        uint8_t d[8];
        frame(LOG[i].hex, d);
        CHECK((d[LOG[i].len - 1] & 15) == honda_checksum(LOG[i].id, d, (uint8_t)LOG[i].len));
    }
    // the same values packed again give the same frames, apart from the counter
    honda_tx_t t = {.motor_rpm = 754, .bus_v = 117.90f, .engine_running = true, .max_nm = 90.42f, .min_nm = -92.18f, .actual_nm = -7.0f,
                    .charge_limit_w = -7180, .discharge_limit_w = 8596, .soc_pct = 29.86f, .accessory_w = 454, .battery_c = 13};
    uint8_t ctr[7] = {0};
    int seen = 0;
    for (uint32_t ms = 0; ms < 100; ms++) {
        can_t f;
        if (!honda_tx(&t, ms, ctr, &f)) continue;
        for (unsigned i = 1; i < sizeof LOG / sizeof LOG[0]; i++) {
            uint8_t d[8];
            frame(LOG[i].hex, d);
            if (LOG[i].id == f.id && ctr[0] < 5) { seen++; CHECK(f.len == LOG[i].len && !memcmp(f.d, d, (size_t)f.len - 1)); }
        }
    }
    CHECK(seen >= 6);
    honda_rx_t h = {0};
    can_t f = {.id = 0x115, .bus = BUS_IMA, .len = 8, .ms = 5};
    frame("22FEA1000041103C", f.d);
    CHECK(honda_rx(&h, &f));
    CHECK(h.mode == 0x22 && h.engine_running); NEAR(h.request_nm, -7.02f, 0.001f);
    CHECK(!honda_rx(&h, &f));                       // same counter
    frame("22FEA10000411037", f.d); CHECK(!honda_rx(&h, &f));   // bad checksum
    f.len = 7; CHECK(!honda_rx(&h, &f));
    f = (can_t){.id = 0x1D0, .bus = BUS_F, .len = 8};
    frame("15462B445620B2A1", f.d);                 // from the log, at about 27 km/h
    CHECK(honda_rx(&h, &f));
    for (int i = 0; i < 4; i++) NEAR(h.wheel_kph[i], 27.9f, 0.8f);
}

static void t_captur(void)
{
    // the first idle frames after wake must match those logged on the bench (phase B)
    static const struct { uint32_t id; const char *hex; uint8_t mask; } LOG[] = {
        {0x0F5, "7D0CEFFFD7F87D40", 0x0C}, {0x0EE, "320320AA00000C93", 0x0C}, {0x133, "007F304400030000", 0x0C},
        {0x440, "0031B5701FFEFF70", 0x07}, {0x4CE, "1FFFFFFFDFFFE731", 0x07}, {0x375, "0228007FF264FFFF", 0xFF}};
    plant_reset(0, true, 3000);
    captur_t b = {0};
    for (unsigned i = 0; i < sizeof LOG / sizeof LOG[0]; i++) {
        uint8_t want[8];
        frame(LOG[i].hex, want);
        bool found = false;
        for (uint32_t ms = 0; ms < 5000; ms++) { now = ms; captur_tx(&b, ms, false, false); if (!memcmp(P.last[LOG[i].id].d, want, 8)) found = true; }
        CHECK(found);
    }
    uint8_t want[8];
    frame("8700040000180000", want);
    bool found = false, drive = false;
    for (uint32_t ms = 5000; ms < 9000; ms++) { captur_tx(&b, ms, false, true); found |= !memcmp(P.last[0x4FB].d, want, 6); drive |= P.last[0x4CE].d[0] == 0x7F && P.last[0x373].d[0] == 0xC2; }
    CHECK(found && drive);
    CHECK(P.uds_not_read == 0);

    captur_t c = {0};
    can_t f = {.id = 0x18DAF1DB, .ext = true, .bus = BUS_PRIV, .len = 8};
    frame("0762900D0000BB82", f.d); CHECK(captur_rx(&c, &f)); NEAR(c.v[B_CURRENT], 0.05f, 0.001f);
    frame("0762900D00010D5B", f.d); CHECK(!captur_rx(&c, &f));     // 524 A: not valid
    frame("0562900F07FBAAAA", f.d); CHECK(captur_rx(&c, &f)); NEAR(c.v[B_DIS_LIMIT], 20430, 1);
    frame("0562900E0DACAAAA", f.d); CHECK(captur_rx(&c, &f)); NEAR(c.v[B_CHG_LIMIT], 35000, 1);
    frame("056290010A5DAAAA", f.d); CHECK(captur_rx(&c, &f)); NEAR(c.v[B_SOC], 23.53f, 0.001f);
    frame("05629005095CAAAA", f.d); CHECK(captur_rx(&c, &f)); NEAR(c.v[B_PACK_V], 239.6f, 0.01f);
    frame("076290060003BE60", f.d); CHECK(captur_rx(&c, &f)); NEAR(c.v[B_CELL_SUM], 239.6f, 0.2f);
    frame("0462901A02AAAAAA", f.d); CHECK(captur_rx(&c, &f) && c.v[B_INTERLOCK] == 2);
    frame("037F2231AAAAAAAA", f.d); CHECK(!captur_rx(&c, &f));
}

static void t_inverter_frame(void)
{
    oi_t o = {.ctr = 4};
    can_t f;
    uint8_t want[8];
    oi_tx(&o, -12.3f, true, &f);
    frame("85FF01A50000009A", want);          // from the inverter thread's own code
    CHECK(!memcmp(f.d, want, 8));
    oi_tx(&o, 50, false, &f);
    CHECK(f.d[0] == 0 && f.d[1] == 0 && f.d[2] == 0);
    oi_tx(&o, 9999, true, &f);
    CHECK((int16_t)le16(f.d) == 2830);
}

static void t_motor(void)
{
    static const float ID[] = {-4.78f, -39.68f, -124.97f}, IQ[] = {24.74f, 109.74f, 221.76f}, NM[] = {10, 50, 100};
    for (int i = 0; i < 3; i++) {
        NEAR(motor_nm(ID[i], IQ[i]), NM[i], 0.01f);
        NEAR(motor_nm(ID[i], -IQ[i]), -NM[i], 0.01f);
        NEAR(motor_amps(NM[i]), hypotf(ID[i], IQ[i]), 0.01f);
    }
    CHECK(motor_amps(-50) < 0 && motor_amps(0) == 0);
    CHECK(motor_nm(-150, 100) > motor_nm(-40, 100));       // reluctance torque rises with negative Id
    CHECK(motor_nm(-125, 230) > 100);
}

// ------------------------------------------------------------------ start and stop
static void t_normal_drive(void)
{
    start(3, true, 3000);
    CHECK(faults_level(&V.faults) == L_OK);
    CHECK(P.close_dv < 15);
    CHECK(V.out.dcdc && V.out.cooling && V.out.pump == 1 && V.out.fan == 0);
    P.rpm = 1500; P.request_nm = 40;
    run(2500);
    NEAR(motor_nm(P.id, P.iq), 40, 3); NEAR(sent_torque(), 40, 3);
    P.request_nm = -30;
    run(1500);
    NEAR(sent_torque(), -30, 3);
    CHECK(P.last[0x179].d[5] == 3);
    NEAR(be16(P.last[0x111].d), 1500, 1);
    NEAR(be16(P.last[0x111].d + 2) * (V.par.report_half_volts ? 0.01f : 0.005f), P.bus_v / 2, 1);
    NEAR(be16(P.last[0x231].d + 2) * 0.01f, 36, 0.01f);
    CHECK(P.bad_checksum == 0 && P.bad_cmd == 0 && P.sent_f_can == 0);
    P.request_nm = 0; P.kph = 0; P.rpm = 0; P.ign = false;
    CHECK(run_until(S_OFF, 40000));
    CHECK(!any_coil() && !V.out.hold);
    CHECK(P.max_gap[0x111] == 10 && P.max_gap[0x141] == 10 && P.max_gap[0x169] == 10 && P.max_gap[0x179] == 10);
    CHECK(P.max_gap[0x231] == 40 && P.max_gap[0x261] == 40 && P.max_gap[0x307] == 100);
}

// Comment 1: the engine is already turning when the contactors close, so the motor has charged the bus
static void t_engine_first(void)
{
    plant_reset(1, true, 3000);
    P.ign = true; P.rpm = 1400;
    run(200);
    V.faults.latched = 0;      // R11 trips here, correctly (below); this test is about the weld check
    CHECK(run_until(S_READY, 15000));
    CHECK(P.bus_v > 100);
    plant_reset(1, true, 3000);
    P.ign = true; P.rpm = 3500;                  // too fast to prove anything: wait, no fault
    run(20000);
    CHECK(V.state == S_CHECK && !any_coil() && !on(F_CHECK_FAILED));
    P.rpm = 900;
    CHECK(run_until(S_READY, 10000));
}

// Found by soak.c: revving during precharge pushes the bus above the pack, and main+ must not close onto that
static void t_rev_during_precharge(void)
{
    plant_reset(1, true, 3000);
    P.cell_v = 3.4f;
    P.ign = true; run(1000); P.rpm = 900;
    while (V.ct.state != CT_PRECHARGE) step();
    run(200);
    P.rpm = 6000; run(3000);
    CHECK(!V.out.coil[COIL_P] && !on(F_CONTACTOR));
    P.rpm = 900;
    CHECK(run_until(S_READY, 15000) && P.close_dv < 15);
}

static void t_restart_with_engine_turning(void)
{
    plant_reset(3, true, 3000);
    P.ign = true; P.rpm = 1500; P.request_nm = 30; P.mode = MODE_DRIVE;
    run(12000);
    CHECK(on(F_CVT_HOLD) && P.cmd_a == 0 && max_limit() == 0);
    CHECK(P.n_tx[0x141] > 1000);
    P.ign = false; P.rpm = 0;
    CHECK(run_until(S_OFF, 40000));
    P.ign = true; run(1000); P.rpm = 900; CHECK(run_until(S_RUN, 20000));
    CHECK(!on(F_CVT_HOLD));
}

static void t_watchdog_reset(void)
{
    plant_reset(3, true, 3000);
    V.bad_reset = true;
    P.ign = true;
    run(8000);
    CHECK(V.state == S_FAULT && !any_coil() && on(F_RESET));
    CHECK(P.n_tx[0x111] > 700);
    P.ign = false; CHECK(run_until(S_OFF, 40000));
    P.ign = true; CHECK(run_until(S_READY, 15000));
}

static void t_crank_dip(void)
{
    start(3, true, 3000);
    P.ign = false; run(600);
    CHECK(V.ct.state == CT_CLOSED);
    P.ign = true; run(6000);
    CHECK(V.state == S_RUN && any_coil());
}

// ------------------------------------------------------------------ contactors
static void close_fails(fault_t want)
{
    P.ign = true;
    run(25000);
    CHECK(V.state == S_FAULT && on(want) && !any_coil());
    CHECK(!V.out.dcdc && P.n_tx[0x111] > 2000);
}
static void t_weld_main_p(void) { plant_reset(3, true, 3000); P.weld_p = true; close_fails(F_CHECK_FAILED); }
static void t_weld_precharge(void) { plant_reset(3, true, 3000); P.weld_pre = true; close_fails(F_CHECK_FAILED); }
static void t_main_p_open(void) { plant_reset(3, true, 3000); P.p_stuck_open = true; close_fails(F_CONTACTOR); }
static void t_bus_short(void) { plant_reset(3, true, 3000); P.short_bus = true; close_fails(F_CONTACTOR); }
static void t_slow_precharge(void) { plant_reset(3, true, 3000); P.precharge_tau = 1500; close_fails(F_CONTACTOR); }
static void t_no_bms(void) { plant_reset(3, true, 3000); P.drop_bms = true; close_fails(F_WAKE_TIMEOUT); }
static void t_no_inverter(void) { plant_reset(3, true, 3000); P.drop_inv = true; close_fails(F_WAKE_TIMEOUT); }
static void t_interlock_open(void) { plant_reset(3, true, 3000); P.interlock = false; close_fails(F_INTERLOCK); }

static void t_interlock_glitch(void)          // the hardware latch would re-arm on the next kick
{
    start(3, true, 3000);
    P.interlock = false; run(10); P.interlock = true; run(50);
    CHECK(!any_coil() && V.state == S_FAULT);
    run(5000);
    CHECK(!any_coil());
}
static void t_crash(void)
{
    start(3, true, 3000);
    P.crash = false; run(20);
    CHECK(!any_coil() && !V.out.master_enable && !V.out.dcdc);
}
static void t_opening_order(void)
{
    start(3, true, 3000);
    P.request_nm = 50; P.rpm = 1500; run(1500);
    P.ign = false; P.rpm = 0; P.request_nm = 0;
    uint32_t t_dcdc = 0, t_main = 0, t_12v = 0;
    for (int i = 0; i < 40000 && V.state != S_OFF; i++) {
        step();
        if (!t_dcdc && !V.out.dcdc) t_dcdc = now;
        if (!t_main && !V.out.coil[COIL_P]) t_main = now;
        if (!t_12v && !inverter_powered()) t_12v = now;
    }
    CHECK(t_dcdc && t_dcdc <= t_main && t_main < t_12v && !on(F_WELD_SUSPECTED));
}
static void t_weld_in_use(void)               // welds while driving: found at key-off, and again at the next key-on
{
    start(3, true, 3000);
    P.weld_p = true;
    P.ign = false; P.rpm = 0;
    run(10000);
    CHECK(on(F_WELD_SUSPECTED));
    CHECK(run_until(S_OFF, 60000));
    close_fails(F_CHECK_FAILED);
}
static void t_cooling(void)
{
    start(3, true, 3000);
    P.coolant_c = 44; run(100); CHECK(V.out.fan == 0);
    P.coolant_c = 46; run(100); CHECK(V.out.fan >= 0.3f && V.out.fan < 0.4f);
    P.coolant_c = 60; run(100); NEAR(V.out.fan, 1, 0.001f);
    P.coolant_c = 41; run(100); NEAR(V.out.fan, 0.3f, 0.001f);
    P.coolant_c = 39; run(100); CHECK(V.out.fan == 0 && V.out.cooling && V.out.pump == 1);
    CHECK(V.out.vlo_low == 0);
}
static void t_gvret(void)
{
    uint8_t b[GVRET_MAX];
    can_t f = {.id = 0x18DAF1DB, .ext = true, .bus = BUS_PRIV, .len = 3, .d = {1, 2, 3}, .ms = 2};
    static const uint8_t want[] = {0xF1, 0, 0xD0, 0x07, 0, 0, 0xDB, 0xF1, 0xDA, 0x98, 0x23, 1, 2, 3, 0x6D};
    CHECK(gvret_frame(&f, b) == sizeof want && !memcmp(b, want, sizeof want));
    f = (can_t){.id = 0x115, .bus = BUS_IMA, .len = 8};
    CHECK(gvret_frame(&f, b) == 20 && b[6] == 0x15 && b[7] == 1 && b[10] == 0x18);
}

// ------------------------------------------------------------------ torque safety
static uint32_t ms_to_zero(void)
{
    uint32_t t = 0;
    while (P.cmd_a != 0 && t < 2000) { step(); t++; }
    return t;
}
static void driving(float rpm, float nm) { start(3, true, 6500); P.rpm = rpm; P.request_nm = nm; run(3000); CHECK(fabsf(P.cmd_a) > 5); }

static void t_lose_request(void)
{
    for (int i = 0; i < 3; i++) {
        for (uint32_t phase = 0; phase < 10; phase++) {
            driving(1500, i == 2 ? -30 : 40);
            run(phase);
            while (now % 10 != 3) step();         // just after a 0x115 frame
            if (i == 0) P.drop_115 = true; else if (i == 1) P.corrupt = true; else P.repeat_ctr = true;
            CHECK(ms_to_zero() <= (i == 2 ? 60 : 50));   // the first repeated counter is a new one
            CHECK(V.ct.state == CT_CLOSED);
            P.drop_115 = P.corrupt = P.repeat_ctr = false;
            if (phase) break;
        }
        run(3000);
        CHECK(fabsf(P.cmd_a) > 5);                // comes back by itself
    }
}
static void t_inverter_link_lost(void)
{
    driving(1500, 40);
    P.drop_inv = true; run(60);
    CHECK(on(F_INVERTER_LOST) && V.tq.cmd_nm == 0);
    CHECK(sent_torque() > 30);                    // unknown torque is still reported, not hidden
    CHECK(V.ct.state == CT_CLOSED);
}
static void t_inverter_frozen(void) { driving(1500, 40); P.freeze_inv = true; run(60); CHECK(V.tq.cmd_nm == 0 && on(F_INVERTER_LOST)); }

static void t_inverter_trip_at_speed(void)
{
    start(3, true, 6500);
    P.rpm = 6000; P.kph = 100; P.request_nm = 20; run(2000);
    P.inv_trip = true; run(100);
    CHECK(on(F_INVERTER_TRIPPED) && V.ct.state == CT_CLOSED);
    CHECK(max_limit() == 0);
    run(1000);
    CHECK(sent_torque() < -3);                    // the drag from the diodes is reported
    P.drop_bms = true; run(3000);
    CHECK(on(F_BMS_SILENT) && V.ct.state == CT_CLOSED);       // above 4,000 rpm: opening would free the bus
    P.rpm = 2500; run(3000);
    CHECK(!any_coil());
    P.inv_trip = false; P.rpm = 900; run(3000);
    CHECK(!V.enable);                             // no restart until key-off
}
static void t_trip_cell_high_at_speed(void)
{
    start(3, true, 6500);
    P.rpm = 6000; run(500);
    P.cell_v = 4.25f; run(3000);
    CHECK(on(F_CELL_HIGH) && !any_coil());
}
static void t_charge_refused(void)
{
    start(3, true, 6500);
    P.rpm = 6300; run(500); P.inv_trip = true; run(1000); CHECK(V.ct.state == CT_CLOSED);
    P.bms_chg_w = 0; run(5000);
    CHECK(on(F_CHARGE_REFUSED) && !any_coil());
}
static void t_start_blocked_at_speed(void)
{
    plant_reset(3, true, 6500);
    P.ign = true; run(1000); P.rpm = 900;
    CHECK(run_until(S_READY, 15000));
    P.rpm = 2600; run(8000);
    CHECK(!P.inv_run && V.state == S_READY);
    P.rpm = 1500; CHECK(run_until(S_RUN, 5000));
}
static void t_start_retries(void)
{
    plant_reset(3, true, 3000);
    P.ign = true; P.inv_fail_starts = 3; run(1000); P.rpm = 900;
    CHECK(run_until(S_RUN, 25000));
    plant_reset(3, true, 3000);
    P.ign = true; P.inv_wont_start = true; run(1000); P.rpm = 900; run(30000);
    CHECK(on(F_INVERTER_START) && V.state == S_READY && V.out.dcdc);
}
static void t_settle_time(void)                   // no current until 1.5 s after run mode appears
{
    plant_reset(3, true, 3000);
    P.ign = true; P.mode = MODE_DRIVE; P.request_nm = 50; run(1000); P.rpm = 900;
    while (!P.inv_run) step();
    uint32_t t = 0;
    while (P.cmd_a == 0 && t < 5000) { step(); t++; }
    CHECK(t >= 1500 && t < 2000);
}
static void t_shutdown_at_speed(void)             // R12: zero torque with the inverter on, not gates off
{
    driving(5000, 10);
    P.ign = false; run(2500);
    CHECK(V.enable && P.inv_run && P.cmd_a == 0 && V.ct.state == CT_CLOSED);
    P.rpm = 0;
    CHECK(run_until(S_OFF, 40000));
}
static void t_ima_tx_lost(void)
{
    driving(1500, 40);
    P.ima_no_ack = true; run(180); CHECK(!on(F_CVT_HOLD));
    run(50); CHECK(on(F_CVT_HOLD) && P.cmd_a == 0);
    P.ima_no_ack = false; run(10000); CHECK(P.cmd_a == 0);
}
static void t_no_cell_data(void)
{
    driving(1500, 40);
    P.drop_cells = true; run(700);
    CHECK(on(F_NO_CELL_DATA) && P.cmd_a == 0 && V.ct.state == CT_CLOSED);
    P.drop_cells = false; run(3000);
    CHECK(P.cmd_a > 5);
}
static void t_cvt_lost(void)
{
    driving(1500, 60);
    P.drop_13d = true; run(300);
    CHECK(V.state == S_LIMP); CHECK(V.tq.cmd_nm <= 20.01f && V.tq.cmd_nm > 15);
    P.drop_13d = false; run(4500); CHECK(V.state == S_LIMP);
    run(1500); CHECK(V.state == S_RUN);
}
static void t_mismatch(void)
{
    driving(1500, 60);
    run(3000); CHECK(!on(F_TORQUE_MISMATCH));
    P.torque_error = 0.5f; run(2500);
    CHECK(on(F_TORQUE_MISMATCH) && V.tq.cmd_nm <= 20.01f);
}
static void t_wheel_lock(void)
{
    driving(1500, -30);
    P.wheel_scale0 = 0.2f; run(30);
    CHECK(P.cmd_a == 0);
    P.request_nm = 20; run(1000); CHECK(P.cmd_a > 5);
}
static void t_modes(void)
{
    driving(1500, 40);
    P.mode = MODE_AUTOSTOP; run(20); CHECK(P.cmd_a == 0);
    P.mode = MODE_START; run(100); CHECK(P.cmd_a == 0);
}
static void t_control_stall(void)                 // control loop hung: the interrupt still sends, but zeros the limits
{
    driving(1500, 40);
    can_t f;
    for (uint32_t t = now + 1; t < now + 200; t++) vcu_tx_1ms(&V, t);
    f = P.last[0x141]; CHECK(be16(f.d) == 0 && be16(f.d + 2) == 0);
    f = P.last[0x179]; CHECK(be16(f.d) == 0 && be16(f.d + 2) == 0 && f.d[5] == 3);
}

// ------------------------------------------------------------------ limits
static limits_t lim(int stage, float rpm, float cell, float temp, float dcdc, float cap)
{
    static captur_t b; static oi_t o;
    b = (captur_t){.v = {[B_CELL_MAX] = cell, [B_CELL_MIN] = cell, [B_PACK_V] = cell * 68, [B_TEMP_MIN] = temp, [B_TEMP_MAX] = temp, [B_DIS_LIMIT] = 22000, [B_CHG_LIMIT] = 35000}};
    o = (oi_t){.heatsink_c = 30};
    limits_t l = {0};
    limits_in_t in = {.bms = &b, .inv = &o, .rpm = rpm, .dcdc_w = dcdc, .stage = stage, .torque_cap_nm = cap, .max_rpm = 6500, .bms_limits_ok = true, .allowed = true, .regen_ok = true};
    for (int i = 0; i < 1000; i++) limits_step(&l, &in);
    return l;
}
static void t_limits(void)
{
    limits_t l = lim(1, 800, 3.7f, 20, 1500, 1e6f);
    NEAR(l.max_nm, 20, 0.1f);                                         // comment 5: the DC-DC load doesn't eat the stage limit
    l = lim(1, 2000, 3.7f, 20, 1500, 1e6f); NEAR(l.max_nm * 2000 * RPM_TO_RADS, 2000, 5);
    l = lim(0, 1000, 3.7f, 20, 0, 1e6f); CHECK(l.max_nm == 0 && l.min_nm == 0);
    l = lim(5, 1000, 3.7f, 20, 0, 1e6f); NEAR(l.max_nm, 100, 0.1f);
    l = lim(5, 3000, 3.7f, 20, 1000, 1e6f); NEAR(l.max_nm * 3000 * RPM_TO_RADS, 21000 * 0.8f, 20);
    l = lim(3, 1000, 3.7f, 4, 0, 1e6f); CHECK(l.min_nm == 0 && l.max_nm > 50);
    l = lim(3, 1000, 4.06f, 20, 0, 1e6f); CHECK(l.min_nm == 0);
    l = lim(3, 1000, 3.09f, 20, 0, 1e6f); CHECK(l.max_nm == 0 && l.min_nm < -50);
    l = lim(3, 1000, 3.7f, 50, 0, 1e6f); CHECK(l.max_nm == 0 && l.min_nm == 0);
    l = lim(5, 3000, 3.7f, 45, 0, 1e6f); NEAR(l.discharge_w, 11000, 10);
    l = lim(3, 1000, 3.7f, 20, 0, LIMP_NM); NEAR(l.max_nm, 20, 0.1f);
}
static void t_burst(void)
{
    static captur_t b; static oi_t o;
    b = (captur_t){.v = {[B_CELL_MAX] = 3.7f, [B_CELL_MIN] = 3.7f, [B_PACK_V] = 250, [B_TEMP_MIN] = 20, [B_TEMP_MAX] = 20, [B_DIS_LIMIT] = 25000, [B_CHG_LIMIT] = 35000}};
    limits_t l = {0};
    limits_in_t in = {.bms = &b, .inv = &o, .rpm = 3000, .stage = 5, .torque_cap_nm = 1e6f, .max_rpm = 6500, .bms_limits_ok = true, .allowed = true, .regen_ok = true};
    int over = 0, rest = 0;
    float p = 0;
    for (int i = 0; i < 3000; i++) { limits_step(&l, &in); p = l.max_nm * 3000 * RPM_TO_RADS; in.shaft_w = p; over += p > 10250; }
    CHECK(over >= 990 && over <= 1010); NEAR(p, 10000, 50);
    for (; rest < 9000 && l.max_nm * 3000 * RPM_TO_RADS < 10250; rest++) { limits_step(&l, &in); in.shaft_w = 5000; }
    CHECK(rest > 3500 && rest < 6100);
}
static void t_rpm_cap(void)
{
    start(3, true, 3000);
    P.request_nm = 20; P.rpm = 3100; run(1500); CHECK(P.cmd_a == 0);
    P.rpm = 2000; run(1500); CHECK(P.cmd_a > 5);
}
static void t_pack_hot(void)
{
    driving(1500, 40);
    P.temp_c = 51; run(1500); CHECK(P.cmd_a == 0 && V.ct.state == CT_CLOSED);
    P.temp_c = 61; run(4000); CHECK(!any_coil());
}
static void t_slew(void)
{
    torque_t t = {0};
    torque_command(&t, 100, 100, -100); NEAR(t.cmd_nm, 2, 0.001f);
    t.cmd_nm = 50; torque_command(&t, -50, 100, -100); NEAR(t.cmd_nm, -2, 0.001f);
    t.cmd_nm = 50; torque_command(&t, 10, 100, -100); NEAR(t.cmd_nm, 10, 0.001f);
    t.cmd_nm = 50; torque_command(&t, 100, 5, -100); NEAR(t.cmd_nm, 5, 0.001f);
    t.cmd_nm = -50; torque_command(&t, 0, 100, -100); CHECK(t.cmd_nm == 0);
}
static void t_soc(void)
{
    NEAR(soc_map(20), 24, 0.01f); NEAR(soc_map(30), 42, 0.01f); NEAR(soc_map(35), 52, 0.01f); NEAR(soc_map(80), 74, 0.01f); NEAR(soc_map(100), 80, 0.01f);
    soc_t s = {0};
    soc_step(&s, true, true, 80); NEAR(s.pct, 36, 0);
    soc_step(&s, false, true, 35); NEAR(s.pct, 52, 0.01f);
    for (int i = 0; i < 1000; i++) soc_step(&s, false, true, 80);
    NEAR(s.pct, 53, 0.05f);                 // 0.1 % a second
    soc_step(&s, false, false, 0); NEAR(s.pct, 53, 0.05f);
}
static void t_params(void)
{
    params_t p, q = PARAMS_SAFE;
    uint32_t blank[sizeof(params_t) / 4], w[sizeof(params_t) / 4];
    memset(blank, 0xFF, sizeof blank);
    CHECK(!params_load(&p, blank) && p.stage == 0 && p.commissioning == 1);
    q.stage = 3; memcpy(w, &q, sizeof w); q.crc = stm32_crc32(w, sizeof w / 4 - 1);
    CHECK(params_load(&p, &q) && p.stage == 3);
    q.stage = 5; CHECK(!params_load(&p, &q) && p.stage == 0);
}
static void t_clock_wrap(void)
{
    now = 0xFFFFFFFFu - 14000;
    start(3, true, 3000);
    P.rpm = 1500; P.request_nm = 40;
    run(15000);
    CHECK(V.state == S_RUN && P.cmd_a > 5 && faults_level(&V.faults) == L_OK);
}
static void t_log(void)
{
    driving(1500, 40);
    char b[400];
    int n = vcu_log_line(&V, b, sizeof b, now);
    int commas = 0, want = 0;
    for (char *p = b; *p; p++) commas += *p == ',';
    for (const char *p = VCU_LOG_HEADER; *p; p++) want += *p == ',';
    CHECK(n > 0 && n < 250 && commas == want);
    P.crash = false; run(20);
    CHECK(V.faults.n_log > 0 && vcu_fault_line(&V.faults.log[(V.faults.n_log - 1) % 32], b, sizeof b) < 250);
}

#ifdef BOARD_DUAL
#include "test_dual.h"
#endif

int main(int argc, char **argv)
{
    if (argc > 1 && !strcmp(argv[1], "nimh")) { plant_nimh = plant_mpi = true; argc--; argv++; }
    if (argc > 1 && !strcmp(argv[1], "mpi")) { plant_mpi = true; argc--; argv++; }
#define T(n) {#n, t_##n}
    static const struct { const char *name; void (*f)(void); } ALL[] = {
        T(honda), T(captur), T(inverter_frame), T(motor), T(normal_drive), T(engine_first), T(rev_during_precharge), T(restart_with_engine_turning), T(watchdog_reset),
        T(crank_dip), T(weld_main_p), T(weld_precharge), T(weld_in_use), T(cooling), T(gvret), T(main_p_open), T(bus_short), T(slow_precharge), T(no_bms),
        T(no_inverter), T(interlock_open), T(interlock_glitch), T(crash), T(opening_order), T(lose_request), T(inverter_link_lost),
        T(inverter_frozen), T(inverter_trip_at_speed), T(trip_cell_high_at_speed), T(charge_refused), T(start_blocked_at_speed), T(start_retries),
        T(settle_time), T(shutdown_at_speed), T(ima_tx_lost), T(no_cell_data), T(cvt_lost), T(mismatch), T(wheel_lock), T(modes),
        T(control_stall), T(limits), T(burst), T(rpm_cap), T(pack_hot), T(slew), T(soc), T(params), T(clock_wrap), T(log),
#ifdef BOARD_DUAL
        T(serial_frames), T(blocks), T(dual_params), T(dual_line), T(mode_outputs), T(mini_volts), T(dcdc_link), T(mpi_silent), T(mpi_short), T(mpi_hot),
        T(gates_before_contactors), T(mini_calibration), T(nimh_start), T(nimh_current), T(nimh_limits), T(nimh_soc), T(nimh_sensors_lost), T(nimh_blocks), T(nimh_voltage),
        T(nimh_imbalance), T(nimh_overcharge), T(nimh_overcharge_blind), T(nimh_open_rpm), T(nimh_hot), T(nimh_rev), T(nimh_params),
#endif
    };
    int n = 0;
    for (unsigned i = 0; i < sizeof ALL / sizeof ALL[0]; i++) {
        if (argc > 1 && strcmp(argv[1], ALL[i].name)) continue;
#ifdef BOARD_DUAL
        // these set the Captur's own cell voltages, limits or faults; the nimh_ tests cover the same ground for the stock pack
        if (plant_nimh && strstr(" engine_first rev_during_precharge cooling no_bms inverter_trip_at_speed trip_cell_high_at_speed charge_refused "
                                 "no_cell_data pack_hot blocks gates_before_contactors ", ALL[i].name)) continue;
#endif
        name = ALL[i].name;
        now = 1000;
        ALL[i].f();
        n++;
    }
    printf("%d tests, %d checks, %d failed\n", n, checks, fails);
    return fails != 0;
}
