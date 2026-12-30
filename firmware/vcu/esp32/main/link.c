#include "link.h"

#include <string.h>

#define BUSES 3

static uint32_t le32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

static void drop(link_t *l, size_t n)
{
    l->len -= n;
    l->checked = 0;
    memmove(l->buf, l->buf + n, l->len);
}

void link_put(link_t *l, uint8_t b)
{
    if (l->len == sizeof l->buf) { drop(l, 1); l->bad++; }
    l->buf[l->len++] = b;
}

// Bytes used by whatever starts at the front: 0 = need more, -1 = not a valid start
static int parse(link_t *l, link_ev_t *ev)
{
    const uint8_t *b = l->buf;
    if (b[0] == 0xF1) {
        if (l->len > 1 && b[1] != 0) return -1;
        if (l->len < 11) return 0;
        size_t n = b[10] & 15, bus = b[10] >> 4;
        if (n > 8 || bus >= BUSES) return -1;
        if (l->len < 12 + n) return 0;
        uint8_t x = 0;
        for (size_t i = 0; i < 12 + n; i++) x ^= b[i];     // the last byte is the XOR of the rest
        if (x) return -1;
        uint32_t id = le32(b + 6);
        l->frame = (can_frame_t){.ts_us = le32(b + 2), .id = id & 0x7FFFFFFF, .ext = id >> 31, .bus = (uint8_t)bus, .len = (uint8_t)n};
        memcpy(l->frame.data, b + 11, n);
        *ev = LINK_FRAME;
        return (int)(12 + n);
    }
    // text: "D,...\n", "F,...\n", "L,...\n" or "M,...\n"
    if (b[0] != 'D' && b[0] != 'F' && b[0] != 'L' && b[0] != 'M') return -1;
    if (l->len > 1 && b[1] != ',') return -1;
    uint8_t last = b[l->len - 1];
    if (last == '\n') {
        memcpy(l->text, b, l->len);
        l->text_len = l->len;
        *ev = LINK_TEXT;
        return (int)l->len;
    }
    return last < ' ' || last > '~' ? -1 : 0;
}

link_ev_t link_next(link_t *l)
{
    // after a bad start, whatever follows it is offered again one byte at a time, as if it had just arrived
    while (l->len) {
        link_ev_t ev = LINK_NONE;
        size_t held = l->len;
        int used = 0;
        for (l->len = l->checked + 1; l->len <= held; l->len++) {
            used = parse(l, &ev);
            if (used) break;
        }
        l->len = held;
        if (!used) { l->checked = held; return LINK_NONE; }
        if (used < 0) { drop(l, 1); l->bad++; continue; }
        drop(l, (size_t)used);
        return ev;
    }
    return LINK_NONE;
}
