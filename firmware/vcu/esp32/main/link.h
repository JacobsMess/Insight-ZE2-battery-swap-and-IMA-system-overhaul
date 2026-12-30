// Splits the VCU's serial stream into CAN frames and text lines. No ESP-IDF code: tested on a PC.
#pragma once
#include <stddef.h>
#include "frame.h"

typedef enum { LINK_NONE, LINK_FRAME, LINK_TEXT } link_ev_t;

typedef struct {
    uint8_t buf[256];
    size_t len, checked;     // bytes held, and how many of them have been looked at
    can_frame_t frame;       // valid after LINK_FRAME
    char text[256];          // valid after LINK_TEXT: one line, with its newline
    size_t text_len;
    uint32_t bad;            // bytes thrown away
} link_t;

// Add one byte, then call link_next until it returns LINK_NONE.
void link_put(link_t *l, uint8_t b);
link_ev_t link_next(link_t *l);
