#include "can_capture.h"

#include <string.h>
#include "config.h"
#include "driver/twai.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "frame.h"
#include "freertos/task.h"
#include "mcp2515.h"

static const char *TAG = "capture";

static QueueHandle_t s_q;
static volatile uint32_t s_want_rate[2];   // bitrate requested by the host; 0 = bus disabled
static volatile uint32_t s_frames[2], s_dropped[2], s_bus_errors, s_twai_overruns;
static volatile bool s_up[2], s_streaming;
static volatile uint32_t s_rate[2];

static void push(const can_frame_t *f)
{
    s_frames[f->bus]++;
    if (s_streaming && xQueueSend(s_q, f, 0) != pdTRUE) {
        s_dropped[f->bus]++;   // never block a capture task: drop and count instead
    }
}

void capture_set_streaming(bool on)
{
    s_streaming = on;
}

// ---- bus 0: TWAI ----

static bool twai_timing(uint32_t rate, twai_timing_config_t *t)
{
    switch (rate) {
    case 1000000: *t = (twai_timing_config_t)TWAI_TIMING_CONFIG_1MBITS(); return true;
    case 800000: *t = (twai_timing_config_t)TWAI_TIMING_CONFIG_800KBITS(); return true;
    case 500000: *t = (twai_timing_config_t)TWAI_TIMING_CONFIG_500KBITS(); return true;
    case 250000: *t = (twai_timing_config_t)TWAI_TIMING_CONFIG_250KBITS(); return true;
    case 125000: *t = (twai_timing_config_t)TWAI_TIMING_CONFIG_125KBITS(); return true;
    case 100000: *t = (twai_timing_config_t)TWAI_TIMING_CONFIG_100KBITS(); return true;
    case 50000: *t = (twai_timing_config_t)TWAI_TIMING_CONFIG_50KBITS(); return true;
    default: return false;
    }
}

static void twai_stop_bus(void)
{
    if (s_up[0]) {
        twai_stop();
        twai_driver_uninstall();
        s_up[0] = false;
    }
}

static bool twai_start_bus(uint32_t rate)
{
    twai_timing_config_t t;
    if (!twai_timing(rate, &t)) {
        ESP_LOGE(TAG, "bus 0: %lu bit/s not supported", (unsigned long)rate);
        return false;
    }
    twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(PIN_TWAI_TX, PIN_TWAI_RX, TWAI_MODE_LISTEN_ONLY);
    g.rx_queue_len = 256;
    g.tx_queue_len = 0;
    g.alerts_enabled = TWAI_ALERT_RX_QUEUE_FULL | TWAI_ALERT_BUS_ERROR | TWAI_ALERT_RX_FIFO_OVERRUN;
    twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    if (twai_driver_install(&g, &t, &f) != ESP_OK || twai_start() != ESP_OK) {
        ESP_LOGE(TAG, "bus 0: TWAI start failed");
        twai_driver_uninstall();
        return false;
    }
    s_up[0] = true;
    ESP_LOGI(TAG, "bus 0 (TWAI) listen-only at %lu bit/s", (unsigned long)rate);
    return true;
}

static void twai_task(void *arg)
{
    uint32_t rate = 0;
    for (;;) {
        if (s_want_rate[0] != rate) {
            rate = s_want_rate[0];
            twai_stop_bus();
            if (rate && !twai_start_bus(rate)) {
                rate = 0;
                s_want_rate[0] = 0;
            }
            s_rate[0] = rate;
        }
        if (!s_up[0]) {
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }
        twai_message_t m;
        if (twai_receive(&m, pdMS_TO_TICKS(100)) == ESP_OK) {
            if (m.rtr) {
                continue;
            }
            can_frame_t f = {.ts_us = (uint32_t)esp_timer_get_time(), .id = m.identifier, .bus = 0,
                             .ext = m.extd, .len = m.data_length_code > 8 ? 8 : m.data_length_code};
            memcpy(f.data, m.data, 8);
            push(&f);
        }
        uint32_t alerts;
        if (twai_read_alerts(&alerts, 0) == ESP_OK) {
            if (alerts & (TWAI_ALERT_RX_QUEUE_FULL | TWAI_ALERT_RX_FIFO_OVERRUN)) {
                s_twai_overruns++;
            }
            if (alerts & TWAI_ALERT_BUS_ERROR) {
                s_bus_errors++;
            }
        }
    }
}

// ---- bus 1: MCP2515 ----

static void mcp_task(void *arg)
{
    uint32_t rate = 0;
    can_frame_t buf[8];
    for (;;) {
        if (s_want_rate[1] != rate) {
            rate = s_want_rate[1];
            s_up[1] = rate && mcp2515_start(rate);
            if (rate && !s_up[1]) {
                rate = 0;
                s_want_rate[1] = 0;
            }
            s_rate[1] = rate;
        }
        if (!s_up[1]) {
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }
        int n = mcp2515_receive(buf, 8, 100);
        for (int i = 0; i < n; i++) {
            push(&buf[i]);
        }
    }
}

QueueHandle_t capture_start(uint32_t bitrate0, uint32_t bitrate1)
{
    s_q = xQueueCreate(FRAME_QUEUE_LEN, sizeof(can_frame_t));
    s_want_rate[0] = bitrate0;
    s_want_rate[1] = bitrate1;
    // core 1: away from Wi-Fi/lwIP (core 0); above the network task so capture always wins
    xTaskCreatePinnedToCore(twai_task, "twai", 4096, NULL, 20, NULL, 1);
    xTaskCreatePinnedToCore(mcp_task, "mcp2515", 4096, NULL, 21, NULL, 1);
    return s_q;
}

void capture_set_bus(int bus, uint32_t bitrate, bool enabled)
{
    if (bus >= 0 && bus < 2) {
        s_want_rate[bus] = enabled ? bitrate : 0;
    }
}

void capture_get_stats(capture_stats_t *s)
{
    mcp2515_stats_t m;
    mcp2515_get_stats(&m);
    for (int i = 0; i < 2; i++) {
        s->frames[i] = s_frames[i];
        s->up[i] = s_up[i];
        s->bitrate[i] = s_rate[i];
        s->dropped[i] = s_dropped[i];
    }
    s->hw_overruns[0] = s_twai_overruns;
    s->hw_overruns[1] = m.overflows;
    s->bus_errors = s_bus_errors;
}
