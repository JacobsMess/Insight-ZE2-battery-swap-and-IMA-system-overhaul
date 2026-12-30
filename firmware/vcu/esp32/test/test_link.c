// The VCU's own encoder (src/stream.c) through a serial link that loses, adds and flips bytes, into link.c. Then
// SavvyCAN's three-bus handshake.
#include <stdio.h>
#include <string.h>

#include "../../src/stream.h"
#include "gvret.h"
#include "link.h"

static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static uint32_t rng = 1;
static uint32_t rnd(uint32_t n) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng % n; }

// Sends n frames, with a text line after every tenth. Every frame carries its number, repeated, so a wrong one shows
static void run(uint32_t n, uint32_t damage, uint32_t *good, uint32_t *wrong, uint32_t *lines)
{
    static link_t l;
    memset(&l, 0, sizeof l);
    *good = *wrong = *lines = 0;
    for (uint32_t i = 0; i < n; i++) {
        uint8_t b[300];
        can_t f = {.id = i % 0x7FF, .ext = i & 1, .bus = (uint8_t)(i % 3), .len = 8, .ms = i};
        memcpy(f.d, &i, 4); memcpy(f.d + 4, &i, 4);
        int len = gvret_frame(&f, b);
        if (i % 10 == 9) len += sprintf((char *)b + len, "D,%lu,5,3,-12\n", (unsigned long)i);
        for (int k = 0; k < len; k++) {
            uint8_t x = b[k];
            uint32_t r = damage ? rnd(damage) : 9;
            if (r == 0) continue;
            if (r == 1) x ^= (uint8_t)(1u << rnd(8));
            link_put(&l, x);
            if (r == 2) link_put(&l, (uint8_t)rnd(256));
            link_ev_t e;
            while ((e = link_next(&l)) != LINK_NONE) {
                if (e == LINK_TEXT) { ++*lines; continue; }
                uint32_t v, w;
                memcpy(&v, l.frame.data, 4); memcpy(&w, l.frame.data + 4, 4);
                static const uint8_t BUS[3] = {1, 0, 2};
                bool ok = l.frame.len == 8 && v == w && v < n && l.frame.id == v % 0x7FF && l.frame.ext == (v & 1) &&
                          l.frame.bus == BUS[v % 3] && l.frame.ts_us == v * 1000;
                ++*(ok ? good : wrong);
            }
        }
    }
    if (!damage) CHECK(l.bad == 0 && l.len == 0);
}

int main(void)
{
    uint32_t good, wrong, lines;
    run(200000, 0, &good, &wrong, &lines);
    CHECK(good == 200000 && wrong == 0 && lines == 20000);
    run(200000, 1000, &good, &wrong, &lines);           // about 1 frame in 15 damaged
    printf("damaged link: %u of 200000 frames recovered, %u wrong\n", good, wrong);
    CHECK(good > 180000 && wrong < 100);

    // joining in the middle of a frame, noise, and data that looks like the start of a frame
    static link_t l;
    uint8_t b[GVRET_MAX];
    can_t f = {.id = 0xF1, .bus = BUS_PRIV, .len = 8, .d = {0xF1, 0, 0xF1, 0, 'D', ',', '\n', 0xF1}, .ms = 0xF1};
    int n = gvret_frame(&f, b), seen = 0;
    for (int i = 5; i < n; i++) link_put(&l, b[i]);
    for (int k = 0; k < 20; k++) for (int i = 0; i < n; i++) { link_put(&l, b[i]); link_ev_t e; while ((e = link_next(&l)) != LINK_NONE) seen += e == LINK_FRAME; }
    CHECK(seen >= 19 && !memcmp(l.frame.data, f.d, 8));

    // SavvyCAN: three buses, the third in the extended reply
    gvret_t g;
    const uint32_t rates[GVRET_NUM_BUSES] = {500000, 500000, 500000};
    gvret_init(&g, rates);
    uint8_t out[32]; size_t m;
    gvret_feed(&g, 0xF1, 0, out, &m); gvret_feed(&g, 0x0C, 0, out, &m);
    CHECK(m == 3 && out[2] == 3);
    gvret_feed(&g, 0xF1, 0, out, &m); gvret_feed(&g, 0x06, 0, out, &m);
    CHECK(m == 12 && out[7] == 0x11);
    gvret_feed(&g, 0xF1, 0, out, &m); gvret_feed(&g, 0x0D, 0, out, &m);
    CHECK(m == 17 && out[2] == 0x11 && out[3] == 0x20 && out[4] == 0xA1 && out[5] == 7 && out[7] == 0);

    printf("Wi-Fi link: %d checks, %d failed\n", checks, fails);
    return fails != 0;
}
