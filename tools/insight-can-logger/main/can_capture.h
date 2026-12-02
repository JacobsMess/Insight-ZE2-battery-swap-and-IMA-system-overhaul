// Capture both buses, listen-only, into one frame queue read by the network task.
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

typedef struct {
    uint32_t frames[2];      // received per bus
    uint32_t dropped[2];     // queue full (network not keeping up)
    uint32_t hw_overruns[2]; // lost inside the CAN controller
    uint32_t bus_errors[2];  // bus errors seen (TWAI events; MCP2515: 100 ms windows with an error)
    bool up[2];
    uint32_t bitrate[2];
    const char *fault[2];    // why a wanted bus is down, or NULL
    uint32_t bench_tx[2];    // bench build: test frames sent by each bus
    uint32_t bench_rx[2];    // bench build: the other bus's test frames received by each bus
    uint32_t mcp_osc_hz;     // bus 1 crystal guess in use
    bool mcp_osc_locked;     // true once frames have confirmed that guess
} capture_stats_t;

// Start both capture tasks on core 1. Returns the queue of can_frame_t.
QueueHandle_t capture_start(uint32_t bitrate0, uint32_t bitrate1);

// Ask a bus to restart at a new bitrate (0 = disable). Applied by its task within ~100 ms.
void capture_set_bus(int bus, uint32_t bitrate, bool enabled);

// Frames are queued only while a client is streaming; otherwise they are just counted.
void capture_set_streaming(bool on);

void capture_get_stats(capture_stats_t *s);
