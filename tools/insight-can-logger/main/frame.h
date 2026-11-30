// One received CAN frame, as passed from the capture tasks to the network task.
#pragma once
#include <stdint.h>

typedef struct {
    uint32_t ts_us;   // receive time, microseconds since boot (wraps every ~71 min, as GVRET expects)
    uint32_t id;      // 11- or 29-bit identifier
    uint8_t bus;      // 0 = TWAI (connector pins 5/2), 1 = MCP2515 (connector pins 6/3)
    uint8_t ext;      // 1 = 29-bit identifier
    uint8_t len;      // 0-8
    uint8_t data[8];
} can_frame_t;
