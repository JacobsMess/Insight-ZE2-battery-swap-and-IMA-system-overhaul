#include "vcu.h"

#include <stdio.h>
#include <string.h>

#include "config.h"
#include "motor.h"

void vcu_init(vcu_t *v, const void *flash, bool bad_reset, uint32_t now)
{
    memset(v, 0, sizeof *v);
    if (!params_load(&v->par, flash)) fault_set(&v->faults, F_BAD_PARAMS, true, now);
    v->bad_reset = bad_reset;
    v->t_state = v->t_ign = now;
    v->soc.pct = SOC_COMMISSIONING;
}

static inline bool stock_pack(const vcu_t *v)
{
#ifdef BOARD_DUAL
    return v->par.nimh;
#else
    (void)v;
    return false;
#endif
}

void vcu_rx(vcu_t *v, const can_t *f)
{
#ifdef BOARD_DUAL
    // The OI mini only knows the bus voltage and temperature it was given, so the originals stay in force
    if (v->par.mpi && f->bus == BUS_PRIV && f->id == 0x190 && !f->ext) {
        oi_t o = v->inv;
        if (!oi_rx(&v->inv, f)) return;
        v->mini_bus_v = v->inv.bus_v;
        v->inv.bus_v = o.bus_v;
        v->inv.heatsink_c = o.heatsink_c;
        return;
    }
#endif
    if (f->bus == BUS_PRIV) { if (!oi_rx(&v->inv, f) && !stock_pack(v)) captur_rx(&v->bms, f); }
    else honda_rx(&v->car, f);
}

static void go(vcu_t *v, state_t s, uint32_t now) { v->state = s; v->t_state = now; }

static void set(vcu_t *v, fault_t id, bool active, uint32_t now)
{
    fault_record_t *r = fault_set(&v->faults, id, active, now);
    if (!r) return;
    r->state = (uint8_t)v->state;
    r->contactor = (uint8_t)v->ct.state;
    r->rpm = v->rpm;
    r->cmd_nm = v->tq.cmd_nm;
    r->actual_nm = v->tq.actual_nm;
    r->pack_v = v->bms.v[B_PACK_V];
    r->bus_v = v->inv.bus_v;
    r->pack_a = v->bms.v[B_CURRENT];
    r->cell_min = v->bms.v[B_CELL_MIN];
    r->cell_max = v->bms.v[B_CELL_MAX];
    r->temp_max = v->bms.v[B_TEMP_MAX];
}

static bool held(uint32_t *t0, bool cond, uint32_t now, uint32_t ms)   // cond has been true for ms
{
    if (!cond) *t0 = now;
    return now - *t0 >= ms;
}

static bool rpm_known(const vcu_t *v, uint32_t now)
{
    return fresh(&v->car.t_engine, now, T_ENGINE_MS) || fresh(&v->car.t_f_engine, now, T_ENGINE_MS);
}
static bool closed(const vcu_t *v) { return v->ct.state == CT_CLOSED; }
static inline bool bus_measured(const vcu_t *v, uint32_t now)      // bus voltage read on the bus side of the contactors
{
#ifdef BOARD_DUAL
    if (v->par.mpi) return v->mpi.volts_ok && v->mpi.temp_seen && fresh(&v->mpi.t, now, T_MPI_BUS_MS);
#endif
    return fresh(&v->inv.t_190, now, T_INVERTER_MS);
}
static inline bool inv_ready(const vcu_t *v, uint32_t now)
{
#ifdef BOARD_DUAL
    if (v->par.mpi && !bus_measured(v, now)) return false;
#endif
    return oi_fresh(&v->inv, now, T_INVERTER_MS);
}
static bool inv_running(const vcu_t *v, uint32_t now)
{
    return oi_fresh(&v->inv, now, T_INVERTER_MS) && v->inv.opmode == OI_RUN && v->inv.status & OI_ENABLED;
}

// ------------------------------------------------------------------ measurements
// Speed: the PCM's rpm first, then F-CAN, then the inverter while it's running (it reads 0 while off).
// The last value is kept for 5 s, so losing the bus at speed doesn't look like a stopped engine.
static void read_speed(vcu_t *v, uint32_t now)
{
    const honda_rx_t *c = &v->car;
    if (fresh(&c->t_engine, now, T_ENGINE_MS)) { v->rpm = c->engine_rpm; stamp(&v->t_rpm, now); }
    else if (fresh(&c->t_f_engine, now, T_ENGINE_MS)) { v->rpm = c->f_engine_rpm; stamp(&v->t_rpm, now); }
    else if (inv_running(v, now)) { v->rpm = v->inv.rpm; stamp(&v->t_rpm, now); }
    else if (!fresh(&v->t_rpm, now, RPM_HOLD_MS)) v->rpm = 0;
}

static void read_dcdc(vcu_t *v, const vcu_in_t *in, uint32_t now)
{
#ifdef BOARD_DUAL
    if (v->par.mpi && fresh(&v->dcdc.t, now, T_DCDC_LINK_MS)) {
        set(v, F_DCDC_SENSOR, false, now);
        v->dcdc_w = v->out.dcdc ? v->dcdc.hv_a * v->inv.bus_v : 0;
        return;
    }
#endif
    bool fitted = v->par.dcdc_mv_per_a > 0;
    float a = fitted ? (in->dcdc_mv - v->par.dcdc_zero_mv) / v->par.dcdc_mv_per_a : 0;
    bool bad = !fitted || a < -10 || a > 250;
    set(v, F_DCDC_SENSOR, v->out.dcdc && bad, now);
    v->dcdc_w = !v->out.dcdc ? 0 : bad ? DCDC_ASSUMED_W : fmaxf(a, 0) * in->v12 / DCDC_EFFICIENCY;
}

#ifdef BOARD_DUAL
// MPI mode: bus voltage and temperature come from the MPI's serial line. While that can't be read and the contactors are
// closed, the pack's own voltage stands in, then the last value: the OI mini needs one to keep running at zero torque.
static void read_mpi(vcu_t *v, uint32_t now)
{
    if (!v->par.mpi) return;
    if (bus_measured(v, now)) v->inv.bus_v = v->mpi.volts * v->par.mpi_v_scale;
    else if (!closed(v)) v->inv.bus_v = 0;
    else if (fresh(&v->bms.t[B_PACK_V], now, 1000)) v->inv.bus_v = v->bms.v[B_PACK_V];
    else if (fresh(&v->blocks.t, now, T_BLOCKS_MS)) v->inv.bus_v = v->blocks.pack_v;
    v->inv.heatsink_c = v->mpi.temp_c;
}
#endif

static bool wheel_locked(const vcu_t *v, uint32_t now)
{
    if (!fresh(&v->car.t_wheels, now, T_SPEED_MS)) return false;
    float lo = 1e9f, hi = 0;
    for (int i = 0; i < 4; i++) { lo = fminf(lo, v->car.wheel_kph[i]); hi = fmaxf(hi, v->car.wheel_kph[i]); }
    return hi > WHEEL_LOCK_MIN_KPH && lo < hi * 0.5f;
}

static bool flare(vcu_t *v, uint32_t now)   // over 100 ms
{
    int i = v->hist_i;
    float rise = v->rpm - v->rpm_hist[i], kph = v->car.speed_kph, kph_rise = kph - v->kph_hist[i];
    v->rpm_hist[i] = v->rpm;
    v->kph_hist[i] = kph;
    v->hist_i = (i + 1) % 10;
    return fresh(&v->car.t_speed, now, T_SPEED_MS) && kph > 10 && rise * 10 > FLARE_RPM_S && kph_rise * 10 < 5;
}

// ------------------------------------------------------------------ faults
#ifdef BOARD_DUAL
// A dead inverter at speed charges the stock pack through its diodes. The closed pack is what holds the bus down, so this
// alone gives zero torque, not open contactors. They open once the pack has taken too much, or can't be watched any more.
static void stock_overcharge(vcu_t *v, bool measured, uint32_t now)
{
    const captur_t *b = &v->bms;
    float amps = -b->v[B_CURRENT], limit = b->v[B_CHG_LIMIT];
    bool over = measured && ((limit <= 0 && amps > CHARGE_REFUSED_A) || amps * b->v[B_PACK_V] > limit + NIMH_OVERCHARGE_W);
    bool watched = fresh(&b->t[B_CELL_MAX], now, T_SLOW_MS) && fresh(&b->t[B_TEMP_MAX], now, T_SLOW_MS);
    if (v->state == S_OFF) { v->over_as = 0; v->over_open = false; }
    if (over) v->over_as += amps * CONTROL_MS * 0.001f;
    bool lasting = held(&v->t_over, over, now, CHARGE_REFUSED_MS);
    set(v, F_CHARGE_REFUSED, lasting, now);
    if (lasting && (!watched || v->over_as > NIMH_OVERCHARGE_AS)) v->over_open = true;      // else must_open() leaves them closed
}
#endif

static void check_faults(vcu_t *v, const vcu_in_t *in, uint32_t now)
{
    const captur_t *b = &v->bms;
    bool on = v->state != S_OFF;
    bool hv = v->ct.state != CT_OPEN && v->ct.state != CT_FAULT;       // closing, closed or opening
    bool driving = v->state == S_READY || v->state == S_RUN || v->state == S_LIMP;
    bool amps_ok = fresh(&b->t[B_CURRENT], now, T_CELLS_MS), cells = captur_cells_fresh(b, now, T_CELLS_MS);

    set(v, F_RESET, on && v->bad_reset, now);
    set(v, F_CRASH, on && !in->crash_ok, now);
    set(v, F_INTERLOCK, on && (!in->interlock_ok || (hv && fresh(&b->t[B_INTERLOCK], now, T_SLOW_MS) && b->v[B_INTERLOCK] != 2)), now);
    if (v->out.master_enable && in->coil_supply_v < COIL_SUPPLY_MIN_V && now - v->ct.t_on >= COIL_SETTLE_MS) {
        v->ct.why = "coil supply lost";
        set(v, F_CONTACTOR, true, now);
    }
    if (v->ct.state == CT_FAULT) set(v, F_CONTACTOR, true, now);
    set(v, F_WELD_SUSPECTED, v->ct.weld_suspected, now);

    // battery
    set(v, F_NO_CELL_DATA, driving && !cells, now);
    set(v, F_BMS_SILENT, hv && !fresh(&b->t_any, now, T_BMS_SILENT_MS), now);
    set(v, F_BMS_SLOW, driving && now - v->t_state > T_SLOW_MS && !captur_slow_fresh(b, now, T_SLOW_MS), now);
    set(v, F_CURRENT_INVALID, driving && !amps_ok, now);
    set(v, F_CELL_LOW, held(&v->t_cell_lo, hv && cells && b->v[B_CELL_MIN] <= (stock_pack(v) ? NIMH_CELL_OPEN_MIN_V : CELL_HARD_MIN_V), now, CELL_FAULT_MS), now);
    set(v, F_CELL_HIGH, held(&v->t_cell_hi, hv && cells && b->v[B_CELL_MAX] >= (stock_pack(v) ? NIMH_CELL_OPEN_MAX_V : CELL_HARD_MAX_V), now, CELL_FAULT_MS), now);
    set(v, F_PACK_HOT, hv && fresh(&b->t[B_TEMP_MAX], now, T_SLOW_MS) && b->v[B_TEMP_MAX] >= (stock_pack(v) ? NIMH_TEMP_OPEN_C : TEMP_OPEN_C), now);
    bool refused = hv && amps_ok && fresh(&b->t[B_CHG_LIMIT], now, T_SLOW_MS) && b->v[B_CHG_LIMIT] <= 0 && b->v[B_CURRENT] < -CHARGE_REFUSED_A;
    if (!stock_pack(v)) set(v, F_CHARGE_REFUSED, held(&v->t_refused, refused, now, CHARGE_REFUSED_MS), now);
#ifdef BOARD_DUAL
    else stock_overcharge(v, hv && amps_ok, now);
#endif

    // car. Nothing counts as lost until it has been heard once in this key cycle
    const honda_rx_t *c = &v->car;
    set(v, F_REQUEST_LOST, driving && c->t_request.seen && !fresh(&c->t_request, now, T_REQUEST_MS), now);
    set(v, F_ENGINE_LOST, driving && c->t_engine.seen && !fresh(&c->t_engine, now, T_ENGINE_MS), now);
    set(v, F_CVT_LOST, driving && !fresh(&c->t_cvt, now, T_CVT_MS), now);
    set(v, F_WHEEL_LOCK, driving && wheel_locked(v, now), now);
    set(v, F_FLARE, flare(v, now) && driving, now);

    // R11
    if (on && !v->engine_checked && c->t_engine.seen) {
        v->engine_checked = true;
        if (c->engine_rpm > 300) set(v, F_CVT_HOLD, true, now);        // this VCU has just started, the engine hadn't
    }
    if (c->t_request.seen && in->ima_tx_age_ms <= T_IMA_TX_MS) v->ima_armed = true;
    if (on && v->state != S_SHUTDOWN && v->ima_armed && in->ima_tx_age_ms > T_IMA_TX_MS) set(v, F_CVT_HOLD, true, now);

    // inverter
    set(v, F_INVERTER_LOST, driving && !(oi_fresh(&v->inv, now, T_INVERTER_MS) && fresh(&v->inv.t_echo, now, T_INVERTER_MS)), now);
    if (v->inv_state == INV_ON && oi_fresh(&v->inv, now, T_INVERTER_MS) && !inv_running(v, now)) set(v, F_INVERTER_TRIPPED, true, now);

#ifdef BOARD_DUAL
    if (!v->par.mpi) return;
    set(v, F_MPI_LOST, driving && !fresh(&v->mpi.t, now, T_MPI_MS), now);
    set(v, F_MPI_FAULT, on && v->mpi.faults >= MPI_FAULT_FRAMES, now);
    bool agree = fabsf(v->mini_bus_v - v->inv.bus_v) <= v->inv.bus_v * MINI_BUS_AGREE;
    set(v, F_MINI_BUS_V, held(&v->t_mini_bad, driving && oi_fresh(&v->inv, now, T_INVERTER_MS) && !agree, now, MINI_BUS_BAD_MS), now);
    // stays quiet if no Honda DC-DC has ever answered: another converter may be fitted
    set(v, F_DCDC_LINK, driving && v->dcdc.t.seen && (!fresh(&v->dcdc.t, now, T_DCDC_LINK_MS) || v->dcdc.deaf || v->dcdc.fault), now);
#endif
}

// ------------------------------------------------------------------ inverter start and stop
static void inverter_step(vcu_t *v, bool want, uint32_t now)
{
    bool ok = oi_fresh(&v->inv, now, T_INVERTER_MS);
#ifdef BOARD_DUAL
    if (fault_on(&v->faults, F_MPI_FAULT)) { v->inv_state = INV_IDLE; v->enable = false; return; }
#endif
    if (fault_on(&v->faults, F_INVERTER_TRIPPED) || fault_on(&v->faults, F_INVERTER_START)) { v->inv_state = INV_IDLE; v->enable = false; return; }
    if (!want && v->inv_state != INV_IDLE && (v->rpm < INV_OFF_RPM || v->inv_state != INV_ON || !fresh(&v->inv.t_190, now, 1000))) {
        v->inv_state = INV_IDLE;       // at high rpm it stays on at zero torque until the engine slows (R12)
        v->inv_tries = 0;
    }
    switch (v->inv_state) {
    case INV_IDLE:
    case INV_RETRY:
        v->enable = false;
        if (v->inv_state == INV_RETRY && now - v->t_inv < INV_RETRY_MS) break;
        if (!want || !ok || !rpm_known(v, now) || v->rpm > INV_START_MAX_RPM || v->inv.opmode != OI_OFF) break;
        if (v->inv_tries++ >= INV_START_TRIES) { set(v, F_INVERTER_START, true, now); break; }
        v->enable = true;
        v->inv_state = INV_START;
        v->t_inv = now;
        break;
    case INV_START:
        if (inv_running(v, now)) { v->inv_state = INV_SETTLE; v->t_inv = now; }
        else if (now - v->t_inv >= INV_START_MS) { v->inv_state = INV_RETRY; v->t_inv = now; v->enable = false; }
        break;
    case INV_SETTLE:
        if (ok && !inv_running(v, now)) { v->inv_state = INV_RETRY; v->t_inv = now; v->enable = false; }
        else if (now - v->t_inv >= INV_SETTLE_MS) { v->inv_state = INV_ON; v->inv_tries = 0; }
        break;
    case INV_ON:
        break;
    }
}

// ------------------------------------------------------------------ states
// Opening the contactors at speed lets the motor push the bus to about 310 V. These two faults don't need them open at
// once, so they wait until the engine is below HIGH_RPM (13.7). Everything else opens straight away.
static bool must_open(const vcu_t *v)
{
    uint32_t can_wait = 1u << F_BMS_SILENT | 1u << F_CELL_LOW;
#ifdef BOARD_DUAL
    if (stock_pack(v)) can_wait = (v->rpm < NIMH_OPEN_RPM ? 0 : can_wait) | (v->over_open ? 0 : 1u << F_CHARGE_REFUSED);
    else
#endif
    if (v->rpm < HIGH_RPM) return faults_level(&v->faults) == L_OPEN;
    faults_t f = v->faults;
    f.active &= ~can_wait;
    f.latched &= ~can_wait;
    return faults_level(&f) == L_OPEN;
}

static inline float dead_check_rpm(const vcu_t *v) { return stock_pack(v) ? NIMH_DEAD_CHECK_RPM : DEAD_CHECK_MAX_RPM; }
static bool checks_pass(const vcu_t *v, uint32_t now)
{
    const float *b = v->bms.v;
    return captur_cells_fresh(&v->bms, now, T_CELLS_MS) && captur_slow_fresh(&v->bms, now, T_SLOW_MS) && inv_ready(v, now) &&
           b[B_CELL_MAX] < (stock_pack(v) ? NIMH_CELL_OPEN_MAX_V : CELL_HARD_MAX_V) &&
           b[B_CELL_MIN] > (stock_pack(v) ? NIMH_CELL_OPEN_MIN_V : CELL_HARD_MIN_V) &&
           b[B_TEMP_MAX] < (stock_pack(v) ? NIMH_TEMP_START_C : TEMP_ZERO_C) &&
           fresh(&v->bms.t[B_INTERLOCK], now, T_SLOW_MS) && b[B_INTERLOCK] == 2 &&
           fabsf(b[B_PACK_V] - b[B_CELL_SUM]) <= b[B_CELL_SUM] * PACK_AGREE && v->inv.opmode == OI_OFF &&
           rpm_known(v, now) && v->rpm <= dead_check_rpm(v) && v->inv.bus_v <= ct_dead_bus_v(v->rpm);
}

static void state_step(vcu_t *v, const vcu_in_t *in, uint32_t now)
{
    uint32_t dt = now - v->t_state;
    if (v->state != S_OFF && v->state != S_SHUTDOWN) {
        if (!v->ign) { go(v, S_SHUTDOWN, now); return; }
        if (v->state != S_FAULT && must_open(v)) { go(v, S_FAULT, now); return; }
    }
    switch (v->state) {
    case S_OFF:
        if (!v->ign) break;
        v->car = (honda_rx_t){0};
        v->ima_armed = v->dcdc_ok = false;
        v->inv_tries = 0;
        go(v, S_WAKE, now);
        break;
    case S_WAKE:
        if (captur_cells_fresh(&v->bms, now, T_CELLS_MS) && captur_slow_fresh(&v->bms, now, T_SLOW_MS) && inv_ready(v, now)) go(v, S_CHECK, now);
        else if (dt > WAKE_TIMEOUT_MS) set(v, F_WAKE_TIMEOUT, true, now);
        break;
    case S_CHECK:
        if (checks_pass(v, now)) go(v, S_PRECHARGE, now);
        else if (v->rpm > dead_check_rpm(v)) v->t_state = now;        // engine revving: wait, it isn't a fault
        else if (dt > CHECK_TIMEOUT_MS) set(v, F_CHECK_FAILED, true, now);
        break;
    case S_PRECHARGE:
        if (closed(v)) { v->t_dcdc = now; go(v, S_READY, now); }
        break;
    case S_READY:
    case S_RUN:
    case S_LIMP: {
        if (in->v12 >= DCDC_OK_V) v->dcdc_ok = true;
        set(v, F_DCDC_LOW, now - v->t_dcdc > DCDC_RISE_MS && in->v12 < DCDC_OK_V, now);
        bool run = v->inv_state == INV_ON && fresh(&v->car.t_request, now, T_REQUEST_MS);
        state_t want = !run ? S_READY : faults_level(&v->faults) == L_LIMP ? S_LIMP : S_RUN;
        if (want != v->state) go(v, want, now);
        break;
    }
    case S_FAULT:
        break;                                                         // only key-off leaves here
    case S_SHUTDOWN:
        if (v->inv_state == INV_IDLE && (v->ct.state == CT_OPEN || v->ct.state == CT_FAULT) &&
            (dt > DISCHARGE_TIMEOUT_MS || (bus_measured(v, now) ? v->inv.bus_v < ct_dead_bus_v(v->rpm) : dt > 2000))) {
            faults_key_off(&v->faults);
            v->bad_reset = false;
            v->engine_checked = true;
            v->ct = (contactors_t){0};
            go(v, S_OFF, now);
        }
        break;
    }
}

// ------------------------------------------------------------------ torque
static void torque_step(vcu_t *v, bool amps_ok, uint32_t now)
{
    const honda_rx_t *c = &v->car;
    level_t level = faults_level(&v->faults);
    // precharge skips the slower BMS values, so each must have been read again since the contactors closed
    uint32_t since = now - v->t_dcdc, reread = since < T_SLOW_MS ? since : T_SLOW_MS;
    bool allowed = (v->state == S_RUN || v->state == S_LIMP) && closed(v) && level < L_ZERO && v->inv_state == INV_ON &&
                   inv_running(v, now) && !(v->inv.status & OI_NOT_READY) && captur_slow_fresh(&v->bms, now, reread);

    // reported torque: measured, never assumed. After a zero command the current can take a while to die away.
    if (inv_running(v, now)) v->tq.actual_nm = motor_nm(v->inv.id, v->inv.iq);
    else if (oi_fresh(&v->inv, now, T_INVERTER_MS)) {
        float pack_w = v->bms.v[B_PACK_V] * v->bms.v[B_CURRENT] - v->dcdc_w;
        v->tq.actual_nm = closed(v) && amps_ok ? torque_diode_drag(-pack_w, v->rpm) : 0;
    } else if (!fresh(&v->inv.t_19a, now, INV_HOLD_REPORT_MS)) v->tq.actual_nm = 0;

    limits_step(&v->lim, &(limits_in_t){
        .bms = &v->bms, .inv = &v->inv, .rpm = v->rpm, .dcdc_w = v->dcdc_w, .shaft_w = v->tq.actual_nm * v->rpm * RPM_TO_RADS,
        .torque_cap_nm = level == L_LIMP ? LIMP_NM : 1e6f, .stage = (int)v->par.stage, .allowed = allowed,
        .max_rpm = v->par.max_rpm, .regen_ok = !fault_on(&v->faults, F_WHEEL_LOCK),
#ifdef BOARD_DUAL
        .final = stock_pack(v),
#endif
        .bms_limits_ok = fresh(&v->bms.t[B_DIS_LIMIT], now, T_SLOW_MS) && fresh(&v->bms.t[B_CHG_LIMIT], now, T_SLOW_MS)});

    bool ask = fresh(&c->t_request, now, T_REQUEST_MS) && (c->mode == MODE_IDLE || c->mode == MODE_DRIVE);
    torque_command(&v->tq, ask ? c->request_nm : 0, v->lim.max_nm, v->lim.min_nm);

    float amps = sqrtf(v->inv.id * v->inv.id + v->inv.iq * v->inv.iq);
    bool usable = allowed && amps_ok && !fault_on(&v->faults, F_DCDC_SENSOR);
    if (torque_mismatch(&v->tq, usable, v->rpm, amps, v->inv.bus_v * v->bms.v[B_CURRENT] - v->dcdc_w)) set(v, F_TORQUE_MISMATCH, true, now);
}

// ------------------------------------------------------------------ messages to the car
static float ramp_up(float old, float target) { return fminf(target, old + LIMIT_RAMP_W_MS * CONTROL_MS); }

static void publish(vcu_t *v, bool amps_ok, uint32_t now)
{
    const honda_rx_t *c = &v->car;
    float shaft_w = v->tq.actual_nm * v->rpm * RPM_TO_RADS;
    float inv_w = shaft_w > 0 ? shaft_w / EFFICIENCY : shaft_w * EFFICIENCY;
    float accessory = v->dcdc_w;
    // 13.6: asks the PCM for a little more idle torque, which charges the pack
    if (v->state == S_RUN && c->mode == MODE_IDLE && fresh(&c->t_speed, now, T_SPEED_MS) && c->speed_kph < 0.1f &&
        v->bms.v[B_SOC] < IDLE_CHARGE_MAX_SOC) accessory += v->par.idle_charge_w;

    v->discharge_ramp_w = ramp_up(v->discharge_ramp_w, v->lim.discharge_w);
    v->charge_ramp_w = ramp_up(v->charge_ramp_w, v->lim.charge_w);

    uint8_t i = v->snap_i ^ 1;
    v->snap[i] = (snapshot_t){.ms = now, .active = v->state != S_OFF, .msg = {
        .motor_rpm = v->rpm, .bus_v = v->inv.bus_v * (v->par.report_half_volts ? 0.5f : 1),
        .engine_running = fresh(&c->t_request, now, T_REQUEST_MS) ? c->engine_running : v->rpm > 300,
        .max_nm = v->lim.max_nm, .min_nm = v->lim.min_nm, .actual_nm = v->tq.actual_nm,
        .battery_w = !closed(v) ? 0 : amps_ok ? v->bms.v[B_PACK_V] * v->bms.v[B_CURRENT] : inv_w + v->dcdc_w,
        .charge_target_w = -v->lim.charge_w, .discharge_target_w = v->lim.discharge_w,
        .charge_limit_w = -v->charge_ramp_w, .discharge_limit_w = v->discharge_ramp_w,
        .soc_pct = v->soc.pct, .accessory_w = accessory,
#ifdef BOARD_DUAL
        .dcdc_off = v->par.mpi && v->dcdc.t.seen && (v->dcdc.off || !fresh(&v->dcdc.t, now, T_DCDC_LINK_MS)),
#endif
        .battery_c = fresh(&v->bms.t[B_TEMP_MAX], now, T_SLOW_MS) ? v->bms.v[B_TEMP_MAX] : 20}};
    __atomic_thread_fence(__ATOMIC_SEQ_CST);
    v->snap_i = i;
}

void vcu_tx_1ms(vcu_t *v, uint32_t now)
{
    snapshot_t s = v->snap[v->snap_i];
    v->tx_runs++;
    if (!s.active) return;
    if (now - s.ms > T_SNAPSHOT_MS) {   // control loop stalled: the inverter has stopped too, because its commands have
        s.msg.max_nm = s.msg.min_nm = 0;
        s.msg.battery_w = s.msg.charge_target_w = s.msg.discharge_target_w = s.msg.charge_limit_w = s.msg.discharge_limit_w = 0;
    }
    can_t f;
    if (honda_tx(&s.msg, now, v->tx_ctr, &f)) can_send(&f);
}

void vcu_poll_bms(vcu_t *v, uint32_t now)
{
    if (v->out.bms_12v) captur_tx(&v->bms, now, v->state == S_PRECHARGE, closed(v));
    else v->bms.awake = false;
}

#ifdef BOARD_DUAL
// ------------------------------------------------------------------ dual-mode board
void vcu_serial(vcu_t *v, link_t link, uint8_t byte, uint32_t now)
{
    if (link == LINK_DCDC) dcdc_byte(&v->dcdc, byte, now);
    else if (link == LINK_MPI) mpi_byte(&v->mpi, byte, now);
    else blocks_byte(&v->blocks, v->par.tap_open, v->par.tap_gain, byte, now);
}

static void dual_outputs(vcu_t *v, uint32_t now)
{
    vcu_out_t *o = &v->out;
    bool mpi = v->par.mpi && v->state != S_OFF;
    o->mini_12v = mpi;
    if (v->par.mpi) {
        o->inverter_12v = false;
        o->cooling = mpi;                       // relay 2 feeds the MPI as well as the fan
    }
    // the gates stop in the same pass as main+ is told to open, long before it does
    o->gates = mpi && v->enable && o->coil[COIL_P] && (v->ct.state == CT_CLOSED || v->ct.state == CT_UNLOAD);
    o->mini_udc = mpi ? clampf(v->inv.bus_v / v->par.mini_full_v, 0, 1) : 0;
    o->mini_tmphs = mpi ? clampf(v->par.mini_tmp_zero + v->par.mini_tmp_per_c * v->inv.heatsink_c, 0, 1) : 0;

    // Honda DC-DC: the PCM picks the voltage, as with the stock MCM
    o->dcdc_send = mpi && now - v->t_dcdc_send >= DCDC_SEND_MS;
    if (!o->dcdc_send) return;
    v->t_dcdc_send = now;
    bool asked = fresh(&v->car.t_dcdc, now, T_24F_MS);
    dcdc_command(asked ? clampf(v->car.dcdc_v, DCDC_MIN_V, DCDC_MAX_V) : DCDC_DEFAULT_V, o->dcdc && (!asked || v->car.dcdc_run), o->dcdc_frame);
}
#endif

// ------------------------------------------------------------------ the 10 ms pass
void vcu_control(vcu_t *v, const vcu_in_t *in, uint32_t now)
{
    if (in->ignition == v->ign) v->t_ign = now;
    else if (now - v->t_ign >= (v->ign ? IGN_OFF_MS : IGN_ON_MS)) { v->ign = in->ignition; v->t_ign = now; }

    read_speed(v, now);
#ifdef BOARD_DUAL
    if (v->ct.state != CT_OPEN || v->ct.coil[COIL_P] || v->ct.coil[COIL_PRE]) v->t_live = now;
    if (stock_pack(v)) nimh_step(&v->nimh, &in->nimh, &v->blocks, now - v->t_live > NIMH_IDLE_MS, &v->bms, now);
    read_mpi(v, now);
#endif
    read_dcdc(v, in, now);
    check_faults(v, in, now);
    state_step(v, in, now);

    bool driving = v->state == S_READY || v->state == S_RUN || v->state == S_LIMP;
    bool amps_ok = fresh(&v->bms.t[B_CURRENT], now, T_CELLS_MS);
    inverter_step(v, driving && v->dcdc_ok, now);
    torque_step(v, amps_ok, now);
#ifdef BOARD_DUAL
    if (stock_pack(v)) v->soc.pct = v->par.commissioning || !v->nimh.soc_started ? SOC_COMMISSIONING : v->nimh.soc;     // already on Honda's scale
    else
#endif
    soc_step(&v->soc, v->par.commissioning, fresh(&v->bms.t[B_SOC], now, T_SLOW_MS), v->bms.v[B_SOC]);

    // contactors. Shutdown waits for the inverter; crash, interlock and a lost coil supply skip the sequence
    bool shut = v->state == S_SHUTDOWN && v->inv_state == INV_IDLE && (!stock_pack(v) || v->rpm < NIMH_OPEN_RPM);
    bool drop = fault_on(&v->faults, F_CRASH) || fault_on(&v->faults, F_INTERLOCK) || fault_on(&v->faults, F_RESET) || v->state == S_OFF ||
                (fault_on(&v->faults, F_CONTACTOR) && v->ct.state != CT_FAULT);
    // the motor's voltage passes the stock pack's from about 2,300 rpm, so main+ also waits for low revs there
    contactors_step(&v->ct, &(ct_in_t){
        .close = !(shut || v->state == S_FAULT || v->state == S_OFF || v->state == S_WAKE || v->state == S_CHECK),
        .drop = drop, .bus_valid = bus_measured(v, now),
        .pack_valid = fresh(&v->bms.t[B_PACK_V], now, 1000), 
        .pack_recent = fresh(&v->bms.t[B_PACK_V], now, PACK_RECENT_MS) && (!stock_pack(v) || v->rpm <= NIMH_DEAD_CHECK_RPM), .bus_v = v->inv.bus_v, .pack_v = v->bms.v[B_PACK_V], .rpm = v->rpm, .rpm_known = rpm_known(v, now) && (!stock_pack(v) || v->rpm <= NIMH_DEAD_CHECK_RPM),
        .current_low = hypotf(v->inv.id, v->inv.iq) < OPEN_CURRENT_A && (!amps_ok || fabsf(v->bms.v[B_CURRENT]) < OPEN_CURRENT_A),
        .coil_a = {in->coil_a[0], in->coil_a[1]}}, now);

    can_t f;
    bool on = v->state != S_OFF;
    if (on) { oi_tx(&v->inv, motor_amps(v->tq.cmd_nm), v->enable, &f); can_send(&f); }
    publish(v, amps_ok, now);

    vcu_out_t *o = &v->out;
    for (int i = 0; i < COIL_COUNT; i++) o->coil[i] = v->ct.coil[i];
    o->master_enable = v->ct.coil[COIL_P] || v->ct.coil[COIL_PRE];
    o->inverter_12v = o->bms_12v = o->hold = on;
#ifdef BOARD_DUAL
    if (stock_pack(v)) o->bms_12v = false;
#endif
    o->dcdc = closed(v) && (driving || (v->state == S_SHUTDOWN && !shut));
    o->vlo_low = on ? v->par.vlo_low_pct * 0.01f : 0;
    float hot = in->coolant_c;
#ifdef BOARD_DUAL
    if (stock_pack(v)) hot = v->nimh.hot_c < NIMH_TEMP_VALID_MAX_C ? v->nimh.hot_c + NIMH_FAN_OFFSET_C : FAN_FULL_C;
#endif
    if (oi_fresh(&v->inv, now, 1000)) hot = fmaxf(hot, v->inv.heatsink_c - 5);
    o->fan = on && hot > (o->fan > 0 ? FAN_OFF_C : FAN_ON_C) ? FAN_MIN + (1 - FAN_MIN) * fade(hot, FAN_FULL_C, FAN_ON_C) : 0;
    o->pump = closed(v) || o->fan > 0 ? 1 : 0;
    o->cooling = o->pump > 0;
#ifdef BOARD_DUAL
    dual_outputs(v, now);
#endif
}

// ------------------------------------------------------------------ log lines. Whole numbers: no heap, no float printing
const char *const VCU_LOG_HEADER = "D,ms,state,contactor,inverter,faults,rpm,mode,request_cNm,cmd_cNm,actual_cNm,max_cNm,min_cNm,"
                                   "pack_dV,bus_dV,pack_dA,cell_min_mV,cell_max_mV,temp_max_C,soc_c%,reported_c%,dis_W,chg_W,dcdc_W\n";

int vcu_log_line(const vcu_t *v, char *buf, int n, uint32_t now)
{
    const float *b = v->bms.v;
    return snprintf(buf, (size_t)n, "D,%lu,%d,%d,%d,%lx,%d,%x,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", (unsigned long)now,
        v->state, v->ct.state, v->inv_state, (unsigned long)(v->faults.active | v->faults.latched), (int)v->rpm, v->car.mode,
        (int)(v->car.request_nm * 100), (int)(v->tq.cmd_nm * 100), (int)(v->tq.actual_nm * 100), (int)(v->lim.max_nm * 100),
        (int)(v->lim.min_nm * 100), (int)(b[B_PACK_V] * 10), (int)(v->inv.bus_v * 10), (int)(b[B_CURRENT] * 10),
        (int)(b[B_CELL_MIN] * 1000), (int)(b[B_CELL_MAX] * 1000), (int)b[B_TEMP_MAX], (int)(b[B_SOC] * 100), (int)(v->soc.pct * 100),
        (int)v->lim.discharge_w, (int)v->lim.charge_w, (int)v->dcdc_w);
}

int vcu_fault_line(const fault_record_t *r, char *buf, int n)
{
    return snprintf(buf, (size_t)n, "F,%lu,%s,state=%d,ct=%d,rpm=%d,cmd=%d,actual=%d,pack_dV=%d,bus_dV=%d,pack_dA=%d,min_mV=%d,max_mV=%d,temp=%d\n",
        (unsigned long)r->ms, fault_name((fault_t)r->fault), r->state, r->contactor, (int)r->rpm, (int)(r->cmd_nm * 100),
        (int)(r->actual_nm * 100), (int)(r->pack_v * 10), (int)(r->bus_v * 10), (int)(r->pack_a * 10), (int)(r->cell_min * 1000),
        (int)(r->cell_max * 1000), (int)r->temp_max);
}

#ifdef BOARD_DUAL
// raw is what params.py needs to calibrate the taps
const char *const VCU_DUAL_HEADER = "M,ms,bus_dV,mini_dV,mpi_dV,mpi_C,mpi_status,dcdc_dA,dcdc_C,dcdc_flags,blocks_age,blk1_cV,blk2,blk3,blk4,blk5,blk6,blk7,blk8,"
                                    "raw0,raw1,raw2,raw3,raw5,raw6,raw7,raw8\n";

int vcu_dual_line(const vcu_t *v, char *buf, int n, uint32_t now)
{
    const float *b = v->blocks.block_v;
    const uint16_t *r = v->blocks.raw;
    long age = v->blocks.t.seen ? (long)(now - v->blocks.t.ms) : -1;
    return snprintf(buf, (size_t)n, "M,%lu,%d,%d,%d,%d,%x,%d,%d,%x,%ld,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", (unsigned long)now,
        (int)(v->inv.bus_v * 10), (int)(v->mini_bus_v * 10), (int)(v->mpi.volts * 10), (int)v->mpi.temp_c, v->mpi.status,
        (int)(v->dcdc.hv_a * 10), (int)v->dcdc.temp_c, v->dcdc.flags, age,
        (int)(b[0] * 100), (int)(b[1] * 100), (int)(b[2] * 100), (int)(b[3] * 100), (int)(b[4] * 100), (int)(b[5] * 100), (int)(b[6] * 100), (int)(b[7] * 100),
        r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7]);
}
#endif
