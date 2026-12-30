// PC tests: frames, battery logic, and a simulated Captur BMS through the translator into the logic.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "becm_pack.h"
#include "translator.h"

static int checks;
#define CHECK(x) do { checks++; if (!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); exit(1); } } while (0)

// ---------------------------------------------------------------- a rig that feeds good frames until told not to
typedef struct { becm_t s; becm_in_t in; pack_t p; uint8_t n[4]; unsigned mute; } rig_t;
static pack_t good(int series)
{
    return (pack_t){(uint16_t)(series * 368), 400, 5500, 3, 2100, 1000, 0x93, 0, 3668, 3684, 58, 61, 1, (uint8_t)series, 500, 90, 2};
}
static rig_t rig(const becm_build_t *b)
{
    rig_t r = {.p = good(b->series), .in = {.ms = 5000, .key_on = true, .rpm = 1500}};
    r.in.inverter_cV = r.p.volts_cV;
    becm_init(&r.s, b);
    return r;
}
static const becm_out_t *run(rig_t *r, int ms)
{
    static const int period[] = {20, 20, 100, 1000};
    const becm_out_t *o = &r->s.out;
    for (int i = 0; i < ms; i += 10) {
        r->in.ms += 10;
        for (int k = 0; k < 4; k++)
            if (r->in.ms % period[k] == 0 && !(r->mute & 1u << k)) {
                uint8_t d[8];
                pack_encode((uint16_t)(PACK_FAST + k), &r->p, r->n[k]++, d);
                becm_rx(&r->s, (uint16_t)(PACK_FAST + k), d, 8, r->in.ms);
            }
        o = becm_step(&r->s, &r->in);
    }
    return o;
}
static rig_t driving(const becm_build_t *b)
{
    rig_t r = rig(b);
    r.in.inverter_cV = 0;
    const becm_out_t *o = run(&r, 3000);
    CHECK(o->may_close && !o->open_now && o->reason == R_NONE);
    r.in.closed = true;
    r.in.inverter_cV = r.p.volts_cV;
    run(&r, 4000);
    return r;
}

static void frames(void)
{
    pack_t p = {25000, 400, 5500, 3, 2100, 1000, 0x93, 0, 3668, 3684, 58, 61, 1, 68, 500, 90, 2}, q = {0};
    static const uint8_t want[4][8] = {   // the examples in the design document, made by tuned_mcm.py
        {0x61, 0xA8, 0x01, 0x90, 0x15, 0x7C, 0x35, 0xBA}, {0x08, 0x34, 0x03, 0xE8, 0x93, 0x00, 0x05, 0x00},
        {0x0E, 0x54, 0x0E, 0x64, 0x3A, 0x3D, 0x01, 0xF8}, {0x01, 0x44, 0x01, 0xF4, 0x5A, 0x02, 0x00, 0xAC}};
    static const uint8_t count[] = {5, 5, 1, 0};
    for (int k = 0; k < 4; k++) {
        uint8_t d[8], n;
        pack_encode((uint16_t)(PACK_FAST + k), &p, count[k], d);
        CHECK(!memcmp(d, want[k], 8));
        CHECK(pack_decode((uint16_t)(PACK_FAST + k), d, 8, &q, &n) && n == count[k]);
        for (int bit = 0; bit < 64; bit++) {         // any flipped bit is refused
            d[bit / 8] ^= (uint8_t)(1 << bit % 8);
            CHECK(!pack_decode((uint16_t)(PACK_FAST + k), d, 8, &q, &n));
            d[bit / 8] ^= (uint8_t)(1 << bit % 8);
        }
        CHECK(!pack_decode((uint16_t)(PACK_FAST + (k + 1) % 4), d, 8, &q, &n));   // right data, wrong ID
    }
    CHECK(q.amps_dA == 400 && q.cell_max_mV == 3684 && q.series == 68);
}

static void limits(void)
{
    rig_t r = driving(&BECM_34S);
    CHECK(r.s.out.dis_W == 21000 && r.s.out.chg_W == -10000 && r.s.out.volts_cV == r.p.volts_cV);
    r.in.eco = true;            CHECK(run(&r, 10)->dis_W == 12600 && r.s.out.chg_W == -10000);
    r.in.eco = false;
    r.p.cell_min_mV = 3250;     run(&r, 200); CHECK(r.s.out.dis_W == 10500);
    r.p.cell_min_mV = 3100;     run(&r, 200); CHECK(r.s.out.dis_W == 0 && r.s.out.chg_W == -10000 && r.s.out.reason == R_NONE);
    r = driving(&BECM_34S);
    r.p.cell_max_mV = 4000;     run(&r, 200); CHECK(r.s.out.chg_W == -5000 && r.s.out.dis_W == 21000);
    r = driving(&BECM_34S);
    r.p.t_max = 85;             run(&r, 200); CHECK(r.s.out.dis_W == 10500 && r.s.out.chg_W == -5000);
    r = driving(&BECM_34S);
    r.p.t_min = 39;             run(&r, 200); CHECK(r.s.out.dis_W == 10500 && r.s.out.chg_W == 0);
    r = driving(&BECM_34S);
    r.p.dis_10w = 6000;         run(&r, 5000); CHECK(r.s.out.dis_W == 32000);          // Honda's word can't wrap
    r.p.dis_10w = 0;            run(&r, 30);  CHECK(r.s.out.dis_W == 0);               // down at once
    r.p.dis_10w = 2100;         run(&r, 500); CHECK(r.s.out.dis_W > 4000 && r.s.out.dis_W <= 5000);   // up slowly
    r.p.flags &= (uint8_t)~F_CHARGE_OK; run(&r, 30); CHECK(r.s.out.chg_W == 0);
    r.in.key_on = false;        run(&r, 10);  CHECK(r.s.out.dis_W == 0);

    r = driving(&BECM_34S);
    CHECK(becm_clamp_torque(&r.s, 5000, 3000) == 5000 && becm_clamp_torque(&r.s, 10000, 3000) == 18900 * 955 / 3000);
    CHECK(becm_clamp_torque(&r.s, -10000, 3000) == -3183 && becm_clamp_torque(&r.s, 10000, 0) == 10000);
    r.p.dis_10w = r.p.chg_10w = 0; run(&r, 30);
    CHECK(becm_clamp_torque(&r.s, 10000, 3000) == 0 && becm_clamp_torque(&r.s, -10000, 3000) == 0);
}

static void soc(void)
{
    static const int real[] = {0, 1000, 2000, 3000, 3500, 5750, 8000, 9000, 10000}, want[] = {0, 1200, 2400, 4200, 5200, 6300, 7400, 8000, 8000};
    for (int i = 0; i < 9; i++) {
        rig_t r = rig(&BECM_34S);
        r.p.soc_cpct = (uint16_t)real[i];
        CHECK(run(&r, 1200)->soc_cpct == want[i]);
    }
    rig_t r = driving(&BECM_34S);
    int before = r.s.out.soc_cpct;
    r.p.soc_cpct = 9000; run(&r, 10000);
    CHECK(abs(r.s.out.soc_cpct - before - 100) <= 1);          // 0.1 % a second
    r = rig(&BECM_34S); r.in.commissioning = true;
    CHECK(run(&r, 2000)->soc_cpct == 3600);
}

static void lost_data(void)
{
    for (unsigned k = 0; k < 2; k++) {                         // either fast frame
        rig_t r = driving(&BECM_34S);
        r.mute = 1u << k;
        run(&r, 100); CHECK(r.s.out.dis_W == 21000);
        run(&r, 200); CHECK(r.s.out.dis_W > 5000 && r.s.out.dis_W < 16000 && r.s.out.chg_W > -8000);
        run(&r, 220); CHECK(r.s.out.dis_W == 0 && r.s.out.chg_W == 0 && !r.s.out.open_now);
        r.mute = 0;                                            // back before 1 s: a second of good frames, then ramp
        run(&r, 900); CHECK(r.s.out.dis_W == 0 && !r.s.out.open_now);
        run(&r, 4000); CHECK(r.s.out.dis_W == 21000);
        r.mute = 1u << k;
        run(&r, 1100); CHECK(r.s.out.open_now && r.s.out.reason == R_STALE && !r.s.out.may_close);
        r.mute = 0; r.in.closed = false;
        run(&r, 9000); CHECK(r.s.out.open_now && !r.s.out.may_close && r.s.out.dis_W == 0);   // until the next key-on
        becm_init(&r.s, &BECM_34S); run(&r, 3000); CHECK(r.s.out.may_close);
    }
    rig_t r = driving(&BECM_34S);
    r.mute = 4; run(&r, 800); CHECK(r.s.out.dis_W < 21000 && !r.s.out.open_now);
    run(&r, 400); CHECK(r.s.out.open_now);
    r = driving(&BECM_34S);
    r.mute = 8; run(&r, 4000); CHECK(r.s.out.open_now);

    r = driving(&BECM_34S);                                    // three short dropouts
    for (int i = 0; i < 3; i++) { r.mute = 1; run(&r, 200); r.mute = 0; run(&r, 3000); }
    CHECK(r.s.out.reason == R_DROPOUTS && r.s.out.dis_W == 0 && !r.s.out.open_now);
    run(&r, 60000); CHECK(r.s.out.reason == R_DROPOUTS);

    r = driving(&BECM_34S);                                    // frames repeated with a stuck counter are not news
    uint8_t d[8]; pack_encode(PACK_FAST, &r.p, (uint8_t)(r.n[0] - 1), d);
    r.mute = 1;
    for (int i = 0; i < 60; i++) { becm_rx(&r.s, PACK_FAST, d, 8, r.in.ms); run(&r, 10); }
    CHECK(r.s.out.dis_W == 0);

    r = rig(&BECM_34S); r.mute = 15; run(&r, 5000);            // no pack at all
    CHECK(!r.s.out.may_close && r.s.out.dis_W == 0 && r.s.out.soc_cpct == 3600);
    r.mute = 4; run(&r, 5000); CHECK(!r.s.out.may_close);
}

static void faults(void)
{
    // hard faults open at any speed; soft ones wait for the revs to fall
    static const struct { uint8_t clear, set; uint16_t lo, hi; uint8_t hot; becm_reason_t want; } hard[] = {
        {F_INTERLOCK, 0, 0, 0, 0, R_INTERLOCK}, {0, F_INSULATION_MONITORED, 0, 0, 0, R_INSULATION},
        {0, 0, 3000, 0, 0, R_CELL}, {0, 0, 0, 4200, 0, R_CELL}, {0, 0, 0, 0, 100, R_HOT}};
    for (unsigned i = 0; i < sizeof hard / sizeof hard[0]; i++) {
        rig_t r = driving(&BECM_68S);
        r.in.rpm = 6000; r.in.amps_dA = 900;
        r.p.flags = (uint8_t)((r.p.flags & ~hard[i].clear) | hard[i].set);
        if (hard[i].lo) r.p.cell_min_mV = hard[i].lo;
        if (hard[i].hi) r.p.cell_max_mV = hard[i].hi;
        if (hard[i].hot) r.p.t_max = hard[i].hot;
        run(&r, 210); CHECK(r.s.out.dis_W == 0 && !r.s.out.open_now);       // current still flowing: wait
        run(&r, 550); CHECK(r.s.out.open_now && r.s.out.reason == hard[i].want);   // but not for ever
    }
    rig_t r = driving(&BECM_68S);
    r.in.rpm = 6000; r.p.flags |= F_OPEN;
    run(&r, 5000); CHECK(!r.s.out.open_now && r.s.out.dis_W == 0 && r.s.out.reason == R_REQUEST);
    r.p.flags &= (uint8_t)~F_OPEN; run(&r, 3000); CHECK(r.s.out.dis_W == 0);      // latched
    r.in.rpm = 3999; run(&r, 10); CHECK(r.s.out.open_now);

    r = driving(&BECM_34S); r.in.rpm = 6000; r.in.crash = true;
    run(&r, 20); CHECK(r.s.out.open_now && r.s.out.reason == R_CRASH);
    r = driving(&BECM_34S); r.p.flags |= F_ZERO_TORQUE;
    run(&r, 30); CHECK(r.s.out.dis_W == 0 && !r.s.out.open_now);
    r.p.flags &= (uint8_t)~F_ZERO_TORQUE; run(&r, 3000); CHECK(r.s.out.dis_W == 21000);
    r = driving(&BECM_34S); r.p.faults = X_WELDED; run(&r, 600); CHECK(r.s.out.open_now);
    r = driving(&BECM_34S); r.in.inverter_cV -= 1100;
    run(&r, 1900); CHECK(r.s.out.dis_W == 21000); run(&r, 700); CHECK(r.s.out.open_now && r.s.out.reason == R_MISMATCH);

    r = driving(&BECM_34S);                                    // one bad cell reading is ignored
    pack_t bad = r.p; bad.cell_max_mV = 4300; uint8_t d[8];
    pack_encode(PACK_CELLS, &bad, (uint8_t)(r.n[2] + 7), d); becm_rx(&r.s, PACK_CELLS, d, 8, r.in.ms);
    run(&r, 1000); CHECK(!r.s.out.open_now);

    r = rig(&BECM_34S); r.p = good(68); run(&r, 3000); CHECK(!r.s.out.may_close && r.s.out.reason == R_WRONG_PACK);
    r = rig(&BECM_34S); r.p.version = 2; run(&r, 3000); CHECK(!r.s.out.may_close);
    r = rig(&BECM_34S); r.in.inverter_cV = (uint16_t)(r.p.volts_cV + 600); run(&r, 3000); CHECK(!r.s.out.may_close);
    r = rig(&BECM_34S); r.p.cell_min_mV = PACK_NA16; run(&r, 3000); CHECK(!r.s.out.may_close && r.s.out.dis_W == 0);
}

static void random_frames(int runs)      // whatever arrives, the outputs stay inside what the pack allows
{
    for (int n = 0; n < runs; n++) {
        rig_t r = driving(n & 1 ? &BECM_68S : &BECM_34S);
        for (int i = 0; i < 400; i++) {
            uint8_t *raw = (uint8_t *)&r.p;
            if (rand() % 8 == 0) raw[(size_t)rand() % sizeof r.p] = (uint8_t)rand();
            if (rand() % 30 == 0) r.p = good(r.s.build->series);
            r.mute = rand() % 10 ? 0 : (unsigned)rand() & 15;
            r.in.rpm = (uint16_t)(rand() % 6500);
            r.in.amps_dA = (int16_t)(rand() % 2000 - 1000);
            bool was_open = r.s.out.open_now;
            const becm_out_t *o = run(&r, 10);
            CHECK(o->dis_W >= 0 && o->dis_W <= 32000 && o->chg_W <= 0 && o->chg_W >= -32000 && o->soc_cpct <= 8000);
            CHECK(o->dis_W <= r.s.p.dis_10w * 10 && -o->chg_W <= r.s.p.chg_10w * 10);
            CHECK(!o->open_now || (o->dis_W == 0 && o->chg_W == 0 && !o->may_close));
            CHECK(!was_open || o->open_now);
            CHECK(r.s.p.cell_min_mV > 3100 || o->dis_W == 0);
            CHECK(r.s.p.cell_max_mV < 4050 || o->chg_W == 0);
            int16_t t = becm_clamp_torque(&r.s, (int16_t)(rand() % 20001 - 10000), r.in.rpm);
            CHECK(abs(t) <= 10000 && (o->dis_W || t <= 0) && (o->chg_W || t >= 0));
        }
    }
}

// ---------------------------------------------------------------- simulated Captur BMS
static captur_t bms; static translator_t tr; static becm_t ecu;
static uint32_t now; static bool bms_alive; static float cell; static int sent[4];
bool can_send(const can_t *f)
{
    if (!f->ext || f->id != 0x18DADBF1 || !bms_alive) return true;
    static const struct { uint16_t did; uint8_t len; } R[] = {{0x9007, 2}, {0x9009, 2}, {0x900D, 4}, {0x9005, 2}, {0x9006, 4},
        {0x9013, 2}, {0x9014, 2}, {0x9001, 2}, {0x901A, 1}, {0x900F, 2}, {0x900E, 2}, {0x9003, 2}};
    uint16_t did = be16(f->d + 2);
    uint32_t raw = did == 0x9007 ? (uint32_t)((cell + 0.01f) * 1024) : did == 0x9009 ? (uint32_t)((cell - 0.01f) * 1024) :
                   did == 0x900D ? 48000 + 40 * 40 : did == 0x9005 ? (uint32_t)(cell * 680) : did == 0x9006 ? (uint32_t)(cell * 68 * 1024) :
                   did == 0x9013 || did == 0x9014 ? 640 + 20 * 16 : did == 0x9001 ? 300 + 5500 : did == 0x901A ? 2 :
                   did == 0x900F ? 2100 : did == 0x900E ? 1000 : 9000;
    for (unsigned i = 0; i < sizeof R / sizeof R[0]; i++) if (R[i].did == did) {
        can_t a = {.id = 0x18DAF1DB, .ext = true, .bus = BUS_PRIV, .len = 8, .ms = now, .d = {(uint8_t)(3 + R[i].len), 0x62, f->d[2], f->d[3]}};
        for (int b = 0; b < R[i].len; b++) a.d[4 + b] = (uint8_t)(raw >> 8 * (R[i].len - 1 - b));
        CHECK(captur_rx(&bms, &a));
    }
    return true;
}
static void to_ecu(uint16_t id, const uint8_t d[8]) { sent[id - PACK_FAST]++; becm_rx(&ecu, id, d, 8, now); }

static void whole_chain(void)
{
    becm_in_t in = {.key_on = true, .rpm = 1500, .inverter_cV = 25000};
    becm_init(&ecu, &BECM_68S);
    bms_alive = true; cell = 3.7f;
    uint32_t died = 0, zero = 0, opened = 0, closed_at = 0;
    for (now = 1; now < 30000; now++) {
        captur_tx(&bms, now, false, in.closed);
        translator_tick(&tr, &bms, 15, now, to_ecu);
        if (now % 10) continue;
        in.ms = now;
        const becm_out_t *o = becm_step(&ecu, &in);
        if (!in.closed && !died && o->may_close) { in.closed = true; closed_at = now; memset(sent, 0, sizeof sent); }
        if (now == 10000) {
            CHECK(o->dis_W == 21000 && o->chg_W == -10000 && o->soc_cpct == 6177 && abs(o->volts_cV - 25160) < 20);
            CHECK(abs(sent[0] - (int)(now - closed_at) / 20) <= 1 && abs(sent[2] - (int)(now - closed_at) / 100) <= 1);
        }
        if (now == 20000) { bms_alive = false; died = now; }
        if (died && !zero && !o->dis_W) zero = now;
        if (o->open_now && !opened) { opened = now; in.closed = false; }
    }
    CHECK(closed_at && closed_at < 5000 && zero && opened);
    printf("Captur stops answering: zero torque limit after %u ms, contactors told to open after %u ms\n", zero - died, opened - died);
    CHECK(zero - died <= 800 && opened - died <= 1300);
}

int main(void)
{
    frames(); limits(); soc(); lost_data(); faults(); random_frames(400); whole_chain();
    printf("%d checks passed. Battery logic uses %zu bytes of RAM.\n", checks, sizeof(becm_t));
}
