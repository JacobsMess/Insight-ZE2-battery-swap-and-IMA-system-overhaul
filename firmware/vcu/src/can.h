// CAN frame and bus names shared by the protocol code, the drivers and the PC tests.
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef enum { BUS_IMA, BUS_F, BUS_PRIV, BUS_COUNT } bus_t;

typedef struct {
    uint32_t id;
    bool ext;          // 29-bit ID
    uint8_t bus;       // bus_t
    uint8_t len;
    uint8_t d[8];
    uint32_t ms;       // receive time
} can_t;

// Provided by the driver (stm32/) or the test. False if the frame couldn't be queued.
bool can_send(const can_t *f);

static inline uint16_t be16(const uint8_t *p) { return (uint16_t)(p[0] << 8 | p[1]); }
static inline uint16_t le16(const uint8_t *p) { return (uint16_t)(p[1] << 8 | p[0]); }
