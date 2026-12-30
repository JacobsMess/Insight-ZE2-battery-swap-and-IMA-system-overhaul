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
