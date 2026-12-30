// The dual-mode board's one-wire serial links: Honda DC-DC, Honda MPI and the stock pack's block monitor.
// Honda frames as decoded in analysis/firmware-j-series/dcdc-mpi-serial-links.md. Nothing has been captured on a wire yet.
// All three use Honda's framing: only the first byte has bit 7 set, and the sum of all bytes & 0x7F is 0.
#pragma once
#include "util.h"

enum { DCDC_LEN = 12, MPI_LEN = 6, BLOCK_LEN = 18, TAPS = 8 };

typedef struct { uint8_t b[BLOCK_LEN], n; uint32_t bad; } framer_t;
void frame_close(uint8_t *b, int len);                          // fills in the last byte
bool frame_byte(framer_t *f, int len, uint8_t byte);            // true when f->b holds a good frame

// ---- Honda DC-DC. Send every 50 ms
void dcdc_command(float volts, bool run, uint8_t out[DCDC_LEN]);
typedef struct {
    framer_t rx;
    stamp_t t;
    float temp_c, hv_a;             // hv_a: inferred, 0.2 A a bit on the high voltage side
    bool deaf;                      // it hears no commands
    bool off;                       // not converting (inferred)
    bool fault;                     // internal or temperature sensor fault
    uint8_t flags;                  // byte 1 as sent
} dcdc_t;
void dcdc_byte(dcdc_t *d, uint8_t byte, uint32_t now);

// ---- Honda MPI. Receive only
typedef struct {
    framer_t rx;
    stamp_t t;
    float volts;                    // as the MPI reports it, before any scale
    bool volts_ok;                  // false at the top of its range (270 V), or while the MPI reports an internal fault
    float temp_c;                   // reads very hot while the MPI reports overheating
    bool temp_seen;
    int faults;                     // frames reporting a fault, cleared after 25 s without one
    uint32_t t_fault;
    bool untrusted;
    uint8_t status;                 // b2 bits 0-1, bits 2-3 = F8 b4 bits 2-3, bits 4-5 = E6 b4 bits 0-1
} mpi_t;
void mpi_byte(mpi_t *m, uint8_t byte, uint32_t now);

// ---- Block monitor: raw 14-bit readings of eight taps against the ninth, tap 4. All scaling is done here, so the
// monitor's own program holds no settings
typedef struct {
    framer_t rx;
    stamp_t t;
    uint16_t raw[TAPS];             // taps 0,1,2,3,5,6,7,8
    float block_v[TAPS];            // tap n+1 minus tap n
    float pack_v;                   // positive whichever end of the pack is which
} blocks_t;
void blocks_encode(const uint16_t raw[TAPS], uint8_t out[BLOCK_LEN]);
void blocks_byte(blocks_t *b, const float open[TAPS], const float gain[TAPS], uint8_t byte, uint32_t now);
