// Host tests for the pure-C parts: GVRET protocol, MCP2515 bit timing, bus diagnosis and crystal search.  make -C test
#include <stdio.h>
#include <string.h>
#include "diag.h"
#include "gvret.h"
#include "mcp2515_timing.h"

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

int main(void)
{
    test_diag();
    test_osc_search();
    test_encode_std_and_ext();
    test_savvycan_handshake();
    test_setup_canbus();
    test_tx_frame_is_consumed();
    test_mcp_timing();
    printf(fails ? "%d FAILED\n" : "all host tests passed\n", fails);
    return fails != 0;
}
