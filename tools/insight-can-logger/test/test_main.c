// Host tests for the pure-C parts: GVRET protocol, MCP2515 bit timing, bus diagnosis, crystal search, the inline
// overrides and the GUI control protocol.  make -C test
#include <stdio.h>
#include <string.h>
#include "ctrl.h"
#include "diag.h"
#include "gvret.h"
#include "mcp2515_timing.h"
#include "rewrite.h"

static int fails;
#define CHECK(c, msg)                                                   \
    do {                                                                \
        if (!(c)) {                                                     \
            printf("FAIL %s:%d %s\n", __func__, __LINE__, msg);         \
            fails++;                                                    \
        }                                                               \
    } while (0)

static const uint32_t RATES[2] = {500000, 500000};

// feed a byte string; collect all replies and the last non-NONE event
static gvret_event_t feed(gvret_t *g, const uint8_t *in, size_t n, uint8_t *out, size_t *out_n)
{
    gvret_event_t last = GVRET_EV_NONE;
    *out_n = 0;
    for (size_t i = 0; i < n; i++) {
        uint8_t r[32];
        size_t rn;
        gvret_event_t e = gvret_feed(g, in[i], 0x11223344, r, &rn);
        memcpy(out + *out_n, r, rn);
        *out_n += rn;
        if (e != GVRET_EV_NONE) last = e;
    }
    return last;
}

static void test_encode_std_and_ext(void)
{
    can_frame_t f = {.ts_us = 0x01020304, .id = 0x115, .bus = 1, .ext = 0, .len = 3, .data = {0xAA, 0xBB, 0xCC}};
    uint8_t o[GVRET_FRAME_MAX];
    size_t n = gvret_encode_frame(&f, o);
    const uint8_t want[] = {0xF1, 0x00, 0x04, 0x03, 0x02, 0x01, 0x15, 0x01, 0x00, 0x00, 0x13, 0xAA, 0xBB, 0xCC, 0x00};
    CHECK(n == sizeof want && memcmp(o, want, n) == 0, "standard frame layout");

    can_frame_t e = {.ts_us = 0, .id = 0x18DAF1DB, .bus = 0, .ext = 1, .len = 8};
    n = gvret_encode_frame(&e, o);
    CHECK(n == GVRET_FRAME_MAX, "8-byte frame is the largest");
    CHECK(o[6] == 0xDB && o[7] == 0xF1 && o[8] == 0xDA && o[9] == (0x18 | 0x80), "extended id has bit 31 set");
    CHECK(o[10] == 0x08, "len 8, bus 0");
}

static void test_savvycan_handshake(void)
{
    gvret_t g;
    gvret_init(&g, RATES);
    uint8_t out[256];
    size_t n;

    const uint8_t bin[] = {0xE7, 0xE7};
    CHECK(feed(&g, bin, 2, out, &n) == GVRET_EV_BINARY_MODE && n == 0, "E7 selects binary mode, no reply");

    const uint8_t nb[] = {0xF1, 0x0C};
    feed(&g, nb, 2, out, &n);
    CHECK(n == 3 && out[2] == 2, "two buses");

    const uint8_t prm[] = {0xF1, 0x06};
    feed(&g, prm, 2, out, &n);
    const uint8_t want_prm[] = {0xF1, 0x06, 0x11, 0x20, 0xA1, 0x07, 0x00, 0x11, 0x20, 0xA1, 0x07, 0x00};
    CHECK(n == sizeof want_prm && memcmp(out, want_prm, n) == 0, "bus params: enabled + listen-only, 500k");

    const uint8_t inf[] = {0xF1, 0x07};
    feed(&g, inf, 2, out, &n);
    CHECK(n == 8 && out[1] == 0x07, "device info");

    const uint8_t ka[] = {0xF1, 0x09};
    feed(&g, ka, 2, out, &n);
    CHECK(n == 4 && out[2] == 0xDE && out[3] == 0xAD, "keep-alive DE AD");

    const uint8_t ts[] = {0xF1, 0x01};
    feed(&g, ts, 2, out, &n);
    CHECK(n == 6 && out[2] == 0x44 && out[5] == 0x11, "time sync returns now, little-endian");

    const uint8_t ext[] = {0xF1, 0x0D};
    feed(&g, ext, 2, out, &n);
    CHECK(n == 17, "extended buses: 15 bytes");
}

static void test_setup_canbus(void)
{
    gvret_t g;
    gvret_init(&g, RATES);
    uint8_t out[64];
    size_t n;
    // bus 0: flags + enable + 250k; bus 1: flags, disabled
    uint32_t w0 = 0x80000000u | 0x40000000u | 250000, w1 = 0x80000000u | 500000;
    uint8_t m[10] = {0xF1, 0x05, w0, w0 >> 8, w0 >> 16, w0 >> 24, w1, w1 >> 8, w1 >> 16, w1 >> 24};
    CHECK(feed(&g, m, sizeof m, out, &n) == GVRET_EV_SETUP_BUSES && n == 0, "setup event, no reply");
    CHECK(g.req[0].enabled && g.req[0].bitrate == 250000, "bus 0 at 250k");
    CHECK(!g.req[1].enabled, "bus 1 disabled");

    // legacy form (no flags) enables; zero disables
    uint32_t a = 125000;
    uint8_t m2[10] = {0xF1, 0x05, a, a >> 8, a >> 16, a >> 24, 0, 0, 0, 0};
    feed(&g, m2, sizeof m2, out, &n);
    CHECK(g.req[0].enabled && g.req[0].bitrate == 125000 && !g.req[1].enabled, "legacy setup");
}

static void test_tx_frame_is_consumed(void)
{
    gvret_t g;
    gvret_init(&g, RATES);
    uint8_t out[64];
    size_t n;
    // SavvyCAN transmit: F1 00 id(4) bus len data(len) 00, then a keep-alive must still parse
    const uint8_t m[] = {0xF1, 0x00, 0x15, 0x01, 0, 0, 0, 3, 1, 2, 3, 0x00, 0xF1, 0x09};
    gvret_event_t e = GVRET_EV_NONE;
    for (size_t i = 0; i < sizeof m - 2; i++) {
        uint8_t r[32];
        size_t rn;
        gvret_event_t x = gvret_feed(&g, m[i], 0, r, &rn);
        if (x != GVRET_EV_NONE) e = x;
    }
    CHECK(e == GVRET_EV_TX_DROPPED, "transmit requests are dropped");
    feed(&g, m + sizeof m - 2, 2, out, &n);
    CHECK(n == 4 && out[2] == 0xDE, "parser back in step after a dropped frame");
}

static void test_mcp_timing(void)
{
    mcp2515_timing_t t;
    CHECK(mcp2515_timing(16000000, 500000, &t), "500k from 16 MHz");
    CHECK(t.cnf1 == 0x00 && t.tq == 16, "BRP 0, 16 TQ");
    CHECK(t.sample_pct >= 75 && t.sample_pct <= 87, "sample point near 80 %");
    // re-derive the bitrate from the register values
    int pr = (t.cnf2 & 7) + 1, ph1 = ((t.cnf2 >> 3) & 7) + 1, ph2 = (t.cnf3 & 7) + 1;
    CHECK(1 + pr + ph1 + ph2 == 16 && (t.cnf2 & 0x80), "segments add up, BTLMODE set");
    CHECK(16000000 / (2 * ((t.cnf1 & 0x3F) + 1) * 16) == 500000, "exact 500k");
    for (uint32_t r = 125000; r <= 1000000; r *= 2) {
        CHECK(mcp2515_timing(16000000, r, &t), "125k-1M from 16 MHz");
        pr = (t.cnf2 & 7) + 1, ph1 = ((t.cnf2 >> 3) & 7) + 1, ph2 = (t.cnf3 & 7) + 1;
        int tq = 1 + pr + ph1 + ph2;
        CHECK(16000000u / (2u * ((t.cnf1 & 0x3F) + 1) * tq) == r, "exact bitrate");
        CHECK(ph2 >= 2 && pr + ph1 >= ph2, "segment rules");
    }
    CHECK(!mcp2515_timing(16000000, 33333, &t), "inexact rate refused");
    const uint32_t osc[] = {8000000, 20000000};
    for (int k = 0; k < 2; k++) {
        CHECK(mcp2515_timing(osc[k], 500000, &t), "500k from the other crystal guesses");
        int tq = 1 + ((t.cnf2 & 7) + 1) + (((t.cnf2 >> 3) & 7) + 1) + ((t.cnf3 & 7) + 1);
        CHECK(osc[k] / (2u * ((t.cnf1 & 0x3F) + 1) * tq) == 500000, "exact 500k");
    }
}

static void test_diag(void)
{
    CHECK(diag_bus(1, false, false, 0, 0, NULL) == NULL, "switched-off bus: no hint");
    CHECK(diag_bus(1, true, true, 1200, 0, NULL) == NULL, "frames flowing: healthy");
    CHECK(strstr(diag_bus(1, true, false, 0, 0, "MCP2515 loopback self-test failed"), "self-test"), "fault passed on");
    CHECK(strstr(diag_bus(1, true, true, 0, 5, NULL), "bitrate"), "errors without frames");
    CHECK(strstr(diag_bus(1, true, true, 0, 0, NULL), "transceiver"), "silent bus 1 points at pins then transceiver");
    CHECK(strstr(diag_bus(0, true, true, 0, 0, NULL), "middle column"), "silent bus 0");
}

static void test_osc_search(void)
{
    CHECK(diag_osc_step(0, 0, 100) == OSC_WAIT, "just started: wait");
    CHECK(diag_osc_step(OSC_LOCK_FRAMES, 3, 200) == OSC_LOCK, "frames arriving: lock even with a few errors");
    CHECK(diag_osc_step(1, 40, OSC_WINDOW_MS - 1) == OSC_WAIT, "errors but window not over: wait");
    CHECK(diag_osc_step(1, 40, OSC_WINDOW_MS) == OSC_NEXT, "errors, no frames, window over: next crystal");
    CHECK(diag_osc_step(0, 0, OSC_WINDOW_MS * 4) == OSC_WAIT, "silent bus: no evidence, keep guess");
}

// ---- overrides ----

static can_frame_t mk(uint32_t id, uint8_t len, const uint8_t *d)
{
    can_frame_t f = {.id = id, .len = len};
    memcpy(f.data, d, len);
    f.data[len - 1] = (uint8_t)((f.data[len - 1] & 0xF0) | honda_checksum(id, f.data, len));
    return f;
}

static void test_checksum(void)
{
    // 0x231, SOC 52.34 %, counter 2 (bits 5:4): checksum computed by hand from the nibble rule
    uint8_t d[7] = {0x30, 0x00, 0x14, 0x72, 0x00, 0x00, 0x20};
    unsigned s = 2 + 3 + 1 + 3 + 0 + 0 + 0 + 0 + 1 + 4 + 7 + 2 + 0 + 0 + 0 + 0 + 2;
    CHECK(honda_checksum(0x231, d, 7) == ((8 - s) & 0xF), "nibble rule");
}

static void test_rewrite_off_is_transparent(void)
{
    rewrite_cfg_t c;
    rewrite_defaults(&c);
    c.soc_on = c.lim_on = c.req_on = true;   // rules armed, master off
    rewrite_state_t st = {0};
    can_frame_t f = mk(0x231, 7, (const uint8_t[]){0x30, 0, 0x0B, 0xB8, 0, 0, 0x10});
    can_frame_t g = f;
    CHECK(!rewrite_frame(&c, &st, &g, true, 0) && !memcmp(&f, &g, sizeof f), "master off: byte for byte");
}

static uint16_t soc_of(const can_frame_t *f) { return (uint16_t)(f->data[2] << 8 | f->data[3]); }

static can_frame_t soc_frame(uint16_t real)
{
    uint8_t d[7] = {0x30, 0, (uint8_t)(real >> 8), (uint8_t)real, 0x01, 0x23, 0x20};
    return mk(0x231, 7, d);
}

static void test_rewrite_soc(void)
{
    rewrite_cfg_t c;
    rewrite_defaults(&c);
    c.on = c.soc_on = true;   // (0,0)-(30 %,52 %)-(72 %,72 %), identity above
    c.soc_slew = 0;
    rewrite_state_t st = {0};
    struct { uint16_t real, want; } v[] = {{0, 0}, {1500, 2600}, {3000, 5200}, {5100, 6200}, {7200, 7200},
                                           {8000, 8000}, {9900, 9900}};
    for (size_t i = 0; i < sizeof v / sizeof v[0]; i++) {
        can_frame_t f = soc_frame(v[i].real);
        rewrite_frame(&c, &st, &f, true, 0);
        CHECK(soc_of(&f) == v[i].want, "soc mapped, top passes through");
        CHECK((f.data[6] & 0x30) == 0x20, "counter kept");
        CHECK((f.data[6] & 0xF) == honda_checksum(0x231, f.data, 7), "checksum fixed");
        CHECK(f.data[4] == 0x01 && f.data[5] == 0x23, "other bytes kept");
    }
    can_frame_t g = mk(0x307, 5, (const uint8_t[]){0, 0xB5, 0x0B, 0xB8, 0x10});
    rewrite_frame(&c, &st, &g, true, 0);
    CHECK(soc_of(&g) == 5200, "0x307 copy mapped too");
    can_frame_t wrong_dir = soc_frame(3000);
    CHECK(!rewrite_frame(&c, &st, &wrong_dir, false, 0), "PCM-side 0x231 untouched");
    can_frame_t bad = soc_frame(12000);
    CHECK(!rewrite_frame(&c, &st, &bad, true, 0), "implausible SOC passes through");

    // slew: 0.5 %/s from the truth, no step when switched on
    rewrite_defaults(&c);
    c.on = c.soc_on = true;
    rewrite_state_t sl = {0};
    can_frame_t f = soc_frame(3000);
    rewrite_frame(&c, &sl, &f, true, 1000000);
    CHECK(soc_of(&f) == 3000, "first frame = real value");
    f = soc_frame(3000);
    rewrite_frame(&c, &sl, &f, true, 3000000);
    CHECK(soc_of(&f) == 3100, "2 s later: +1.00 %");
    for (uint32_t t = 3040000; t < 60000000; t += 40000) {
        f = soc_frame(3000);
        rewrite_frame(&c, &sl, &f, true, t);
    }
    CHECK(soc_of(&f) == 5200, "settles on the mapped value");
}

static void test_rewrite_limits_and_request(void)
{
    rewrite_cfg_t c;
    rewrite_defaults(&c);
    c.on = c.lim_on = c.req_on = true;
    c.lim_max = 4500;
    c.lim_min = -4000;
    c.req_gain = 320;   // 1.25
    rewrite_state_t st = {0};

    // MCM 0x141: max 80 Nm (4000), min -90 Nm, actual 20 Nm (1000)
    can_frame_t m = mk(0x141, 8, (const uint8_t[]){0x0F, 0xA0, 0xEE, 0x6C, 0x03, 0xE8, 0x01, 0x10});
    rewrite_frame(&c, &st, &m, true, 1000);
    CHECK((m.data[0] << 8 | m.data[1]) == 4500 && (int16_t)(m.data[2] << 8 | m.data[3]) == -4000, "limits set");
    CHECK((m.data[4] << 8 | m.data[5]) == 1000, "actual torque never touched");
    CHECK(st.mcm_max == 4000, "real MCM max remembered, not the rewritten one");

    // PCM 0x115 drive, request 40 Nm (2000) -> 50 Nm
    can_frame_t r = mk(0x115, 8, (const uint8_t[]){0x40, 0x07, 0xD0, 0, 0, 0x01, 0x10, 0x20});
    CHECK(rewrite_frame(&c, &st, &r, false, 2000), "request scaled");
    CHECK((r.data[1] << 8 | r.data[2]) == 2500, "x1.25");
    // request 76 Nm (3800) x1.25 = 4750 -> capped at the MCM's own 4000
    r = mk(0x115, 8, (const uint8_t[]){0x40, 0x0E, 0xD8, 0, 0, 0x01, 0x10, 0x20});
    rewrite_frame(&c, &st, &r, false, 3000);
    CHECK((r.data[1] << 8 | r.data[2]) == 4000, "capped at real 0x141 max");
    // regen request untouched; idle mode untouched; stale MCM ceiling untouched
    r = mk(0x115, 8, (const uint8_t[]){0x40, 0xF8, 0x30, 0, 0, 0x01, 0x10, 0x20});
    CHECK(!rewrite_frame(&c, &st, &r, false, 3000), "regen untouched");
    r = mk(0x115, 8, (const uint8_t[]){0x22, 0x07, 0xD0, 0, 0, 0x01, 0x10, 0x20});
    CHECK(!rewrite_frame(&c, &st, &r, false, 3000), "idle mode untouched");
    r = mk(0x115, 8, (const uint8_t[]){0x40, 0x07, 0xD0, 0, 0, 0x01, 0x10, 0x20});
    CHECK(!rewrite_frame(&c, &st, &r, false, 1000 + RW_MAX_STALE_US), "stale ceiling: untouched");
}

static void test_rewrite_check(void)
{
    rewrite_cfg_t c;
    rewrite_defaults(&c);
    CHECK(rewrite_check(&c) == NULL, "defaults valid");
    c.lim_max = 6000;
    CHECK(rewrite_check(&c) != NULL, "above 100 Nm refused");
    rewrite_defaults(&c);
    c.req_gain = 400;
    CHECK(rewrite_check(&c) != NULL, "gain above 1.30 refused");
    rewrite_defaults(&c);
    c.soc_in_lo = c.soc_knee;
    CHECK(rewrite_check(&c) != NULL, "empty soc input range refused");
    rewrite_defaults(&c);
    c.soc_knee = 8000;
    CHECK(rewrite_check(&c) != NULL, "knee above 75 % refused: top of range must stay stock");
    rewrite_defaults(&c);
    c.soc_out_lo = 2000;
    CHECK(rewrite_check(&c) != NULL, "lowering SOC refused");
    rewrite_defaults(&c);
    c.evc_target = 2500;
    CHECK(rewrite_check(&c) != NULL, "slider above cap refused");
    c.evc_cap = 6000;
    CHECK(rewrite_check(&c) != NULL, "cap above 100 Nm refused");
}


// ---- EV cruise slider ----

typedef struct {
    rewrite_cfg_t c;
    rewrite_state_t s;
    uint32_t t;
    bool cut, idle, warn, gui_dead;
    uint8_t pedal, gear, mcm_flags;
    uint16_t soc;
    int16_t dis, mcm_max, pcm_req;
} car_t;

static void car_init(car_t *k)
{
    memset(k, 0, sizeof *k);
    rewrite_defaults(&k->c);
    k->c.on = k->c.evc_on = true;
    k->s.brake_released = true;
    k->cut = k->idle = true;
    k->pedal = 24; k->gear = 1; k->mcm_flags = 1; k->soc = 5000; k->dis = 9000; k->mcm_max = 4500;
    k->pcm_req = -800;   // -16 Nm coast regen
    k->t = 1000000;
}

static void rx(car_t *k, can_frame_t f, bool from_mcm) { rewrite_frame(&k->c, &k->s, &f, from_mcm, k->t); }

// one 10 ms cycle of every input, then the PCM's 0x115; returns the request the MCM gets
static int16_t tick(car_t *k)
{
    k->t += 10000;
    if (!k->gui_dead) {
        k->c.host_us = k->t;   // GUI alive
    }
    rx(k, mk(0x17D, 8, (const uint8_t[]){0x04, 0x60, k->cut, 0x75, 0, 0, 0, 0x10}), false);
    rx(k, mk(0x173, 8, (const uint8_t[]){(uint8_t)(k->warn ? 0x44 : 0x04), (uint8_t)(k->idle ? 0x80 : 0), 0xEE, 0, 0, 0, 0, 0x10}), false);
    rx(k, mk(0x12F, 8, (const uint8_t[]){0, 0xF5, 0x02, 0x55, 0, 0, k->pedal, 0x10}), false);
    rx(k, mk(0x13D, 8, (const uint8_t[]){0, 0, 0x4E, 0x20, (uint8_t)(k->gear << 5), 0, 0, 0x10}), false);
    rx(k, mk(0x141, 8, (const uint8_t[]){(uint8_t)(k->mcm_max >> 8), (uint8_t)k->mcm_max, 0xEE, 0x6C, 0, 0, k->mcm_flags, 0x10}), true);
    rx(k, mk(0x179, 8, (const uint8_t[]){0xDE, 0xB6, (uint8_t)(k->dis >> 8), (uint8_t)k->dis, 0x40, 3, 7, 0x10}), true);
    if ((k->t / 10000) % 4 == 0) {
        rx(k, soc_frame(k->soc), true);
    }
    can_frame_t r = mk(0x115, 8, (const uint8_t[]){0x40, (uint8_t)((uint16_t)k->pcm_req >> 8), (uint8_t)k->pcm_req, 0, 0, 0x41, 0x10, 0x20});
    can_frame_t before = r;
    bool changed = rewrite_frame(&k->c, &k->s, &r, false, k->t);
    if (!changed) {
        CHECK(!memcmp(&r, &before, sizeof r), "unchanged means byte for byte");
    } else {
        CHECK((r.data[7] & 0xF) == honda_checksum(0x115, r.data, 8) && (r.data[7] & 0x30) == 0x20, "sealed");
        CHECK(r.data[0] == 0x40 && r.data[5] == 0x41, "mode and engine bit never forced");
    }
    return (int16_t)(r.data[1] << 8 | r.data[2]);
}

static void settle(car_t *k, int n) { for (int i = 0; i < n; i++) tick(k); }

static void test_evc_engage_and_ramp(void)
{
    car_t k;
    car_init(&k);
    k.c.evc_target = 1500;   // slider up before it was ever seen at zero
    settle(&k, 20);
    CHECK(k.s.evc_state == EVC_IDLE && k.s.evc_why == WHY_ZERO_FIRST, "must see the slider at zero first");
    k.c.evc_target = 0;
    settle(&k, 5);
    CHECK(k.s.evc_why == WHY_SLIDER, "armed, waiting for the slider");
    k.c.evc_target = 1500;   // 30 Nm
    int16_t a = tick(&k);
    CHECK(k.s.evc_state == EVC_ACTIVE && a == -800, "engages from the PCM's own request");
    int16_t b = tick(&k);
    CHECK(b == -790, "ramps in at 20 Nm/s");
    settle(&k, 300);
    CHECK(tick(&k) == 1500, "reaches the slider");
    k.mcm_max = 1000;
    settle(&k, 20);
    CHECK(tick(&k) == 1000, "capped by the MCM's own 0x141 max");
    k.mcm_max = 4500;
    k.c.evc_cap = 1200;
    k.c.evc_target = 1200;
    settle(&k, 100);
    CHECK(tick(&k) == 1200, "capped by the user cap");
}

static void engaged(car_t *k)
{
    car_init(k);
    settle(k, 3);
    k->c.evc_target = 2000;
    settle(k, 400);
    CHECK(k->s.evc_state == EVC_ACTIVE && tick(k) == 2000, "engaged at 40 Nm");
}

static void test_evc_hard_cancels(void)
{
    car_t k;
    engaged(&k);
    k.s.brake_released = false;
    CHECK(tick(&k) == -800 && k.s.evc_state == EVC_IDLE && k.s.evc_why == WHY_BRAKE, "brake: pass through at once");
    k.s.brake_released = true;
    settle(&k, 10);
    CHECK(k.s.evc_state == EVC_IDLE && k.s.evc_why == WHY_ZERO_FIRST, "no re-arm until the slider is back at zero");
    k.c.evc_target = 0;
    tick(&k);
    k.c.evc_target = 2000;
    tick(&k);
    CHECK(k.s.evc_state == EVC_ACTIVE, "re-armed after zero");

    engaged(&k);
    k.pedal = 60;
    CHECK(tick(&k) == -800 && k.s.evc_why == WHY_PEDAL, "pedal: pass through at once");
    engaged(&k);
    k.mcm_flags = 3;
    CHECK(tick(&k) == -800 && k.s.evc_why == WHY_MCM, "MCM flag change: pass through");
    engaged(&k);
    k.c.on = false;
    CHECK(tick(&k) == -800 && k.s.evc_why == WHY_OFF, "master off (F12): pass through");

    // stale input: stop sending 0x179 (still send the rest by hand)
    engaged(&k);
    k.t += 60000;
    k.c.host_us = k.t;
    can_frame_t r = mk(0x115, 8, (const uint8_t[]){0x40, 0xFC, 0xE0, 0, 0, 0x41, 0x10, 0x20});
    CHECK(!rewrite_frame(&k.c, &k.s, &r, false, k.t) && k.s.evc_why == WHY_STALE, "stale inputs: pass through");
    // mode change (auto-stop) never substituted
    engaged(&k);
    r = mk(0x115, 8, (const uint8_t[]){0x23, 0x00, 0x00, 0, 0, 0x41, 0x10, 0x20});
    k.t += 10000;
    CHECK(!rewrite_frame(&k.c, &k.s, &r, false, k.t) && k.s.evc_why == WHY_MODE, "mode != 0x40: pass through");
}

static void test_evc_soft_cancels(void)
{
    car_t k;
    engaged(&k);
    k.idle = false;   // PCM refuels / speed below its 22 km/h floor
    int16_t a = tick(&k);
    CHECK(k.s.evc_state == EVC_RAMPOUT && a == 2000, "cut lost: ramp out starts from the current torque");
    settle(&k, 14);
    int16_t mid = tick(&k);
    CHECK(mid < 2000 && mid > -800, "blending toward the PCM");
    settle(&k, 15);
    CHECK(tick(&k) == -800 && k.s.evc_state == EVC_IDLE, "pass-through after 0.3 s");

    engaged(&k);
    k.warn = true;
    tick(&k);
    CHECK(k.s.evc_state == EVC_RAMPOUT && k.s.evc_why == WHY_EXITWARN, "PCM exit warning: pre-ramp");
    engaged(&k);
    k.soc = 2900;
    settle(&k, 4);
    CHECK(k.s.evc_why == WHY_SOC && k.s.evc_state == EVC_RAMPOUT, "SOC floor");
    engaged(&k);
    k.dis = 1800;
    tick(&k);
    CHECK(k.s.evc_state == EVC_ACTIVE, "discharge allowance 1800 W: stays (1500 W)");
    k.dis = 1400;
    tick(&k);
    CHECK(k.s.evc_why == WHY_DISLIM, "below 1500 W: ramps out");
    engaged(&k);
    k.c.evc_on = false;
    tick(&k);
    CHECK(k.s.evc_why == WHY_DISARMED && k.s.evc_state == EVC_RAMPOUT, "disarm: ramp out");
    // ramp out interrupted by the brake: pass through at once
    k.s.brake_released = false;
    CHECK(tick(&k) == -800 && k.s.evc_state == EVC_IDLE, "brake during ramp-out");

    // GUI silent for > 0.5 s: ramp out (frames keep flowing)
    engaged(&k);
    k.gui_dead = true;
    settle(&k, 100);
    CHECK(k.s.evc_state == EVC_IDLE && k.s.evc_why == WHY_LINK, "GUI link lost: ramped out to pass-through");
}

static void test_evc_never_engages_outside_cut(void)
{
    car_t k;
    car_init(&k);
    k.idle = false;
    settle(&k, 3);
    k.c.evc_target = 2000;
    settle(&k, 50);
    CHECK(k.s.evc_state == EVC_IDLE && k.s.evc_why == WHY_NOCUT, "parked/fuelled: refuses");
    k.idle = true;
    k.gear = 4;   // P
    settle(&k, 5);
    CHECK(k.s.evc_why == WHY_GEAR, "not in D: refuses");
    k.gear = 1;
    k.dis = 1800;
    settle(&k, 5);
    CHECK(k.s.evc_why == WHY_DISLIM, "needs 2000 W to enter");
}

static void test_watchdog(void)
{
    rewrite_cfg_t c;
    rewrite_defaults(&c);
    c.on = c.soc_on = c.evc_on = true;
    c.host_us = 1000;
    CHECK(!rewrite_watchdog(&c, 1000 + RW_LINK_TIMEOUT_US), "within timeout");
    CHECK(rewrite_watchdog(&c, 1001 + RW_LINK_TIMEOUT_US) && !c.on && !c.evc_on && c.soc_on, "trips: all off");
    c.host_us = 0xFFFFFF00u;
    c.on = true;
    CHECK(!rewrite_watchdog(&c, 0x100), "survives the 71-minute wrap");
}

// ---- control protocol ----

static board_mode_t t_mode = MODE_TAP;
static rewrite_cfg_t t_cfg;
static can_frame_t t_last_tx;
static int t_tx_count;
static bool t_osc_ok = true;
static board_mode_t h_get_mode(void) { return t_mode; }
static bool h_set_mode(board_mode_t m) { if (m == MODE_INLINE && !t_osc_ok) return false; t_mode = m; return true; }
static void h_get_cfg(rewrite_cfg_t *c) { *c = t_cfg; }
static void h_set_cfg(const rewrite_cfg_t *c) { t_cfg = *c; }
static int h_tx(const can_frame_t *f) { t_last_tx = *f; t_tx_count++; return 0; }
static void h_stats(ctrl_stats_t *s) { memset(s, 0, sizeof *s); s->rx[0] = 7; }
static void h_state(rewrite_state_t *s) { memset(s, 0, sizeof *s); s->evc_why = WHY_BRAKE; }
static void h_keepalive(uint32_t now) { t_cfg.host_us = now; }
static const ctrl_hooks_t H = {h_get_mode, h_set_mode, h_get_cfg, h_set_cfg, h_tx, h_stats, h_state, h_keepalive};

static const char *cmd(ctrl_session_t *s, diag_guard_t *g, const char *line, uint32_t now)
{
    static char out[256];
    ctrl_handle(s, &H, g, line, now, out, sizeof out);
    return out;
}

static void test_ctrl_commands(void)
{
    ctrl_session_t s;
    diag_guard_t g = {0};
    ctrl_session_init(&s);
    rewrite_defaults(&t_cfg);
    t_mode = MODE_TAP;
    CHECK(!strncmp(cmd(&s, &g, "hello", 0), "ok insight-can-logger proto=2 mode=tap", 38), "hello");
    CHECK(!strcmp(cmd(&s, &g, "ovr", 0),
                  "ok ovr on=0 soc=0,3000,5200,7200,50 lim=0,5000,-5000 req=0,256 evc=0,0,2000,3000"), "ovr read");
    CHECK(!strncmp(cmd(&s, &g, "ovr on=1 soc=1,2500,5000,7000,0", 77), "ok ovr on=1 soc=1,2500,5000,7000,0", 34),
          "ovr write");
    CHECK(t_cfg.on && t_cfg.soc_on && t_cfg.soc_in_lo == 2500 && t_cfg.host_us == 77, "applied, keep-alive set");
    CHECK(!strncmp(cmd(&s, &g, "ovr evc=1,1000,2000,3500", 0), "ok ovr", 6) && t_cfg.evc_on && t_cfg.evc_target == 1000,
          "slider set");
    CHECK(!strncmp(cmd(&s, &g, "ovr evc=1,3000,2000,3500", 0), "err", 3), "slider above cap refused");
    CHECK(!strcmp(cmd(&s, &g, "hb", 99), "ok hb ovr=1 evc=idle why=brake out=0 brake=1 soc=-1") && t_cfg.host_us == 99,
          "keep-alive and status");
    CHECK(!strncmp(cmd(&s, &g, "ovr lim=1,6000,-5000", 0), "err", 3), "invalid rejected");
    CHECK(t_cfg.lim_on == false, "rejected change not applied");
    CHECK(!strncmp(cmd(&s, &g, "ovr bogus=1", 0), "err unknown key", 15), "unknown key");
    CHECK(!strncmp(cmd(&s, &g, "off", 0), "ok ovr on=0", 11) && !t_cfg.on && !t_cfg.evc_on && t_cfg.soc_on,
          "off disarms, keeps settings");
    CHECK(!strcmp(cmd(&s, &g, "mode inline", 0), "ok mode=inline") && t_mode == MODE_INLINE, "mode switch");
    t_osc_ok = false;
    t_mode = MODE_TAP;
    CHECK(!strncmp(cmd(&s, &g, "mode inline", 0), "err", 3), "inline refused without crystal");
    t_osc_ok = true;
    CHECK(!strncmp(cmd(&s, &g, "mode sideways", 0), "err", 3), "bad mode");
    CHECK(!strncmp(cmd(&s, &g, "stat", 0), "ok stat mode=tap", 16), "stat");
    CHECK(!strncmp(cmd(&s, &g, "frobnicate", 0), "err unknown", 11), "unknown command");
}

static void test_ctrl_tx_guard(void)
{
    ctrl_session_t s;
    diag_guard_t g = {0};
    ctrl_session_init(&s);
    t_tx_count = 0;
    t_mode = MODE_TAP;
    CHECK(!strncmp(cmd(&s, &g, "tx 0 7DF 0201000000000000", 0), "err tx needs diag", 17), "tap mode refuses tx");
    t_mode = MODE_DIAG;
    CHECK(!strcmp(cmd(&s, &g, "tx 0 7DF 0201000000000000", 0), "ok tx"), "OBD mode 01 PID 00");
    CHECK(t_last_tx.id == 0x7DF && !t_last_tx.ext && t_last_tx.len == 8, "frame built");
    CHECK(!strcmp(cmd(&s, &g, "tx 0 18DA11F1 0322F19000000000", 0), "ok tx") && t_last_tx.ext, "UDS 22 F190");
    CHECK(!strcmp(cmd(&s, &g, "tx 0 18DA03F1 0319020800000000", 0), "ok tx"), "UDS 19 02");
    CHECK(!strcmp(cmd(&s, &g, "tx 0 18DA11F1 3000000000000000", 0), "ok tx"), "flow control");
    CHECK(!strncmp(cmd(&s, &g, "tx 1 7DF 0201000000000000", 0), "err", 3), "bus 1 refused");
    CHECK(!strncmp(cmd(&s, &g, "tx 0 115 4007D00000011020", 0), "err not a permitted", 19), "IMA frame refused");
    const char *bad[] = {"0210030000000000", "0227010000000000", "0723000080000004", "052E000000000000",
                         "0431010203000000", "0211010000000000", "0534000000000000", "103E000000000000"};
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++) {
        char line[64];
        snprintf(line, sizeof line, "tx 0 18DA11F1 %s", bad[i]);
        CHECK(!strncmp(cmd(&s, &g, line, 0), "err not a permitted", 19), bad[i]);
    }
    // HDS-style multi-DID read: 22 2012 2001 2010 2013 2020 = 11 bytes -> FF + 1 CF
    CHECK(!strcmp(cmd(&s, &g, "tx 0 18DA03F1 100B222012200120", 100), "ok tx"), "FF of a 0x22 read");
    CHECK(!strcmp(cmd(&s, &g, "tx 0 18DA03F1 2110201320200000", 200), "ok tx"), "its CF");
    CHECK(!strncmp(cmd(&s, &g, "tx 0 18DA03F1 2210201320200000", 300), "err", 3), "no extra CF");
    CHECK(!strncmp(cmd(&s, &g, "tx 0 18DA03F1 2110201320200000", 400), "err", 3), "CF without FF");
    CHECK(!strncmp(cmd(&s, &g, "tx 0 18DA03F1 100B2E2012200120", 500), "err", 3), "FF of a write refused");
}

static void test_ctrl_sub_and_format(void)
{
    ctrl_session_t s;
    diag_guard_t g = {0};
    ctrl_session_init(&s);
    CHECK(!strcmp(cmd(&s, &g, "sub 50 231 141 18DAF111", 0), "ok sub n=3 all=0 gap=50"), "sub");
    can_frame_t f = {.id = 0x231, .len = 2, .data = {0xAB, 0x01}, .ts_us = 1000};
    CHECK(ctrl_want(&s, &f), "first frame passes");
    f.ts_us = 20000;
    CHECK(!ctrl_want(&s, &f), "thinned within gap");
    f.ts_us = 52000;
    CHECK(ctrl_want(&s, &f), "after the gap");
    f.bus = 1;
    f.ts_us = 52001;
    CHECK(ctrl_want(&s, &f), "each bus thinned separately");
    can_frame_t d = {.id = 0x18DAF111, .ext = 1, .len = 1, .ts_us = 52002};
    CHECK(ctrl_want(&s, &d) && ctrl_want(&s, &d), "diag replies never thinned");
    can_frame_t other = {.id = 0x111, .len = 1};
    CHECK(!ctrl_want(&s, &other), "unsubscribed ID");
    char line[64];
    ctrl_format_frame(&f, 'w', line, sizeof line);
    CHECK(!strcmp(line, "f 52001 1 231 AB01 w\n"), "frame line");
    cmd(&s, &g, "sub", 0);
    CHECK(!ctrl_want(&s, &f), "unsubscribed");
}

static void emit_collect(void *ctx, const char *line) { strcat((char *)ctx, line); }

static void test_ctrl_feed_lines(void)
{
    ctrl_session_t s;
    diag_guard_t g = {0};
    ctrl_session_init(&s);
    char out[512] = "";
    ctrl_feed(&s, &H, &g, "mo", 2, 0, emit_collect, out);
    ctrl_feed(&s, &H, &g, "de\r\n\nhello\n", 11, 0, emit_collect, out);
    CHECK(!strncmp(out, "ok mode=", 8) && strstr(out, "\nok insight-can-logger"), "split lines, CRLF, blank line");
}

int main(void)
{
    test_diag();
    test_osc_search();
    test_encode_std_and_ext();
    test_savvycan_handshake();
    test_setup_canbus();
    test_tx_frame_is_consumed();
    test_mcp_timing();
    test_checksum();
    test_rewrite_off_is_transparent();
    test_rewrite_soc();
    test_rewrite_limits_and_request();
    test_rewrite_check();
    test_evc_engage_and_ramp();
    test_evc_hard_cancels();
    test_evc_soft_cancels();
    test_evc_never_engages_outside_cut();
    test_watchdog();
    test_ctrl_commands();
    test_ctrl_tx_guard();
    test_ctrl_sub_and_format();
    test_ctrl_feed_lines();
    printf(fails ? "%d FAILED\n" : "all host tests passed\n", fails);
    return fails != 0;
}
