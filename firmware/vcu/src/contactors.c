#include "contactors.h"

#include "config.h"

// The motor turns with the engine, and its voltage reaches the bus through the inverter's diodes even with every
// contactor open. A fixed 20 V limit would call that a weld on a car that has already started.
float ct_dead_bus_v(float rpm) { return DEAD_BUS_V + EMF_V_PER_RPM * rpm; }

static void drive(contactors_t *c, bool p, bool pre, bool n, uint32_t now)
{
    bool want[COIL_COUNT] = {[COIL_P] = p, [COIL_PRE] = pre, [COIL_N] = n};
    for (int i = 0; i < COIL_COUNT; i++) {
        if (c->coil[i] != want[i]) c->coil_t0[i] = now;
        c->coil[i] = want[i];
    }
}

static void enter(contactors_t *c, ct_state_t s, uint32_t now) { c->state = s; c->t0 = now; }

static void fail(contactors_t *c, const char *why, uint32_t now)
{
    drive(c, false, false, false, now);
    c->why = why;
    enter(c, CT_FAULT, now);
}

static bool coils_ok(const contactors_t *c, const float *a, uint32_t now)
{
    static const float window[COIL_COUNT][2] = {[COIL_P] = {COIL_MAIN_P_A}, [COIL_PRE] = {COIL_PRECHARGE_A}, [COIL_N] = {COIL_MAIN_N_A}};
    for (int i = 0; i < COIL_COUNT; i++) {
        if (now - c->coil_t0[i] < COIL_SETTLE_MS) continue;
        if (c->coil[i] ? a[i] < window[i][0] || a[i] > window[i][1] : a[i] > COIL_OFF_MAX_A) return false;
    }
    return true;
}

void contactors_step(contactors_t *c, const ct_in_t *in, uint32_t now)
{
    uint32_t dt = now - c->t0;
    bool closing = c->state >= CT_PROVE_N && c->state <= CT_VERIFY;

    if (c->state == CT_FAULT) return;
    if (in->drop) {
        drive(c, false, false, false, now);
        if (c->state != CT_OPEN) enter(c, CT_OPEN, now);
        return;
    }
    if (closing) {
        if (!in->close) { fail(c, "close abandoned", now); return; }
        if (!in->bus_valid || !in->pack_valid) { fail(c, "voltage reading lost while closing", now); return; }
        if (in->bus_v > in->pack_v * 1.05f + 5 && in->bus_v > ct_dead_bus_v(in->rpm)) { fail(c, "bus above pack voltage", now); return; }
    }
    if (c->state != CT_OPEN && !coils_ok(c, in->coil_a, now)) {
        // closed and driving: a sense fault alone must not throw the contactors open under load
        if (closing) { fail(c, "coil current wrong", now); return; }
    }
    switch (c->state) {
    case CT_OPEN:
        if (!in->close || !in->bus_valid || !in->pack_valid || !in->rpm_known || in->rpm > DEAD_CHECK_MAX_RPM) {
            c->t0 = now;    // too fast to tell a weld from the motor's own voltage
            break;
        }
        if (in->bus_v > ct_dead_bus_v(in->rpm)) {    // may only be charge left from a rev or an earlier attempt
            if (dt > BLEED_TIMEOUT_MS) fail(c, "bus live with everything open", now);
            break;
        }
        c->weld_suspected = false;
        drive(c, false, false, true, now);
        enter(c, CT_PROVE_N, now);
        break;
    case CT_PROVE_N:   // main- only: a live bus means main+ or precharge is welded
        if (!in->rpm_known || in->rpm > DEAD_CHECK_MAX_RPM) { drive(c, false, false, false, now); enter(c, CT_OPEN, now); break; }   // try again when it slows
        if (in->bus_v > ct_dead_bus_v(in->rpm)) { fail(c, "bus live with only main- closed: main+ or precharge welded", now); break; }
        if (dt >= MAIN_N_PROVE_MS) {
            drive(c, false, true, true, now);
            enter(c, CT_PRECHARGE, now);
        }
        break;
    case CT_PRECHARGE:
        if (dt > PRECHARGE_TIMEOUT_MS) fail(c, "precharge timeout", now);
        else if (dt > PRECHARGE_HALF_MS && in->bus_v < in->pack_v * 0.5f) fail(c, "precharge too slow: load on the bus?", now);
        else if (in->bus_v > in->pack_v * (2 - PRECHARGE_FRACTION)) {
            // the engine has been revved and the motor has pushed the bus above the pack: open, and try again later
            drive(c, false, false, false, now);
            enter(c, CT_OPEN, now);
        } else if (dt >= COIL_SETTLE_MS && in->pack_recent && in->bus_v >= in->pack_v * PRECHARGE_FRACTION) {
            drive(c, true, true, true, now);
            enter(c, CT_OVERLAP, now);
        }
        break;
    case CT_OVERLAP:
        if (dt < MAIN_PICKUP_MS) break;
        drive(c, true, false, true, now);
        c->start_v = in->bus_v;
        enter(c, CT_VERIFY, now);
        break;
    case CT_VERIFY:
        // an open main+ also starts near 100 %, because precharge filled the bus: the sag gives it away
        if (dt >= CLOSE_VERIFY_MS) {
            if (fabsf(in->bus_v - in->pack_v) > in->pack_v * CLOSE_AGREE) fail(c, "bus and pack disagree after closing", now);
            else if (c->start_v - in->bus_v > in->pack_v * CLOSE_DROOP) fail(c, "bus sagging: main+ did not close", now);
            else enter(c, CT_CLOSED, now);
        }
        break;
    case CT_CLOSED:
        if (!in->close) enter(c, CT_UNLOAD, now);
        break;
    case CT_UNLOAD:
        if (in->current_low || dt >= OPEN_WAIT_MS) {
            c->start_v = in->bus_v;
            drive(c, false, false, true, now);
            enter(c, CT_FALL, now);
        }
        break;
    case CT_FALL:
        if ((in->bus_valid && in->bus_v < c->start_v * 0.95f) || dt >= OPEN_FALL_MS) {
            c->weld_suspected = dt >= OPEN_FALL_MS;
            drive(c, false, false, false, now);
            enter(c, CT_OPEN, now);
        }
        break;
    case CT_FAULT:
        break;
    }
}
