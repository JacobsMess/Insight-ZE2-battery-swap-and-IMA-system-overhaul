// Fault table, latching and history (design section 13.7).
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef enum { L_OK, L_WARN, L_LIMP, L_ZERO, L_OPEN } level_t;

// name, level, latched until key-off. Limp faults that aren't latched clear after LIMP_CLEAR_MS.
#ifdef BOARD_DUAL
#define DUAL_FAULTS(X) \
    X(DCDC_LINK,        L_WARN, false)  /* Honda DC-DC silent, not hearing the VCU, or reporting a fault */ \
    X(MPI_LOST,         L_ZERO, false) \
    X(MPI_FAULT,        L_ZERO, true)   /* short circuit or internal fault: gates off */ \
    X(MINI_BUS_V,       L_ZERO, false)  /* the OI mini reads a different bus voltage from the one it was given */
#else
#define DUAL_FAULTS(X)
#endif
#define FAULT_LIST(X) \
    DUAL_FAULTS(X) \
    X(BMS_SLOW,         L_WARN, false)  /* one BMS value late */ \
    X(DCDC_LOW,         L_WARN, false)  /* 12 V hasn't risen with the DC-DC on */ \
    X(DCDC_SENSOR,      L_WARN, false) \
    X(CURRENT_INVALID,  L_WARN, false)  /* 900D missing or not valid: the torque check is suspended */ \
    X(WHEEL_LOCK,       L_WARN, false) \
    X(FLARE,            L_WARN, false)  /* log only */ \
    X(WELD_SUSPECTED,   L_WARN, false)  /* bus didn't fall after main+ opened */ \
    X(BAD_PARAMS,       L_WARN, true) \
    X(TORQUE_MISMATCH,  L_LIMP, true) \
    X(CVT_LOST,         L_LIMP, false) \
    X(REQUEST_LOST,     L_ZERO, false) \
    X(ENGINE_LOST,      L_ZERO, false) \
    X(INVERTER_LOST,    L_ZERO, false) \
    X(INVERTER_TRIPPED, L_ZERO, true) \
    X(INVERTER_START,   L_ZERO, true) \
    X(NO_CELL_DATA,     L_ZERO, false) \
    X(CVT_HOLD,         L_ZERO, true)   /* R11: the CVT may be using its fixed torque map */ \
    X(WAKE_TIMEOUT,     L_OPEN, true) \
    X(CHECK_FAILED,     L_OPEN, true) \
    X(CONTACTOR,        L_OPEN, true) \
    X(BMS_SILENT,       L_OPEN, true) \
    X(CELL_LOW,         L_OPEN, true) \
    X(CELL_HIGH,        L_OPEN, true) \
    X(PACK_HOT,         L_OPEN, true) \
    X(CHARGE_REFUSED,   L_OPEN, true)   /* pack refuses charge while the motor is forcing it in */ \
    X(INTERLOCK,        L_OPEN, true) \
    X(CRASH,            L_OPEN, true) \
    X(RESET,            L_OPEN, true)   /* watchdog or software reset while the key was on */

typedef enum {
#define X(n, l, k) F_##n,
    FAULT_LIST(X)
#undef X
    F_COUNT
} fault_t;

typedef struct {
    uint32_t ms;
    uint8_t fault, state, contactor;
    float rpm, cmd_nm, actual_nm, pack_v, bus_v, pack_a, cell_min, cell_max, temp_max;
} fault_record_t;

typedef struct {
    uint32_t active, latched;             // bit per fault
    uint32_t cleared_ms[F_COUNT];
    fault_record_t log[32];
    uint32_t n_log;                       // total written; the ring holds the last 32
} faults_t;

// Returns a record to fill in if this is a new fault, else 0.
fault_record_t *fault_set(faults_t *f, fault_t id, bool active, uint32_t now);
bool fault_on(const faults_t *f, fault_t id);
level_t faults_level(const faults_t *f);
void faults_key_off(faults_t *f);
const char *fault_name(fault_t id);
