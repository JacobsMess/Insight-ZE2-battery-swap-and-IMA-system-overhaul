#include "stream.h"

#include <string.h>

// Bus numbers as in tools/insight-can-logger: 0 = F-CAN, 1 = IMA-CAN. The private bus is new
static const uint8_t BUS_NO[BUS_COUNT] = {[BUS_F] = 0, [BUS_IMA] = 1, [BUS_PRIV] = 2};

static uint8_t *put32(uint8_t *p, uint32_t x)
{
    for (int i = 0; i < 4; i++) *p++ = (uint8_t)(x >> 8 * i);
    return p;
}

int gvret_frame(const can_t *f, uint8_t *out)
{
    uint8_t *p = out;
    *p++ = 0xF1;
    *p++ = 0;
    p = put32(p, f->ms * 1000);      // microseconds
    p = put32(p, f->id | (f->ext ? 1u << 31 : 0));
    *p++ = (uint8_t)(f->len | BUS_NO[f->bus] << 4);
    memcpy(p, f->d, f->len);
    p += f->len;
    uint8_t x = 0;                   // GVRET leaves this byte 0; esp32/ checks it and clears it
    for (const uint8_t *q = out; q < p; q++) x ^= *q;
    *p++ = x;
    return (int)(p - out);
}
