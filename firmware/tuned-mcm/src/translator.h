// Captur BMS values in, standard pack messages out. A different pack needs only its own version of translator_tick().
#pragma once
#include "captur.h"
#include "pack_can.h"

typedef struct { uint8_t count[PACK_FRAMES]; } translator_t;
typedef void (*pack_send_t)(uint16_t id, const uint8_t d[8]);

void translator_tick(translator_t *t, const captur_t *b, uint8_t contactors, uint32_t ms, pack_send_t send);   // every 1 ms
