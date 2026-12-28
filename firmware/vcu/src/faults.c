#include "faults.h"

#include "config.h"

static const struct { const char *name; uint8_t level; bool latched; } INFO[F_COUNT] = {
#define X(n, l, k) {#n, l, k},
    FAULT_LIST(X)
#undef X
};
_Static_assert(F_COUNT <= 32, "faults are bits in a uint32_t");

fault_record_t *fault_set(faults_t *f, fault_t id, bool active, uint32_t now)
{
    uint32_t bit = 1u << id;
    if (!active) {
        // a limp fault stays until it has been clear for LIMP_CLEAR_MS
        if (f->active & bit && (INFO[id].level != L_LIMP || now - f->cleared_ms[id] >= LIMP_CLEAR_MS)) f->active &= ~bit;
        return 0;
    }
    f->cleared_ms[id] = now;
    bool is_new = !fault_on(f, id);
    f->active |= bit;
    if (INFO[id].latched) f->latched |= bit;
    if (!is_new) return 0;
    fault_record_t *r = &f->log[f->n_log++ % 32];
    *r = (fault_record_t){.ms = now, .fault = (uint8_t)id};
    return r;
}

bool fault_on(const faults_t *f, fault_t id) { return (f->active | f->latched) >> id & 1; }

level_t faults_level(const faults_t *f)
{
    level_t l = L_OK;
    for (int i = 0; i < F_COUNT; i++)
        if (fault_on(f, (fault_t)i) && INFO[i].level > l) l = (level_t)INFO[i].level;
    return l;
}

void faults_key_off(faults_t *f) { f->active = f->latched = 0; }
const char *fault_name(fault_t id) { return INFO[id].name; }
