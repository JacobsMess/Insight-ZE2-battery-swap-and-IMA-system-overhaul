#include "plant.h"

#include <stdio.h>
#include <string.h>

plant_t P;
vcu_t V;
uint32_t now;
bool plant_mpi, plant_nimh;
static vcu_in_t IN;
static params_t par;
#define MPI_SCALE 1.38f

void plant_reset(int stage, bool commissioning, float max_rpm)
{
    P = (plant_t){.ign = false, .interlock = true, .crash = true, .v12 = 12.4f, .cell_v = 3.70f, .cell_spread = 0.01f, .temp_c = 22, .coolant_c = 30,
                  .soc_real = 50, .mode = MODE_IDLE, .wheel_scale0 = 1, .precharge_tau = 300, .bms_dis_w = 22000, .bms_chg_w = 35000,
                  .torque_error = 1};
    par = PARAMS_SAFE;
    par.stage = (uint32_t)stage;
    par.commissioning = commissioning;
    par.max_rpm = max_rpm;
    par.dcdc_mv_per_a = 10;
#ifdef BOARD_DUAL
    par.mpi = plant_mpi;
    par.mpi_v_scale = MPI_SCALE;
    par.nimh = plant_nimh;
    if (plant_nimh) { par.dcdc_mv_per_a = 0; par.report_half_volts = 0; P.cell_v = 1.34f; }
    for (int i = 0; i < 3; i++) P.batt_c[i] = P.temp_c;
    P.gap = 4;
    P.mpi_c = 40; P.dcdc_v_req = 13.4f; P.block_v = 14.4f;
#endif
    uint32_t w[sizeof par / 4];
    memcpy(w, &par, sizeof w);
    par.crc = stm32_crc32(w, sizeof w / 4 - 1);
    vcu_init(&V, &par, false, now);
}

static void rx(uint8_t bus, uint32_t id, bool ext, uint8_t len, const uint8_t *d)
{
    can_t f = {.id = id, .ext = ext, .bus = bus, .len = len, .ms = now};
    memcpy(f.d, d, len);
    vcu_rx(&V, &f);
}

static void honda(uint8_t bus, uint32_t id, uint8_t len, uint8_t *d)
{
    uint8_t c = P.repeat_ctr ? 1 : P.car_ctr;
    if (id != 0x1D0) d[len - 1] = (uint8_t)((d[len - 1] & 0xC0) | (c & 3) << 4);
    d[len - 1] = (uint8_t)((d[len - 1] & 0xF0) | honda_checksum(id, d, len));
    if (P.corrupt) d[1] ^= 0x10;
    rx(bus, id, false, len, d);
}

static void inverter_command(const can_t *f)
{
    uint32_t w[2];
    can_t z = *f;
    z.d[7] = 0;
    memcpy(w, z.d, 8);
    bool ok = f->len == 8 && (uint8_t)stm32_crc32(w, 2) == f->d[7] && f->d[3] >> 4 == 0xA && !(f->d[2] & ~1) &&
              !f->d[4] && !f->d[5] && !f->d[6] && !(P.inv_has && (f->d[3] & 15) == P.inv_ctr);
    if (!ok) { P.bad_cmd++; return; }
    P.inv_ctr = f->d[3] & 15;
    P.inv_has = true;
    P.inv_t_cmd = now;
    P.cmd_a = (int16_t)le16(f->d) * 0.1f;
    P.inv_zero = P.cmd_a == 0 ? P.inv_zero + 1 : P.inv_zero < 10 ? 0 : P.inv_zero;
    bool en = f->d[2] & 1;
    if (!en) P.inv_en_seen0 = true;
    if (en && P.inv_en_seen0 && !P.inv_run) {       // the edge is used up whether or not the start works
        P.inv_en_seen0 = false;
        if (!P.inv_wont_start && P.bus_v > (plant_nimh ? 80 : 190) && P.inv_fail_starts-- <= 0) { P.inv_run = true; P.inv_t_run = now; }
    }
    if (!en && P.rpm < 3000) P.inv_run = false;
    P.inv_en = en;
}

bool can_send(const can_t *f)
{
    if (f->ext) {
        if (f->d[0] != 3 || f->d[1] != 0x22) P.uds_not_read++;
        P.bms_q = *f; P.bms_has = true; P.bms_due = now + 3;
        return true;
    }
    if (P.n_tx[f->id]++ && now - P.last_tx[f->id] > P.max_gap[f->id]) P.max_gap[f->id] = now - P.last_tx[f->id];
    P.last_tx[f->id] = now;
    P.last[f->id] = *f;
    if (f->bus == BUS_IMA && (f->d[f->len - 1] & 15) != honda_checksum(f->id, f->d, f->len)) P.bad_checksum++;
    if (f->bus == BUS_IMA && !P.ima_no_ack) P.t_ack = now;
    if (f->bus == BUS_F) P.sent_f_can++;
    if (f->id == 0x03F && !P.drop_inv) inverter_command(f);
    return true;
}

float sent_torque(void) { return (int16_t)be16(P.last[0x141].d + 4) * 0.02f; }

static void bms_reply(void)
{
    uint16_t did = be16(P.bms_q.d + 2);
    float hi = P.cell_v + P.cell_spread / 2, lo = P.cell_v - P.cell_spread / 2;
    uint32_t v; int len = 2;
    if (P.drop_bms || (P.drop_cells && (did == 0x9007 || did == 0x9009))) return;
    switch (did) {
    case 0x9007: v = (uint32_t)(hi * 1024); break;
    case 0x9009: v = (uint32_t)(lo * 1024); break;
    case 0x900D: v = (uint32_t)(48000 + P.pack_a * 40); len = 4; break;
    case 0x9005: v = (uint32_t)(P.pack_v * 10); break;
    case 0x9006: v = (uint32_t)(P.cell_v * 68 * 1024); len = 4; break;
    case 0x9013: v = (uint32_t)((P.temp_c + 38) * 16 + 0.5f); break;
    case 0x9014: v = (uint32_t)((P.temp_c + 40) * 16 + 0.5f); break;
    case 0x9001: v = (uint32_t)(P.soc_real * 100 + 300); break;
    case 0x901A: v = P.interlock ? 2 : 1; len = 1; break;
    case 0x900F: v = (uint32_t)(P.bms_dis_w / 10); break;
    case 0x900E: v = (uint32_t)(P.bms_chg_w / 10); break;
    case 0x9003: v = 9060; break;
    default: return;
    }
    uint8_t d[8] = {(uint8_t)(3 + len), 0x62, P.bms_q.d[2], P.bms_q.d[3], 0xAA, 0xAA, 0xAA, 0xAA};
    for (int i = 0; i < len; i++) d[4 + i] = (uint8_t)(v >> 8 * (len - 1 - i));
    rx(BUS_PRIV, 0x18DAF1DB, true, 8, d);
}

static void car_messages(void)
{
    uint8_t a[8] = {P.mode, 0, 0, 0, 0, P.rpm > 300, 0x10, 0};
    int16_t t = (int16_t)lroundf(P.request_nm / 0.02f);
    a[1] = (uint8_t)(t >> 8); a[2] = (uint8_t)t;
    uint8_t b[8] = {(uint8_t)((int)P.rpm >> 8), (uint8_t)(int)P.rpm, 0, 100, 4};
    uint8_t c[8] = {0, 0, 0, 0, 0x20, 0x22, 0x2E, 0};
    int k = (int)(P.kph * 100);
    uint8_t s[8] = {(uint8_t)(k >> 8), (uint8_t)k};
    uint8_t e[8] = {0, 0, b[0], b[1], 0};
    P.car_ctr++;
    if (!P.drop_115) honda(BUS_IMA, 0x115, 8, a);
#ifdef BOARD_DUAL
    uint8_t v[3] = {(uint8_t)lroundf(P.dcdc_v_req * 10), 0x40, 0};
    if (!P.drop_115 && now % 40 == 2) { uint8_t c = P.car_ctr; P.car_ctr = (uint8_t)(now / 40); honda(BUS_IMA, 0x24F, 3, v); P.car_ctr = c; }
#endif
    if (!P.drop_17d) { honda(BUS_IMA, 0x17D, 8, b); honda(BUS_F, 0x17C, 8, e); }
    if (!P.drop_13d) honda(BUS_IMA, 0x13D, 8, c);
    honda(BUS_F, 0x158, 8, s);
    uint64_t w = 0;
    for (int i = 0; i < 4; i++) w = w << 15 | (uint64_t)(k * (i ? 1 : P.wheel_scale0));
    w <<= 4;
    uint8_t g[8];
    for (int i = 0; i < 8; i++) g[i] = (uint8_t)(w >> 8 * (7 - i));
    honda(BUS_F, 0x1D0, 8, g);
}

#ifdef BOARD_DUAL
static void send_link(link_t l, uint8_t *b, int len) { frame_close(b, len); for (int i = 0; i < len; i++) vcu_serial(&V, l, b[i], now); }

static void serial_links(void)
{
    const vcu_out_t *o = &V.out;
    if (o->mini_12v && now % 20 == 5 && !P.drop_mpi) {
        static const uint8_t TYPE[4] = {0xF8, 0xE6, 0xCB, 0x99};
        int code = (int)clampf(roundf((P.bus_v / MPI_SCALE - 10) / 0.254f), 0, 1023), t = (int)P.mpi_c + 50, i = (int)(now / 20 % 4);
        uint8_t b[MPI_LEN] = {TYPE[i], (uint8_t)(code >> 3), (uint8_t)((code & 7) << 4 | P.mpi_short)};
        if (i < 2) { b[3] = (uint8_t)(t >> 1); b[4] = (uint8_t)((t & 1) << 6 | (P.mpi_hot && i == 0 ? 8 : 0)); }
        send_link(LINK_MPI, b, MPI_LEN);
    }
    if (o->dcdc_send && now % 10 == 8) { memcpy(P.dcdc_cmd, o->dcdc_frame, DCDC_LEN); P.n_dcdc++; P.t_dcdc_cmd = now; }
    if (o->mini_12v && now % 100 == 13 && !P.drop_dcdc) {
        uint8_t b[DCDC_LEN] = {0x99, (uint8_t)(V.out.dcdc && !P.dcdc_dead ? 0 : 8), 70};
        b[8] = (uint8_t)(V.out.dcdc && !P.dcdc_dead ? 400 / P.bus_v / 0.2f : 0);
        send_link(LINK_DCDC, b, DCDC_LEN);
    }
    if (plant_nimh && now % 130 == 0 && !P.drop_blocks) {
        uint16_t raw[TAPS];
        float tap[9] = {0}, even = P.pack_v;
        for (int i = 0; i < 7; i++) even -= P.weak_v[i];
        for (int i = 0, n = 0; i < 8; i++) tap[i + 1] = tap[i] + (i == P.gap ? 0 : even / 7 + P.weak_v[n++]);
        for (int i = 0; i < TAPS; i++) raw[i] = (uint16_t)lroundf(8192 * 60 / 61.0f + (tap[i < 4 ? i : i + 1] - tap[4]) / (3.3f / 16384 * 61));
        uint8_t b[BLOCK_LEN];
        blocks_encode(raw, b);
        for (int i = 0; i < BLOCK_LEN; i++) vcu_serial(&V, LINK_BLOCKS, b[i], now);
    }
    if (P.blocks_on && now % 130 == 0) {
        uint16_t raw[TAPS];
        for (int i = 0; i < TAPS; i++) raw[i] = (uint16_t)lroundf(8192 * 60 / 61.0f + (float)((i < 4 ? i : i + 1) - 4) * P.block_v / (3.3f / 16384 * 61));
        uint8_t b[BLOCK_LEN];
        blocks_encode(raw, b);
        for (int i = 0; i < BLOCK_LEN; i++) vcu_serial(&V, LINK_BLOCKS, b[i], now);
    }
    static bool gates, main_p;
    if (gates && !o->gates) P.t_gates_off = now;
    if (main_p && !o->coil[COIL_P]) P.t_main_off = now;
    gates = o->gates; main_p = o->coil[COIL_P];
}
#endif

static void put(uint8_t *p, float x) { int16_t v = (int16_t)lroundf(x); p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }

static void inverter_and_pack(void)
{
    const vcu_out_t *o = &V.out;
    if (o->coil[COIL_P] && o->master_enable && !IN.interlock_ok) P.latch = false;
    P.latch = o->master_enable && P.interlock && P.crash;
    bool p = (o->coil[COIL_P] && P.latch && !P.p_stuck_open) || P.weld_p;
    bool pre = (o->coil[COIL_PRE] && P.latch) || P.weld_pre;

    if (P.inv_trip) P.inv_run = false;
    bool timed_out = now - P.inv_t_cmd > 40;
    if (timed_out) P.inv_zero = 0;
    bool switching = P.inv_run && now - P.inv_t_run > 1000;
#ifdef BOARD_DUAL
    if (plant_mpi) switching = switching && o->gates;
#endif
    float want = switching && !timed_out && P.inv_zero >= 10 ? P.cmd_a : 0;
    // the car's own torque, on Honda's current path, with a 15 ms lag
    float a = fabsf(want), iq = a, id = 0;
    for (float nm = 0; nm <= 100 && a > 0; nm += 2) if (motor_amps(nm) >= a) { float x = motor_amps(nm); id = -x * 0.3f * nm / 100; iq = sqrtf(a * a - id * id); break; }
    if (want < 0) iq = -iq;
    P.iq += (iq - P.iq) / 15;
    P.id += (id - P.id) / 15;
    if (!P.inv_run) P.iq = P.id = 0;

    float ocv = P.cell_v * (plant_nimh ? 84 : 68), w = P.rpm * RPM_TO_RADS;
#ifdef BOARD_DUAL
    for (int i = 0; i < 7; i++) ocv += P.weak_v[i];
#endif
    float dcdc = o->dcdc && !P.dcdc_dead && p ? 400 : 0;
    float shaft = motor_nm(P.id, P.iq) * P.torque_error * w, amps = hypotf(P.id, P.iq);
    float elec = P.inv_run ? shaft + (amps > 1 ? motor_loss_w(amps, P.rpm) : 0) : 0;
    float emf = P.rpm * 0.045f;
    if (!P.inv_run && emf > P.bus_v && p) elec = -(emf - P.bus_v) * 60 * 5;
    // stock pack: the winding's inductance limits it to about 100 A
    if (plant_nimh && !P.inv_run && emf > P.bus_v && p) elec = -100 * sqrtf(1 - P.bus_v * P.bus_v / (emf * emf)) * P.bus_v;
    P.pack_a = p ? (elec + dcdc) / ocv : 0;
    P.pack_v = ocv - 0.19f * P.pack_a;
    if (p) {
        if (o->coil[COIL_P] && fabsf(P.pack_v - P.bus_v) > P.close_dv) P.close_dv = fabsf(P.pack_v - P.bus_v);
        P.bus_v = P.pack_v;
    } else if (pre) P.bus_v += (P.short_bus ? 0 : P.pack_v - P.bus_v) / P.precharge_tau;
    else P.bus_v -= P.bus_v / 3000;
    if (!P.inv_run && emf > P.bus_v && !p) P.bus_v = emf;
    P.v12 += ((dcdc > 0 ? 14.2f : 12.4f) - P.v12) / 500;

    bool inv_power = o->inverter_12v;
    float seen_v = P.bus_v;
#ifdef BOARD_DUAL
    if (plant_mpi) { inv_power = o->mini_12v; seen_v = o->mini_udc * 400 * (P.mini_bad_cal ? 0.8f : 1); }   // all it knows is what the VCU gives it
#endif
    if (now % 10 == 7 && inv_power && !P.drop_inv) {
        uint8_t d[8] = {P.inv_run ? 1 : 0};
        put(d + 1, seen_v * 10);
        put(d + 3, P.inv_run ? P.rpm : 0);
        d[5] = 40 + 35; d[6] = 40 + 30;
        rx(BUS_PRIV, 0x190, false, 8, d);
        uint8_t e[8];
        put(e, P.iq * 10); put(e + 2, P.id * 10);
        static uint16_t frozen;
        uint16_t s = (uint16_t)(P.inv_ctr | (P.inv_run ? OI_ENABLED : 0) | (timed_out || P.inv_zero < 10 ? OI_NOT_READY : 0) | (P.inv_has ? OI_HAS_FRAME : 0));
        if (P.freeze_inv) s = frozen; else frozen = s;
        e[4] = (uint8_t)s; e[5] = 0; e[6] = e[7] = 0;
        rx(BUS_PRIV, 0x19A, false, 8, e);
    }
}

void step(void)
{
    now++;
    vcu_tx_1ms(&V, now);
    vcu_poll_bms(&V, now);
    if (now % 10 == 2 && P.ign) car_messages();
    if (P.bms_has && now >= P.bms_due) { P.bms_has = false; bms_reply(); }
    inverter_and_pack();
#ifdef BOARD_DUAL
    serial_links();
#endif
    if (now % 10 == 8) {
        const vcu_out_t *o = &V.out;
        IN = (vcu_in_t){.ignition = P.ign, .interlock_ok = P.interlock, .crash_ok = P.crash, .v12 = P.v12,
                        .coil_supply_v = P.latch ? P.v12 : 0,
                        .coil_a = {[COIL_P] = o->coil[COIL_P] && P.latch ? 0.53f : 0, [COIL_PRE] = o->coil[COIL_PRE] && P.latch ? 0.21f : 0},
                        .dcdc_mv = 1667 + (V.out.dcdc && !P.dcdc_dead ? 400 * 0.85f / P.v12 * 10 : 0), .coolant_c = P.coolant_c,
                        .ima_tx_age_ms = now - P.t_ack};
#ifdef BOARD_DUAL
        if (plant_nimh) {
            IN.coolant_c = -40;
            IN.dcdc_mv = 0;
            IN.nimh = (nimh_in_t){.normal_mv = P.no_sensor_5v ? 0 : 1680 + P.pack_a * 6.667f, .fine_mv = P.no_sensor_5v ? 0 : clampf(1655 + P.pack_a * 33.33f + P.fine_wrong * 500, 0, 3300),
                                  .temp_c = {P.batt_c[0], P.batt_c[1], P.batt_c[2]}};
        }
#endif
        vcu_control(&V, &IN, now);
    }
}

void run(uint32_t ms) { while (ms--) step(); }
bool run_until(state_t s, uint32_t ms)
{
    while (ms-- && V.state != s) step();
    return V.state == s;
}
