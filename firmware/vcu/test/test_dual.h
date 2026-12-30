// Tests for the dual-mode board only. Included by test_main.c; run in both modes.
static void feed(link_t l, const char *hex)
{
    uint8_t d[BLOCK_LEN];
    frame(hex, d);
    for (size_t i = 0; i < strlen(hex) / 2; i++) vcu_serial(&V, l, d[i], now);
}

static void t_serial_frames(void)
{
    plant_reset(0, true, 3000);
    // the two DC-DC frames worked out from the battery ECU's code
    uint8_t b[DCDC_LEN], want[DCDC_LEN];
    dcdc_command(13.9f, true, b); frame("872700000000000000000052", want); CHECK(!memcmp(b, want, 12));
    dcdc_command(13.9f, false, b); frame("876700000000000000000012", want); CHECK(!memcmp(b, want, 12));
    dcdc_command(99, true, b); CHECK(b[1] == 63);

    // 0x99 + 0x01 + 0x05 + 0x0A = 0xA9, so the checksum is 0x57. 128 + 5 - 40 = 93 C, 2.0 A
    feed(LINK_DCDC, "99010500000000000A000057");
    CHECK(V.dcdc.t.seen && !V.dcdc.deaf && !V.dcdc.off && !V.dcdc.fault); NEAR(V.dcdc.temp_c, 93, 0); NEAR(V.dcdc.hv_a, 2, 0.001f);
    feed(LINK_DCDC, "990A05000000000000000058");
    CHECK(V.dcdc.deaf && V.dcdc.off); NEAR(V.dcdc.temp_c, -35, 0);
    dcdc_t before = V.dcdc;
    feed(LINK_DCDC, "990005000000000000000058");                 // bad checksum
    CHECK(V.dcdc.deaf && V.dcdc.rx.bad == before.rx.bad + 1);

    // 0xF8 + 0x32 + 0x40 + 0x2D + 0x40 = 0x1D7, so 0x29. Code 50 x 8 + 4 = 404: 112.6 V. 0x2D x 2 + 1 - 50 = 41 C
    feed(LINK_MPI, "F832402D4029");
    CHECK(V.mpi.volts_ok && V.mpi.temp_seen && V.mpi.status == 0); NEAR(V.mpi.volts, 112.616f, 0.001f); NEAR(V.mpi.temp_c, 41, 0);
    feed(LINK_MPI, "F832F8322D4048");                            // a frame cut short, then what looks like a new one
    CHECK(V.mpi.rx.bad > 0);
    feed(LINK_MPI, "F87F70000019");                              // top of its range: 269.8 V or anything above
    CHECK(!V.mpi.volts_ok);
    feed(LINK_MPI, "E63240000226");                              // internal fault: voltage not trusted
    CHECK(!V.mpi.volts_ok && V.mpi.faults == 1 && V.mpi.status == 0x20);
    feed(LINK_MPI, "E63240000028");
    CHECK(V.mpi.volts_ok && V.mpi.faults == 1);
    now += MPI_FAULT_CLEAR_MS + 1;
    feed(LINK_MPI, "E63240000028");
    CHECK(V.mpi.faults == 0);

    // 0x24F from the 1 December log: 13.9 V, run
    honda_rx_t h = {0};
    can_t f = {.id = 0x24F, .bus = BUS_IMA, .len = 3};
    frame("8B4039", f.d); CHECK(honda_rx(&h, &f) && h.dcdc_run); NEAR(h.dcdc_v, 13.9f, 0.001f);
    frame("8B400C", f.d); CHECK(honda_rx(&h, &f));
    frame("8C401B", f.d); CHECK(!honda_rx(&h, &f));
}

static void t_blocks(void)
{
    plant_reset(0, true, 3000);
    P.blocks_on = true;
    run(300);
    for (int i = 0; i < TAPS; i++) NEAR(V.blocks.block_v[i], 14.4f, 0.02f);
    NEAR(V.blocks.pack_v, 8 * 14.4f, 0.02f);
    P.block_v = -14.4f; run(300);                                 // pack the other way round
    NEAR(V.blocks.block_v[3], -14.4f, 0.02f); NEAR(V.blocks.pack_v, 115.2f, 0.02f);
    // resistors 1 % out, then calibrated: plug out gives the zero, one meter reading gives the gain
    float open[TAPS], gain[TAPS];
    uint16_t raw[TAPS];
    for (int i = 0; i < TAPS; i++) {
        float up = 100 * (i & 1 ? 1.01f : 0.99f), dn = 100, top = 3000 * (i & 2 ? 1.01f : 0.99f);
        float half = dn / (up + dn), par = up * dn / (up + dn);
        open[i] = roundf(16384 * half);
        float at50 = 16384 * (half * top + 50 / 3.3f * par) / (top + par);
        gain[i] = 50 / (at50 - open[i] * (60 / 61.0f));
        float v = (float)((i < 4 ? i : i + 1) - 4) * 16;
        raw[i] = (uint16_t)lroundf(16384 * (half * top + v / 3.3f * par) / (top + par));
    }
    uint8_t b[BLOCK_LEN];
    blocks_encode(raw, b);
    blocks_t bl = {0};
    for (int i = 0; i < BLOCK_LEN; i++) blocks_byte(&bl, open, gain, b[i], now);
    CHECK(bl.t.seen);
    for (int i = 0; i < TAPS; i++) NEAR(bl.block_v[i], 16, 0.1f);
    b[5] ^= 1;
    bl = (blocks_t){0};
    for (int i = 0; i < BLOCK_LEN; i++) blocks_byte(&bl, open, gain, b[i], now);
    CHECK(!bl.t.seen);
}

static void t_dual_params(void)
{
    params_t p, q = PARAMS_SAFE;
    uint32_t w[sizeof(params_t) / 4];
#define LOAD (memcpy(w, &q, sizeof w), q.crc = stm32_crc32(w, sizeof w / 4 - 1), params_load(&p, &q))
    CHECK(LOAD && !p.mpi && p.mpi_v_scale == 1);
    q.mpi = 1; q.mpi_v_scale = 1.38f; CHECK(LOAD && p.mpi);
    q.mpi_v_scale = 0; CHECK(!LOAD && !p.mpi);
    q = PARAMS_SAFE; q.tap_gain[3] = NAN; CHECK(!LOAD);
    q = PARAMS_SAFE; q.magic = 0x32554356; CHECK(!LOAD);          // v0.2's settings
}

static void t_dual_line(void)
{
    start(1, true, 3000);
    P.blocks_on = true; P.block_v = -99.99f / 4; run(300);
    char b[400];
    int n = vcu_dual_line(&V, b, sizeof b, 0xFFFFFFF0u), commas = 0, want = 0;
    for (char *p = b; *p; p++) commas += *p == ',';
    for (const char *p = VCU_DUAL_HEADER; *p; p++) want += *p == ',';
    CHECK(n > 0 && n < 250 && commas == want && strlen(VCU_DUAL_HEADER) < 250);
}

static void t_mode_outputs(void)
{
    start(3, true, 3000);
    P.rpm = 1500; P.request_nm = 40; run(5000);
    const vcu_out_t *o = &V.out;
    CHECK(V.state == S_RUN && P.cmd_a > 5 && sent_torque() > 5);
    CHECK(o->inverter_12v == !plant_mpi && o->mini_12v == plant_mpi && o->gates == plant_mpi && o->cooling);
    CHECK(plant_mpi ? P.n_dcdc > 100 : P.n_dcdc == 0);
    P.ign = false; P.rpm = 0;
    CHECK(run_until(S_OFF, 60000));
    run(20);
    CHECK(!o->inverter_12v && !o->mini_12v && !o->gates && !o->cooling && o->mini_udc == 0);
}

static void t_mini_volts(void)
{
    if (!plant_mpi) return;
    start(3, true, 3000);
    run(500);
    NEAR(V.out.mini_udc * 400, P.bus_v, 1);
    NEAR(V.inv.bus_v, P.bus_v, 1);                                // 0x111, the contactor checks and the torque check use this
    // the table the OI mini turns the voltage back into degrees with: 3044 at 40 C, 3282 at 90 C
    NEAR(V.out.mini_tmphs * 4095, 3044, 5);
    P.mpi_c = 90; run(500);
    NEAR(V.out.mini_tmphs * 4095, 3282, 5);
}

static void t_dcdc_link(void)
{
    if (!plant_mpi) return;
    start(3, true, 3000);
    run(1000);
    CHECK(P.dcdc_cmd[1] == 34);                                   // 13.4 V, run: the PCM's request
    NEAR(V.dcdc_w, 400, 60);
    P.drop_115 = true; run(500);
    CHECK(P.dcdc_cmd[1] == 39);                                   // request lost: 13.9 V, run
    P.drop_115 = false; P.dcdc_v_req = 25; run(500);
    CHECK(P.dcdc_cmd[1] == 46);                                   // held to 14.6 V
    P.drop_dcdc = true; run(3000);
    CHECK(on(F_DCDC_LINK) && V.state == S_RUN && (P.last[0x179].d[6] & 0x10));      // a warning, as with the stock MCM
    P.ign = false; P.rpm = 0; run(1200);
    while (V.state == S_SHUTDOWN && V.out.dcdc) step();
    run(60);
    CHECK(P.dcdc_cmd[1] & 0x40);
}

static void t_mpi_silent(void)
{
    if (!plant_mpi) return;
    start(3, true, 3000);
    P.rpm = 1500; P.request_nm = 40; run(5000);
    CHECK(P.cmd_a > 5);
    P.drop_mpi = true; run(700);
    CHECK(on(F_MPI_LOST) && P.cmd_a == 0 && V.ct.state == CT_CLOSED);
    NEAR(V.out.mini_udc * 400, P.pack_v, 3);                      // the pack's voltage stands in
    P.drop_mpi = false; run(5000);
    CHECK(!on(F_MPI_LOST) && P.cmd_a > 5);
    // never heard: the contactors stay open
    plant_reset(3, true, 3000);
    P.drop_mpi = true; P.ign = true; run(20000);
    CHECK(on(F_WAKE_TIMEOUT) && !any_coil() && V.out.mini_udc == 0);
}

static void t_mpi_short(void)
{
    if (!plant_mpi) return;
    start(3, true, 3000);
    P.rpm = 1500; P.request_nm = 40; run(5000);
    P.mpi_short = true; run(200);
    CHECK(!on(F_MPI_FAULT) && V.out.gates);                       // Honda also waits for 31 frames
    run(600);
    CHECK(on(F_MPI_FAULT) && !V.out.gates && P.cmd_a == 0);
    P.mpi_short = false; run(30000);
    CHECK(on(F_MPI_FAULT) && !V.out.gates);
    P.ign = false; P.rpm = 0;
    CHECK(run_until(S_OFF, 60000) && !on(F_MPI_FAULT));
}

static void t_mpi_hot(void)
{
    if (!plant_mpi) return;
    start(3, true, 3000);
    P.rpm = 1500; P.request_nm = 40; run(5000);
    CHECK(P.cmd_a > 5);
    P.mpi_hot = true; run(500);
    CHECK(P.cmd_a == 0 && V.lim.max_nm == 0 && V.out.fan == 1);
}

static void t_gates_before_contactors(void)
{
    if (!plant_mpi) return;
    for (int i = 0; i < 4; i++) {
        start(3, true, 6500);
        P.rpm = i & 1 ? 5000 : 1500; P.request_nm = 40; run(3000);
        CHECK(V.out.gates);
        if (i < 2) P.crash = false; else P.temp_c = 65;           // dropped at once, or opened in sequence
        run(8000);
        CHECK(!V.out.gates && !V.out.coil[COIL_P] && P.t_gates_off <= P.t_main_off);
    }
}

static void t_mini_calibration(void)
{
    if (!plant_mpi) return;
    plant_reset(3, true, 3000);
    run(100);
    P.mini_bad_cal = true; P.ign = true; run(1000); P.rpm = 900;
    P.request_nm = 40; P.mode = MODE_DRIVE;
    run(15000);
    CHECK(on(F_MINI_BUS_V) && P.cmd_a == 0);
}

// ------------------------------------------------------------------ Honda's own pack
#define NIMH_ONLY if (!plant_nimh) return

static void nimh_drive(float nm)
{
    start(3, false, 3000);
    P.rpm = 1500; P.request_nm = nm; run(4000);
}

static void t_nimh_start(void)
{
    NIMH_ONLY;
    nimh_drive(30);
    CHECK(V.state == S_RUN && faults_level(&V.faults) == L_OK && !V.out.bms_12v);
    NEAR(sent_torque(), 30, 1.5f);
    NEAR(V.bms.v[B_PACK_V], P.pack_v, 1);
    NEAR(V.bms.v[B_CURRENT], P.pack_a, 0.5f);                    // sensor zeros are 13 and 12 mV out in the model
    CHECK(P.pack_a > 30 && V.soc.pct > 50 && V.soc.pct < 65);
    NEAR(be16(P.last[0x231].d + 2) * 0.01f, V.nimh.soc, 0.05f);
    CHECK((int16_t)be16(P.last[0x179].d + 2) <= 9500 && (int16_t)be16(P.last[0x179].d) >= -8700);
    P.request_nm = -30; run(3000);
    CHECK(P.pack_a < -10 && V.bms.v[B_CURRENT] < -10);
}

static void t_nimh_current(void)
{
    NIMH_ONLY;
    nimh_t n = {0}; captur_t b = {0}; blocks_t bl = {0};
    nimh_in_t in = {1680, 1650, {20, 20, 20}};
    nimh_step(&n, &in, &bl, false, &b, 10);
    CHECK(!b.t[B_CURRENT].seen);                                  // no zero yet
    for (uint32_t t = 20; t < 600; t += 10) nimh_step(&n, &in, &bl, true, &b, t);
    NEAR(b.v[B_CURRENT], 0, 0.05f);
    in.normal_mv += 20 * 6.667f; in.fine_mv += 20 * 33.33f; nimh_step(&n, &in, &bl, false, &b, 600);
    NEAR(b.v[B_CURRENT], 20, 0.05f);
    in.normal_mv = 1680 - 90 * 6.667f; in.fine_mv = 0; nimh_step(&n, &in, &bl, false, &b, 610);
    NEAR(b.v[B_CURRENT], -90, 0.05f);                             // past the fine range
    in.normal_mv = 1680 + 5 * 6.667f; in.fine_mv = 0; nimh_step(&n, &in, &bl, false, &b, 620);
    CHECK(b.t[B_CURRENT].ms == 610);                              // the ranges disagree
    in.normal_mv = 0; nimh_step(&n, &in, &bl, false, &b, 630);
    CHECK(b.t[B_CURRENT].ms == 610);                              // no 5 V
    n = (nimh_t){0}; b = (captur_t){0};
    in = (nimh_in_t){1400, 1650, {20, 20, 20}};
    for (uint32_t t = 20; t < 900; t += 10) nimh_step(&n, &in, &bl, true, &b, t);
    CHECK(!b.t[B_CURRENT].seen);                                  // too far out to be a zero
}

// one pass of the pack on its own, at rest or at a current
static nimh_t N; static captur_t NB;
static void pack_pass(float soc, float t0, float t2, float block, float amps)
{
    float open[TAPS], gain[TAPS]; uint8_t b[BLOCK_LEN]; uint16_t raw[TAPS]; blocks_t bl = {0};
    for (int i = 0; i < TAPS; i++) { open[i] = 8192; gain[i] = 3.3f / 16384 * 61; raw[i] = (uint16_t)lroundf(8192 * 60 / 61.0f + (float)((i < 3 ? i : i < 4 ? 3 : i) - 3) * block / gain[i]); }
    blocks_encode(raw, b);
    for (int i = 0; i < BLOCK_LEN; i++) blocks_byte(&bl, open, gain, b[i], 1000);
    N = (nimh_t){.zero_normal = 1667, .zero_fine = 1667, .zero_n = NIMH_ZERO_SAMPLES, .soc = soc, .soc_started = true, .seen_full = true, .seen_empty = true,
                 .t_full = 1000, .t_empty = 1000, .t_imbalance = 1000};
    NB = (captur_t){0};
    nimh_step(&N, &(nimh_in_t){1667 + amps * 6.667f, 1667 + amps * 33.33f, {t0, 25, t2}}, &bl, false, &NB, 1000);
}
static void t_nimh_limits(void)
{
    NIMH_ONLY;
    // points read off Honda's tables 0x102B0 and 0x102EC
    pack_pass(60, 25, 25, 15.6f, 0); NEAR(N.dis_w, 9500, 5); NEAR(N.chg_w, 8700, 5);
    pack_pass(35, 25, 25, 15.6f, 0); NEAR(N.dis_w, 8200, 5);
    pack_pass(22, 25, 25, 15.6f, 0); NEAR(N.dis_w, 0, 5); NEAR(N.chg_w, 8700, 5);
    pack_pass(80, 25, 25, 15.6f, 0); NEAR(N.chg_w, 0, 5); NEAR(N.dis_w, 9500, 5);
    pack_pass(79, 25, 25, 15.6f, 0); NEAR(N.chg_w, 4000, 5);
    pack_pass(60, 0, 25, 15.6f, 0); NEAR(N.dis_w, 3700, 5); NEAR(N.chg_w, 3400, 5);          // coldest sensor
    pack_pass(60, 25, 50, 15.6f, 0); NEAR(N.dis_w, 5350, 5); NEAR(N.chg_w, 1200, 5);         // hottest sensor
    pack_pass(60, 25, 55, 15.6f, 0); NEAR(N.dis_w, 1200, 5); NEAR(N.chg_w, 0, 5);
    pack_pass(60, 25, 60, 15.6f, 0); NEAR(N.dis_w, 0, 5);
    pack_pass(60, -30, 25, 15.6f, 0); NEAR(N.dis_w, 0, 5); NEAR(N.chg_w, 0, 5);
    // block voltage: Honda's limits at 25 C are 17.32 V at no current and 13.78 V at 15 A
    pack_pass(60, 25, 25, 17.07f, 0); NEAR(N.chg_w, 4350, 150); NEAR(N.dis_w, 9500, 5);
    pack_pass(60, 25, 25, 17.4f, 0); NEAR(N.chg_w, 0, 5);
    pack_pass(60, 25, 25, 14.03f, 15); NEAR(N.dis_w, 4750, 300);
    pack_pass(60, 25, 25, 13.7f, 15); NEAR(N.dis_w, 0, 5);
    pack_pass(60, 25, 25, 11.9f, 100); CHECK(N.dis_w == 0);                                 // pack under 84 V
    // never above Honda's figure anywhere
    for (int t = -45; t <= 70; t += 5) for (int s = 0; s <= 100; s += 5) {
        pack_pass((float)s, (float)t, 25, 15.6f, 0);
        CHECK(N.dis_w >= 0 && N.dis_w <= 9500 && N.chg_w >= 0 && N.chg_w <= 8700 && (s > 22 || N.dis_w == 0) && (s < 80 || N.chg_w == 0));
    }
}

static void t_nimh_soc(void)
{
    NIMH_ONLY;
    nimh_drive(20);
    float s0 = V.nimh.soc, as = 0;
    for (int i = 0; i < 60000; i++) { step(); as += P.pack_a * 0.001f; }
    CHECK(as > 500);
    NEAR(s0 - V.nimh.soc, as / 117, 0.15f);                       // 1 % = 117 A s
    // stops at 28 % until the pack has been seen empty: seen_empty needs 25 s of the voltage limit holding discharge at zero
    for (int i = 0; i < 60 && V.nimh.soc > 28; i++) run(10000);
    NEAR(V.nimh.soc, 28, 0.01f); CHECK(!V.nimh.seen_empty);
    P.cell_v = 1.05f; run(40000);
    CHECK(V.nimh.seen_empty && V.nimh.soc <= 25.01f && V.lim.discharge_w <= 3300);
}

static void t_nimh_sensors_lost(void)
{
    NIMH_ONLY;
    nimh_drive(30); CHECK(P.cmd_a > 5);
    P.no_sensor_5v = true; run(100); CHECK(P.cmd_a == 0 && V.lim.discharge_w == 0);         // no current reading
    P.no_sensor_5v = false; run(4000); CHECK(P.cmd_a > 5);
    P.batt_c[1] = -273; run(100); CHECK(P.cmd_a == 0);                                     // broken temperature wire
    P.batt_c[1] = 22; run(4000); CHECK(P.cmd_a > 5);
    P.drop_blocks = true; run(600); CHECK(P.cmd_a == 0 && V.ct.state == CT_CLOSED);
    run(3000); CHECK(on(F_BMS_SILENT) && !any_coil());
    // and none of them lets the contactors close
    for (int i = 0; i < 4; i++) {
        plant_reset(3, false, 3000);
        P.no_sensor_5v = i == 0; P.batt_c[2] = i == 1 ? 140 : 22; P.drop_blocks = i == 2; P.fine_wrong = i == 3;
        P.ign = true;
        for (int k = 0; k < 20000; k++) { step(); if (any_coil()) break; }
        CHECK(!any_coil() && V.state == S_FAULT);
    }
}

static void t_nimh_blocks(void)
{
    NIMH_ONLY;
    for (int gap = 0; gap < 8; gap++) {                           // wherever the empty pair of taps turns out to be
        plant_reset(1, true, 3000);
        P.gap = gap; P.ign = true;
        CHECK(run_until(S_READY, 20000));
        NEAR(V.bms.v[B_PACK_V], P.pack_v, 1);
    }
    plant_reset(1, true, 3000);
    P.weak_v[2] = -14; P.ign = true; run(20000);                   // a tap off: two pairs near zero
    CHECK(V.state == S_FAULT && V.ct.state == CT_OPEN);
}

static void t_nimh_voltage(void)
{
    NIMH_ONLY;
    nimh_drive(30);
    P.weak_v[3] = -6; run(1000);                                  // 9.9 V: one block nearly flat
    CHECK(on(F_CELL_LOW) && !any_coil());
    nimh_drive(-30);
    CHECK(P.pack_a < -10);
    P.cell_v = 1.55f; run(2000);
    CHECK(V.lim.charge_w == 0 && P.cmd_a == 0);
    P.cell_v = 1.70f; run(1000);
    CHECK(on(F_CELL_HIGH) && !any_coil());
}

static void t_nimh_imbalance(void)
{
    NIMH_ONLY;
    nimh_drive(30);
    P.weak_v[3] = -0.4f; run(2000); CHECK(P.cmd_a > 5);            // inside Honda's allowance, about 0.6 V
    P.weak_v[3] = -1.0f; run(1000); CHECK(P.cmd_a == 0 && V.nimh.imbalance && V.ct.state == CT_CLOSED);
    P.weak_v[3] = -0.4f; run(2000); CHECK(P.cmd_a == 0);
    P.weak_v[3] = 0; run(4000); CHECK(P.cmd_a > 5);
}

// The motor's voltage passes a 110 V pack's at about 2,300 rpm, so a dead inverter charges it through the diodes.
// Opening the contactors at 6,000 rpm would put about 270 V on the MPI and the DC-DC.
static void overcharging(float rpm)
{
    nimh_drive(0);
    P.rpm = rpm; run(1000);
    CHECK(V.ct.state == CT_CLOSED && !on(F_CHARGE_REFUSED));
    P.inv_trip = true; run(2500);
    CHECK(on(F_CHARGE_REFUSED) && V.ct.state == CT_CLOSED && !V.out.gates && P.bus_v < 150);
    CHECK(V.lim.charge_w == 0 && V.lim.discharge_w == 0 && P.cmd_a == 0);
}

static void t_nimh_overcharge(void)
{
    NIMH_ONLY;
    overcharging(6000);
    P.rpm = 1500; run(5000);                                       // slowing down ends the charging: still closed, still no torque
    CHECK(V.ct.state == CT_CLOSED && on(F_CHARGE_REFUSED) && P.cmd_a == 0);
    P.rpm = 6000; run(5000); CHECK(V.ct.state == CT_CLOSED);
    run(30000); CHECK(V.over_open && !any_coil());                 // too much in all
}

static void t_nimh_overcharge_blind(void)
{
    NIMH_ONLY;
    overcharging(6000);
    P.drop_blocks = true; run(1500); CHECK(V.ct.state == CT_CLOSED);
    run(2500); CHECK(!any_coil());
    overcharging(6000);
    P.batt_c[0] = -273; run(4500); CHECK(!any_coil());
    overcharging(6000);
    P.cell_v = 1.70f; run(1500); CHECK(on(F_CELL_HIGH) && !any_coil());
    overcharging(6000);
    P.batt_c[1] = 66; run(1500); CHECK(on(F_PACK_HOT) && !any_coil());
}

static void t_nimh_open_rpm(void)
{
    NIMH_ONLY;
    nimh_drive(0);
    P.rpm = 3500; P.drop_blocks = true; run(3000);
    CHECK(on(F_BMS_SILENT) && V.ct.state == CT_CLOSED);
    P.rpm = 2900; run(1500); CHECK(!any_coil());
    overcharging(6000);
    P.ign = false; P.drop_17d = false; run(1500);
    CHECK(V.ct.state == CT_CLOSED);                                // key-off at speed waits for the engine as well
    P.rpm = 0; CHECK(run_until(S_OFF, 40000) && !any_coil());
}

static void t_nimh_hot(void)
{
    NIMH_ONLY;
    nimh_drive(30);
    CHECK(V.out.fan == 0);
    P.batt_c[1] = 35; run(500); CHECK(V.out.fan > 0.2f && V.out.fan <= 1);
    P.batt_c[1] = 61; run(500); CHECK(P.cmd_a == 0 && V.ct.state == CT_CLOSED && V.out.fan == 1);
    P.batt_c[1] = 66; run(2000); CHECK(on(F_PACK_HOT) && !any_coil());
}

static void t_nimh_rev(void)
{
    NIMH_ONLY;
    plant_reset(1, true, 3000);
    P.ign = true; P.rpm = 1500; run(12000);
    CHECK(!any_coil() && !on(F_CHECK_FAILED));                     // too fast to rule out a weld: waits
    V.faults.latched = 0; P.rpm = 900;
    CHECK(run_until(S_PRECHARGE, 15000));
    run(200); P.rpm = 6000; run(3000);
    CHECK(!V.out.coil[COIL_P] && !on(F_CONTACTOR));
    P.rpm = 900;
    CHECK(run_until(S_READY, 25000) && P.close_dv < 8);
}

static void t_nimh_params(void)
{
    params_t p, q = PARAMS_SAFE;
    uint32_t w[sizeof(params_t) / 4];
    q.nimh = 1; q.report_half_volts = 0; CHECK(!LOAD && !p.nimh);  // Yaris inverter
    q.mpi = 1; CHECK(LOAD && p.nimh);
    q.report_half_volts = 1; CHECK(!LOAD);
    q.report_half_volts = 0; q.dcdc_mv_per_a = 10; CHECK(!LOAD);
}
