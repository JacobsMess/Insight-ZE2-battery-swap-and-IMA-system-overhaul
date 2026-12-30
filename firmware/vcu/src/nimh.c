#include "nimh.h"

#include "config.h"
#include "nimh_tables.h"

static float lookup(const map_t *m, float x, float y)          // bilinear, held at the edges, as Honda's is
{
    int i = 0, j = 0;
    while (i < m->nx - 2 && x > m->x[i + 1]) i++;
    while (j < m->ny - 2 && y > m->y[j + 1]) j++;
    float u = clampf((x - m->x[i]) / (float)(m->x[i + 1] - m->x[i]), 0, 1), v = clampf((y - m->y[j]) / (float)(m->y[j + 1] - m->y[j]), 0, 1);
    const int16_t *a = m->z + j * m->nx + i, *b = a + m->nx;
    return (a[0] + (float)(a[1] - a[0]) * u) * (1 - v) + (b[0] + (float)(b[1] - b[0]) * u) * v;
}

// Seven of the eight tap-to-tap voltages are blocks. The other is a link or the service switch, and reads about zero.
static bool find_blocks(const blocks_t *b, float v[NIMH_BLOCKS])
{
    int n = 0, gaps = 0;
    float sign = b->block_v[0] + b->block_v[1] > 0 ? 1 : -1;
    for (int i = 0; i < TAPS; i++) {
        float x = b->block_v[i] * sign;
        if (fabsf(x) < NIMH_GAP_V) gaps++;
        else if (x > NIMH_BLOCK_VALID_MIN_V && x < NIMH_BLOCK_VALID_MAX_V && n < NIMH_BLOCKS) v[n++] = x;
        else return false;
    }
    return n == NIMH_BLOCKS && gaps == 1;
}

// + = discharge, as in Honda's code. The fine range is used below 35 A and must agree with the normal one
static bool read_current(nimh_t *n, const nimh_in_t *in, bool idle, float *amps)
{
    if (idle && n->zero_n < NIMH_ZERO_SAMPLES) {
        if (fabsf(in->normal_mv - NIMH_ZERO_MV) > NIMH_ZERO_TOL_MV || fabsf(in->fine_mv - NIMH_ZERO_MV) > NIMH_ZERO_TOL_MV) {
            n->zero_n = 0;
            n->zero_normal = n->zero_fine = 0;
            return false;
        }
        n->zero_normal += in->normal_mv / NIMH_ZERO_SAMPLES;
        n->zero_fine += in->fine_mv / NIMH_ZERO_SAMPLES;
        n->zero_n++;
    }
    if (n->zero_n < NIMH_ZERO_SAMPLES) return false;
    float normal = (in->normal_mv - n->zero_normal) / NIMH_NORMAL_MV_PER_A, fine = (in->fine_mv - n->zero_fine) / NIMH_FINE_MV_PER_A;
    bool use_fine = fabsf(normal) < NIMH_FINE_MAX_A;
    *amps = use_fine ? fine : normal;
    // a sensor without its 5 V reads about 0 V, far past the end of its range
    return fabsf(normal) < NIMH_MAX_A && (!use_fine || fabsf(normal - fine) < NIMH_RANGE_MISMATCH_A);
}

static void count_charge(nimh_t *n, float amps, float mean_v, float dis_fade, float chg_fade, bool idle, uint32_t now)
{
    if (!n->soc_started) {                 // nothing is stored over key-off, so start from the resting voltage
        if (!idle) return;
        float t = clampf(n->cold_c * 10, REST_X[0], REST_X[15]);
        int i = 0;
        while (i < 14 && t > REST_X[i + 1]) i++;
        float u = (t - REST_X[i]) / (float)(REST_X[i + 1] - REST_X[i]);
        float empty = (V_EMPTY_Z[i] + (float)(V_EMPTY_Z[i + 1] - V_EMPTY_Z[i]) * u) * 0.01f;
        float full = (V_FULL_Z[i] + (float)(V_FULL_Z[i + 1] - V_FULL_Z[i]) * u) * 0.01f;
        n->soc = clampf((mean_v - empty) / (full - empty) * 100, NIMH_WINDOW_MIN, NIMH_WINDOW_MAX);
        n->soc_started = true;
    }
    n->soc -= amps * (amps < 0 ? NIMH_CHARGE_EFFICIENCY : 1) * DT / NIMH_CAPACITY_AS * 100;
    // Honda's marks: full when the voltage limit has taken away nearly all charge power for 25 s, and the reverse for empty
    if (chg_fade > 0.05f || amps >= 0) n->t_full = now;
    if (dis_fade > 0.05f || amps <= 0) n->t_empty = now;
    if (now - n->t_full >= NIMH_MARK_MS) { n->soc = NIMH_FULL_MARK; n->seen_full = true; n->t_full = now; }
    if (now - n->t_empty >= NIMH_MARK_MS) { n->soc = NIMH_EMPTY_MARK; n->seen_empty = true; n->t_empty = now; }
    n->soc = clampf(n->soc, n->seen_empty ? 0 : NIMH_WINDOW_MIN, n->seen_full ? 100 : NIMH_WINDOW_MAX);
}

// Honda's check for a weak or reversed cell: the spread inside each cooling group against its highest block
static bool unbalanced(const float v[NIMH_BLOCKS])
{
    static const uint8_t FIRST[] = {0, 2, 5, 7};
    for (int g = 0; g < 3; g++) {
        float lo = 1e9f, hi = 0;
        for (int i = FIRST[g]; i < FIRST[g + 1]; i++) { lo = fminf(lo, v[i]); hi = fmaxf(hi, v[i]); }
        if (hi - lo > hi / NIMH_CELLS - 0.70f) return true;
    }
    return false;
}

void nimh_step(nimh_t *n, const nimh_in_t *in, const blocks_t *b, bool idle, captur_t *out, uint32_t now)
{
    float amps = 0, v[NIMH_BLOCKS];
    bool amps_ok = read_current(n, in, idle, &amps);
    bool blocks_ok = fresh(&b->t, now, T_BLOCKS_NIMH_MS) && find_blocks(b, v);
    n->cold_c = fminf(in->temp_c[0], fminf(in->temp_c[1], in->temp_c[2]));
    n->hot_c = fmaxf(in->temp_c[0], fmaxf(in->temp_c[1], in->temp_c[2]));
    bool temps_ok = n->cold_c > NIMH_TEMP_VALID_MIN_C && n->hot_c < NIMH_TEMP_VALID_MAX_C;      // an open or shorted sensor is far outside

    n->dis_w = n->chg_w = out->v[B_DIS_LIMIT] = out->v[B_CHG_LIMIT] = 0;      // until everything below has been read
    if (amps_ok) { out->v[B_CURRENT] = amps; stamp(&out->t[B_CURRENT], now); }
    if (temps_ok) {
        out->v[B_TEMP_MIN] = n->cold_c; stamp(&out->t[B_TEMP_MIN], now);
        out->v[B_TEMP_MAX] = n->hot_c; stamp(&out->t[B_TEMP_MAX], now);
    }
    if (blocks_ok) {
        float sum = 0;
        n->block_min = 1e9f; n->block_max = 0;
        for (int i = 0; i < NIMH_BLOCKS; i++) { sum += v[i]; n->block_min = fminf(n->block_min, v[i]); n->block_max = fmaxf(n->block_max, v[i]); }
        out->v[B_PACK_V] = b->pack_v; out->v[B_CELL_SUM] = sum;
        out->v[B_CELL_MIN] = n->block_min / NIMH_CELLS; out->v[B_CELL_MAX] = n->block_max / NIMH_CELLS;
        out->v[B_INTERLOCK] = 2;                                  // the pack has none: the VCU's own loop does this
        // stamped with the time of the reading, not of this pass
        for (int i = 0; i < 6; i++) stamp(&out->t[(bms_item_t[]){B_PACK_V, B_CELL_SUM, B_CELL_MIN, B_CELL_MAX, B_INTERLOCK, B_HEALTH}[i]], b->t.ms);
        stamp(&out->t_any, b->t.ms);
        if (!unbalanced(v)) n->t_imbalance = now;
        if (now - n->t_imbalance >= NIMH_IMBALANCE_MS) n->imbalance = true;
        else if (n->t_imbalance == now && n->block_max - n->block_min < NIMH_IMBALANCE_CLEAR_V) n->imbalance = false;
    }
    if (!amps_ok || !blocks_ok || !temps_ok) return;              // no limits without all three

    // Voltage: power fades out as the worst block nears Honda's limit for this temperature and current
    float low = 0, high = 1e9f;
    const float t[2] = {n->cold_c * 10, n->hot_c * 10};
    for (int i = 0; i < 2; i++) {
        low = fmaxf(low, lookup(&V_LOW, t[i], amps * 100) * 0.01f);
        high = fminf(high, lookup(&V_HIGH, t[i], amps * 100) * 0.01f);
    }
    float dis = fminf(fade(n->block_min, low + NIMH_FADE_V, low), fade(b->pack_v, NIMH_PACK_MIN_V + NIMH_PACK_FADE_V, NIMH_PACK_MIN_V));
    float chg = fminf(fade(n->block_max, high - NIMH_FADE_V, high), fade(b->pack_v, NIMH_PACK_MAX_V - NIMH_PACK_FADE_V, NIMH_PACK_MAX_V));
    count_charge(n, amps, out->v[B_CELL_SUM] / NIMH_BLOCKS, dis, chg, idle, now);
    if (!n->soc_started) return;
    // Power: Honda's continuous tables, at whichever of the coldest and hottest readings allows less
    float map_dis = fminf(lookup(&DIS_W, t[0], n->soc * 100), lookup(&DIS_W, t[1], n->soc * 100));
    float map_chg = fminf(-lookup(&CHG_W, t[0], n->soc * 100), -lookup(&CHG_W, t[1], n->soc * 100));
    n->dis_w = n->imbalance ? 0 : map_dis * dis;
    n->chg_w = n->imbalance ? 0 : map_chg * chg;
    out->v[B_SOC] = n->soc; out->v[B_DIS_LIMIT] = n->dis_w; out->v[B_CHG_LIMIT] = n->chg_w;
    stamp(&out->t[B_SOC], now); stamp(&out->t[B_DIS_LIMIT], now); stamp(&out->t[B_CHG_LIMIT], now);
}
