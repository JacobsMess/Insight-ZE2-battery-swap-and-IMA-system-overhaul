#include "serial.h"

#include "config.h"

void frame_close(uint8_t *b, int len)
{
    uint32_t sum = 0;
    for (int i = 0; i < len - 1; i++) sum += b[i];
    b[len - 1] = -sum & 0x7F;
}

bool frame_byte(framer_t *f, int len, uint8_t byte)
{
    if (byte & 0x80) { f->bad += f->n > 0; f->n = 0; }          // a first byte always starts again
    else if (f->n == 0) return false;
    f->b[f->n++] = byte;
    if (f->n < len) return false;
    f->n = 0;
    uint32_t sum = 0;
    for (int i = 0; i < len; i++) sum += f->b[i];
    if (sum & 0x7F) { f->bad++; return false; }
    return true;
}

// ------------------------------------------------------------------ Honda DC-DC
void dcdc_command(float volts, bool run, uint8_t out[DCDC_LEN])
{
    for (int i = 0; i < DCDC_LEN; i++) out[i] = 0;
    out[0] = 0x87;
    out[1] = (uint8_t)((uint8_t)lroundf((clampf(volts, 10, 16.3f) - 10) * 10) | (run ? 0 : 0x40));
    frame_close(out, DCDC_LEN);
}

void dcdc_byte(dcdc_t *d, uint8_t byte, uint32_t now)
{
    if (!frame_byte(&d->rx, DCDC_LEN, byte) || d->rx.b[0] != 0x99) return;
    const uint8_t *b = d->rx.b;
    d->flags = b[1];
    d->temp_c = (float)((b[1] & 1) << 7 | b[2]) - 40;
    d->deaf = b[1] >> 1 & 1;
    d->off = b[1] >> 3 & 1;
    d->fault = b[1] & 0x44;
    d->hv_a = b[8] * 0.2f;
    stamp(&d->t, now);
}

// ------------------------------------------------------------------ Honda MPI
void mpi_byte(mpi_t *m, uint8_t byte, uint32_t now)
{
    if (!frame_byte(&m->rx, MPI_LEN, byte)) return;
    const uint8_t *b = m->rx.b;
    bool fault = b[2] & 3;
    m->status = (uint8_t)((m->status & ~3) | (b[2] & 3));
    if (b[0] == 0xF8) {
        fault |= b[4] >> 2 & 1;
        m->temp_seen = true;
        m->temp_c = b[4] >> 3 & 1 ? MPI_OVERHEAT_C : (float)((b[3] * 2 + (b[4] >> 6)) & 0xFF) - 50;
        m->status = (uint8_t)((m->status & ~0x0C) | (b[4] & 0x0C));
    } else if (b[0] == 0xE6) {
        fault |= b[4] & 3;
        m->untrusted = b[4] >> 1 & 1;
        m->status = (uint8_t)((m->status & ~0x30) | (b[4] & 3) << 4);
    }
    int code = b[1] * 8 + (b[2] >> 4);
    m->volts = (float)code * 0.254f + 10;
    m->volts_ok = code < 1023 && !m->untrusted;
    if (now - m->t_fault > MPI_FAULT_CLEAR_MS) m->faults = 0;
    if (fault) { m->faults++; m->t_fault = now; }
    stamp(&m->t, now);
}

// ------------------------------------------------------------------ block monitor
void blocks_encode(const uint16_t raw[TAPS], uint8_t out[BLOCK_LEN])
{
    out[0] = 0xB5;
    for (int i = 0; i < TAPS; i++) { out[1 + 2 * i] = raw[i] >> 7 & 0x7F; out[2 + 2 * i] = raw[i] & 0x7F; }
    frame_close(out, BLOCK_LEN);
}

void blocks_byte(blocks_t *b, const float open[TAPS], const float gain[TAPS], uint8_t byte, uint32_t now)
{
    if (!frame_byte(&b->rx, BLOCK_LEN, byte) || b->rx.b[0] != 0xB5) return;
    float tap[TAPS + 1] = {0};                                   // tap 4 is the reference
    for (int i = 0; i < TAPS; i++) {
        b->raw[i] = (uint16_t)(b->rx.b[1 + 2 * i] << 7 | b->rx.b[2 + 2 * i]);
        // 3 M from the tap against 50 k: a tap at 0 V pulls the pin to 60/61 of its reading with plug E out
        tap[i < 4 ? i : i + 1] = (b->raw[i] - open[i] * (60 / 61.0f)) * gain[i];
    }
    for (int i = 0; i < TAPS; i++) b->block_v[i] = tap[i + 1] - tap[i];
    b->pack_v = fabsf(tap[TAPS] - tap[0]);
    stamp(&b->t, now);
}
