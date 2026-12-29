#include "captur.h"

#include <string.h>

#include "config.h"

#define REQ  0x18DADBF1u
#define RESP 0x18DAF1DBu

// value = (raw - offset) x scale, accepted only inside [lo, hi]
static const struct { uint16_t did; uint8_t len; float offset, scale, lo, hi; } DID[B_COUNT] = {
    [B_CELL_MAX]  = {0x9007, 2, 0, 1 / 1024.0f, 2.0f, 4.5f},
    [B_CELL_MIN]  = {0x9009, 2, 0, 1 / 1024.0f, 2.0f, 4.5f},
    [B_CURRENT]   = {0x900D, 4, 48000, 0.025f * PACK_CURRENT_SIGN, -400, 400},   // 68955 = not valid = 524 A, rejected
    [B_PACK_V]    = {0x9005, 2, 0, 0.1f, 100, 320},
    [B_CELL_SUM]  = {0x9006, 4, 0, 1 / 1024.0f, 100, 320},
    [B_TEMP_MIN]  = {0x9013, 2, 640, 1 / 16.0f, -40, 100},
    [B_TEMP_MAX]  = {0x9014, 2, 640, 1 / 16.0f, -40, 100},
    [B_SOC]       = {0x9001, 2, 300, 0.01f, 0, 100},
    [B_INTERLOCK] = {0x901A, 1, 0, 1, 0, 255},                 // 2 = closed
    [B_DIS_LIMIT] = {0x900F, 2, 0, 10, 0, 100000},
    [B_CHG_LIMIT] = {0x900E, 2, 0, 10, 0, 100000},
    [B_HEALTH]    = {0x9003, 2, 0, 0.01f, 0, 110},
};
static const uint8_t SLOW[] = {B_PACK_V, B_CELL_SUM, B_TEMP_MIN, B_TEMP_MAX, B_SOC, B_INTERLOCK, B_DIS_LIMIT,
                               B_CHG_LIMIT, B_HEALTH};

uint8_t captur_crc8(const uint8_t *p, int n)
{
    uint8_t crc = 0xC4;
    for (int i = 0; i < n; i++) {
        crc ^= p[i];
        for (int b = 0; b < 8; b++) crc = crc & 0x80 ? (uint8_t)(crc << 1 ^ 0x1D) : (uint8_t)(crc << 1);
    }
    return crc;
}

bool captur_rx(captur_t *b, const can_t *f)
{
    // single-frame positive reply: length, 0x62, DID, value
    if (f->bus != BUS_PRIV || !f->ext || f->id != RESP || f->len < 5 || f->d[1] != 0x62) return false;
    uint16_t did = be16(f->d + 2);
    int k = 0;
    while (k < B_COUNT && DID[k].did != did) k++;
    if (k == B_COUNT || f->d[0] != 3 + DID[k].len || f->len < 4 + DID[k].len) return false;
    uint32_t raw = 0;
    for (int i = 0; i < DID[k].len; i++) raw = raw << 8 | f->d[4 + i];
    float v = ((float)raw - DID[k].offset) * DID[k].scale;
    if (v < DID[k].lo || v > DID[k].hi) return false;     // implausible: let it go stale
    b->v[k] = v;
    stamp(&b->t[k], f->ms);
    stamp(&b->t_any, f->ms);
    return true;
}

bool captur_slow_fresh(const captur_t *b, uint32_t now, uint32_t max_ms)
{
    static const uint8_t need[] = {B_PACK_V, B_CELL_SUM, B_TEMP_MIN, B_TEMP_MAX, B_SOC};
    for (unsigned i = 0; i < sizeof need; i++)
        if (!fresh(&b->t[need[i]], now, max_ms)) return false;
    return true;
}

// ------------------------------------------------------------------ transmit
// Car-frame set: a Zoe Ph2 set that the bench pack accepted. With it 900D reads 0.05 A at rest, without it "not valid".
// Only the 0x0F5 checksum is proven on the Captur; the others match Zoe logs. test_main.c checks them against frames
// from the bench captures.
static uint8_t crc8x(const uint8_t *d, int n, int skip, uint8_t xor_out)   // all bytes but `skip`
{
    uint8_t body[7];
    int k = 0;
    for (int i = 0; i < n; i++) if (i != skip) body[k++] = d[i];
    return captur_crc8(body, k) ^ xor_out;
}

static void send(uint32_t id, uint8_t len, const uint8_t *d)
{
    can_t f = {.id = id, .ext = id > 0x7FF, .bus = BUS_PRIV, .len = len};
    memcpy(f.d, d, len);
    can_send(&f);
}

// The wake sequence as played on the bench, ms from the first frame. Each row holds until the next.
typedef struct { uint16_t ms; uint8_t b373_1, b373_5, b373_7, b440_1, b440_4; } wake_t;
static const wake_t WAKE[] = {
    {0, 0x40, 0xFE, 0x20, 0x32, 0x9F},    {100, 0x40, 0xFE, 0xFF, 0x32, 0x9F},  {200, 0x40, 0x00, 0xE0, 0x32, 0x9F},
    {1400, 0x40, 0x00, 0xE0, 0x33, 0x9F}, {1700, 0x40, 0x00, 0xE0, 0x33, 0x1F}, {2100, 0x40, 0x00, 0xE3, 0x31, 0x1F},
    {2200, 0x80, 0x00, 0xE3, 0x31, 0x1F},
};

void captur_tx(captur_t *b, uint32_t ms, bool precharging, bool drive)
{
    if (!b->awake) { b->awake = true; b->t_wake = ms; }
    uint32_t up = ms - b->t_wake;
    const wake_t *w = WAKE;
    while (w < WAKE + sizeof WAKE / sizeof WAKE[0] - 1 && up >= w[1].ms) w++;
    uint8_t n = b->n10 & 15, m = b->n100 & 15;

    switch (ms % 10) {    // one frame per 1 ms slot: the controller has three transmit buffers
    case 0: {
        uint8_t d[8] = {0x7D, n, 0, 0xFF, 0xD7, 0xF8, 0x7D, 0x40};
        d[2] = crc8x(d, 8, 2, 0);
        send(0x0F5, 8, d);
        break;
    }
    case 1: {
        uint8_t d[8] = {0x32, 0x03, 0x20, 0xAA, 0, 0, n, 0};
        d[7] = crc8x(d, 8, 7, 0x16 ^ 0xAC);
        send(0x0EE, 8, d);
        break;
    }
    case 2: {
        uint8_t d[8] = {0, 0x7F, (uint8_t)(n << 2), 0, 0, 3, 0, 0};
        d[3] = crc8x(d, 8, 3, 0x16 ^ 0x4E);
        send(0x133, 8, d);
        b->n10++;
        break;
    }
    case 3:
        switch (ms % 100 / 10) {
        case 0: {
            bool flip = b->n100 / 4 % 2 == 0;
            send(0x373, 8, (uint8_t[8]){drive ? 0xC2 : 0xC1, w->b373_1, flip ? 0x5D : 0xB2, flip ? 0xB2 : 0x5D, 0,
                                        drive ? 1 : w->b373_5, 0xFF, w->b373_7});
            break;
        }
        case 1: send(0x375, 8, (uint8_t[8]){0x02, 0x28, 0x00, 0x7F, 0xF2, 0x64, 0xFF, 0xFF}); break;
        case 2: {
            uint8_t d[8] = {0, w->b440_1, 0, (uint8_t)(m << 4), w->b440_4, 0xFE, 0xFF, 0x70};
            d[2] = crc8x(d, 8, 2, 0x16 ^ 0xAB);
            send(0x440, 8, d);
            break;
        }
        case 3: {
            uint8_t d[8] = {drive ? 0x7F : 0x1F, 0xFF, 0xFF, 0xFF, 0xDF, 0xFF, 0xE0 | m, 0};
            d[7] = crc8x(d, 8, 7, 0x16 ^ 0x0A);
            send(0x4CE, 8, d);
            break;
        }
        case 4: {
            uint8_t d[8] = {0x80 | m, 0, 0x04, 0, 0, 0, 0, 0};
            d[5] = crc8x(d, 8, 5, 0x16 ^ 0x82);
            send(0x4FB, 6, d);
            b->n100++;
            break;
        }
        }
        break;
    case 4:
        if (ms % 1000 == 4) send(0x5F8, 4, (uint8_t[4]){0x16, 0x44, 0x90, 0x8F});
        if (ms % 1000 == 14) send(0x6BF, 3, (uint8_t[3]){0, 0, 0});
        break;
    case 5:
        if (ms % 20 == 5) {   // one read at a time: three fast values, then one slow one
            static const uint8_t FAST[] = {B_CELL_MAX, B_CELL_MIN, B_CURRENT};
            uint8_t item;
            if (b->slot < 3) item = FAST[b->slot];
            else if (precharging) item = B_PACK_V;
            else { item = SLOW[b->slow]; b->slow = (uint8_t)((b->slow + 1) % sizeof SLOW); }
            b->slot = (b->slot + 1) & 3;
            send(REQ, 8, (uint8_t[8]){3, 0x22, (uint8_t)(DID[item].did >> 8), (uint8_t)DID[item].did, 0xAA, 0xAA, 0xAA, 0xAA});
        }
        break;
    }
}
