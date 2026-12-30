#include "becm_pack.h"

// Starting values from docs/tuned-mcm-design.md section 5. None is measured.
enum {
    STALE_MS = 100, ZERO_MS = 500, LOST_MS = 1000, CELLS_STALE_MS = 500, ID_LOST_MS = 2500, GOOD_MS = 1000, MAX_DROPS = 3,
    MISMATCH_MS = 2000, OPEN_WAIT_MS = 500, OPEN_DA = 50,
    DIS_FULL_MV = 3400, DIS_ZERO_MV = 3100, CHG_FULL_MV = 3950, CHG_ZERO_MV = 4050, HARD_MIN_MV = 3000, HARD_MAX_MV = 4200,
    HOT_FULL = 40 + 40, HOT_ZERO = 50 + 40, HOT_OPEN = 60 + 40, COLD_HALF = 0 + 40, COLD_NO_CHG = 5 + 40,
    ECO_PCT = 60, RISE_W = 100,                 // per 10 ms step: 10 kW per second
    CLOSE_OVER_CV = 500,                        // inverter this far above the pack: don't close
    SOC_FIXED = 3600, SOC_STEP_MS = 100,        // 0.01 % per 100 ms
    MAX_W = 32000, MAX_CV = 32700,              // Honda's words are signed 16-bit
};
const becm_build_t BECM_34S = {34, 1000, 2700}, BECM_68S = {68, 2000, 4000};

static int32_t min32(int32_t a, int32_t b) { return a < b ? a : b; }

// x scaled from all of it at `full` to none at `none`, in either direction
static int32_t taper(int32_t x, int32_t v, int32_t full, int32_t none)
{
    int32_t n = v - none, span = full - none;
    if (span < 0) { n = -n; span = -span; }
    return n <= 0 ? 0 : n >= span ? x : x * n / span;
}

static uint16_t soc_map(uint16_t real)
{
    static const uint16_t X[] = {0, 2000, 3000, 3500, 8000, 9000}, Y[] = {0, 2400, 4200, 5200, 7400, 8000};
    for (int i = 1; i < 6; i++)
        if (real <= X[i]) return (uint16_t)(Y[i - 1] + (int32_t)(Y[i] - Y[i - 1]) * (real - X[i - 1]) / (X[i] - X[i - 1]));
    return Y[5];
}

void becm_init(becm_t *s, const becm_build_t *b)
{
    uint8_t *raw = (uint8_t *)s;                // Honda's start-up doesn't clear the spare RAM, so clear it here
    for (unsigned i = 0; i < sizeof *s; i++) raw[i] = 0;
    s->build = b;
    s->waiting = true;
    s->out.soc_cpct = SOC_FIXED;
    s->out.reason = R_WAITING;
}

void becm_rx(becm_t *s, uint16_t id, const uint8_t *d, uint8_t len, uint32_t ms)
{
    uint8_t n;
    pack_t p = s->p;
    if (!pack_decode(id, d, len, &p, &n)) return;
    int k = id - PACK_FAST;
    bool first = !(s->seen & 1 << k);
    if (!first && n == s->count[k]) return;     // same counter: a repeat, not news
    s->p = p;
    s->count[k] = n;
    s->t[k] = ms;
    s->seen |= (uint8_t)(1 << k);
    if (id == PACK_CELLS) {                     // two bad readings in a row, so one glitch can't open the contactors
        bool bad = p.cell_min_mV <= HARD_MIN_MV || (p.cell_max_mV != PACK_NA16 && p.cell_max_mV >= HARD_MAX_MV);
        s->hard_cells = bad ? (uint8_t)min32(s->hard_cells + 1, 2) : 0;
    }
}

static uint32_t age(const becm_t *s, int id, uint32_t now)
{
    int k = id - PACK_FAST;
    return s->seen & 1 << k ? now - s->t[k] : UINT32_MAX;
}

static bool usable(const pack_t *p)             // "not available" in anything the limits depend on
{
    return p->volts_cV != PACK_NA16 && p->soc_cpct <= 10000 && p->dis_10w != PACK_NA16 && p->chg_10w != PACK_NA16 &&
           p->cell_min_mV != PACK_NA16 && p->cell_max_mV != PACK_NA16 && p->t_min != PACK_NA8 && p->t_max != PACK_NA8 &&
           p->cell_min_mV <= p->cell_max_mV && p->t_min <= p->t_max;
}

// Reasons that open the contactors at any speed come last in the enum, from R_CELL on.
static becm_reason_t open_reason(becm_t *s, const becm_in_t *in, bool lost)
{
    const pack_t *p = &s->p;
    if (in->crash) return R_CRASH;
    if (s->seen & 2) {
        if (!(p->flags & F_INTERLOCK)) return R_INTERLOCK;
        if ((p->flags & F_INSULATION_MONITORED) && !(p->flags & F_INSULATION_OK)) return R_INSULATION;
    }
    if (s->hard_cells >= 2) return R_CELL;
    if ((s->seen & 4) && p->t_max != PACK_NA8 && p->t_max >= HOT_OPEN) return R_HOT;
    if ((s->seen & 8) && (p->version != PACK_VERSION || p->series != s->build->series)) return R_WRONG_PACK;
    if (lost) return R_STALE;
    int32_t diff = (int32_t)p->volts_cV - in->inverter_cV;
    if (!in->closed || (diff < 0 ? -diff : diff) <= s->build->mismatch_cV) s->t_mismatch = in->ms;
    if (in->ms - s->t_mismatch >= MISMATCH_MS) return R_MISMATCH;
    if (p->flags & F_OPEN) return R_REQUEST;
    if (p->faults & (X_CURRENT | X_BMS | X_BMS_LOST | X_WELDED)) return R_PACK_FAULT;
    return R_NONE;
}

const becm_out_t *becm_step(becm_t *s, const becm_in_t *in)
{
    const pack_t *p = &s->p;
    becm_out_t *o = &s->out;
    uint32_t now = in->ms, a = age(s, PACK_FAST, now), b = age(s, PACK_LIMITS, now), c = age(s, PACK_CELLS, now);
    if (b > a) a = b;
    bool all = s->seen == 15 && usable(p);
    bool stale = !all || a > STALE_MS || c > CELLS_STALE_MS;
    bool lost = s->seen == 15 && (a >= LOST_MS || c >= LOST_MS || age(s, PACK_ID, now) > ID_LOST_MS);

    if (stale) {
        if (!s->stale && !s->waiting && s->drops < MAX_DROPS) s->drops++;
        s->t_good = now;
    }
    s->stale = stale;
    if (a >= ZERO_MS || !all) s->waiting = true;               // once at zero, wait for a second of good data
    else if (!stale && now - s->t_good >= GOOD_MS) s->waiting = false;

    becm_reason_t why = open_reason(s, in, lost);
    if (in->closed && why > s->latched) s->latched = why;       // a worse reason replaces a milder one
    if (in->closed && s->latched) why = s->latched;
    if (s->opened) why = s->latched;
    bool opening = why != R_NONE;
    if (!opening) why = s->drops >= MAX_DROPS ? R_DROPOUTS : s->waiting ? R_WAITING : stale ? R_STALE
                      : p->flags & F_ZERO_TORQUE ? R_REQUEST : R_NONE;
    o->reason = why;

    // limits: the lowest of the BMS limit, the tapers, the age ramp and the mode
    int32_t dis = 0, chg = 0;
    if (in->key_on && all && (why == R_NONE || why == R_STALE) && !opening) {
        dis = p->flags & F_DISCHARGE_OK && !(p->faults & X_CELL_LOW) ? min32(p->dis_10w * 10, MAX_W) : 0;
        chg = p->flags & F_CHARGE_OK && !(p->faults & X_CELL_HIGH) ? min32(p->chg_10w * 10, MAX_W) : 0;
        dis = taper(dis, p->cell_min_mV, DIS_FULL_MV, DIS_ZERO_MV);
        chg = taper(chg, p->cell_max_mV, CHG_FULL_MV, CHG_ZERO_MV);
        dis = taper(dis, p->t_max, HOT_FULL, HOT_ZERO);
        chg = taper(chg, p->t_max, HOT_FULL, HOT_ZERO);
        if (p->faults & X_HOT) dis = chg = 0;
        if (p->t_min < COLD_HALF) dis /= 2;
        if (p->t_min < COLD_NO_CHG || p->faults & X_COLD) chg = 0;
        if (in->eco) dis = dis * ECO_PCT / 100;
        dis = taper(dis, (int32_t)a, STALE_MS, ZERO_MS);
        chg = taper(chg, (int32_t)a, STALE_MS, ZERO_MS);
        dis = taper(dis, (int32_t)c, CELLS_STALE_MS, LOST_MS);
        chg = taper(chg, (int32_t)c, CELLS_STALE_MS, LOST_MS);
    }
    o->dis_W = (int16_t)min32(dis, o->dis_W + RISE_W);          // down at once, up slowly
    o->chg_W = (int16_t)-min32(chg, -o->chg_W + RISE_W);

    // contactors
    if (o->dis_W || o->chg_W) s->t_zero = now;
    if (!in->closed) s->t_zero = now;
    if (opening && in->closed) {
        int32_t amps = in->amps_dA < 0 ? -in->amps_dA : in->amps_dA;
        bool quiet = now - s->t_zero >= OPEN_WAIT_MS || (now != s->t_zero && amps <= OPEN_DA);
        o->open_now = o->open_now || (quiet && (why >= R_CELL || in->rpm < s->build->open_rpm));
        if (o->open_now) s->opened = true;                       // stays open until the next key-on
    }
    o->may_close = in->key_on && !s->opened && why == R_NONE && in->inverter_cV <= p->volts_cV + CLOSE_OVER_CV;

    // reported values: SOC is only for Honda's assist decisions, never for protection
    if (all && !stale) {
        o->volts_cV = (uint16_t)min32(p->volts_cV, MAX_CV);
        uint16_t want = in->commissioning ? SOC_FIXED : soc_map(p->soc_cpct);
        if (!s->soc_started) { o->soc_cpct = want; s->soc_started = true; s->t_soc = now; }
        while (now - s->t_soc >= SOC_STEP_MS) {
            s->t_soc += SOC_STEP_MS;
            if (o->soc_cpct != want) o->soc_cpct = (uint16_t)(o->soc_cpct < want ? o->soc_cpct + 1 : o->soc_cpct - 1);
        }
    } else s->t_soc = now;
    return o;
}

int16_t becm_clamp_torque(const becm_t *s, int16_t cNm, uint16_t rpm)
{
    // 0.01 Nm = W x 954.93 / rpm. Below 500 rpm hold the 500 rpm figure, or starting the engine would divide by zero.
    int32_t r = rpm < 500 ? 500 : rpm;
    int32_t up = s->out.dis_W * 9 / 10 * 955 / r;               // 90 % motor and inverter efficiency
    int32_t down = s->out.chg_W * 955 / r;
    return (int16_t)(cNm > up ? up : cNm < down ? down : cNm);
}
