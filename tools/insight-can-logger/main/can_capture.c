#include "can_capture.h"

#include <string.h>
#include "config.h"
#include "diag.h"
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
static const char *volatile s_fault[2];
static const uint32_t s_osc[] = MCP_OSC_CANDIDATES;
#define NUM_OSC (sizeof s_osc / sizeof s_osc[0])
static volatile uint32_t s_osc_hz;
static volatile uint32_t s_bench_tx[2], s_bench_rx[2];

static void bench_count_rx(const can_frame_t *f)
{
    if (BENCH_LOOP_TEST && !f->ext && f->id == (f->bus ? BENCH_ID_BUS0 : BENCH_ID_BUS1)) {
        s_bench_rx[f->bus]++;
    }
}
static volatile bool s_osc_locked;
static volatile bool s_up[2], s_streaming;
static volatile uint32_t s_rate[2];

static void push(const can_frame_t *f)
{
    s_frames[f->bus]++;
    bench_count_rx(f);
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
    twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(PIN_TWAI_TX, PIN_TWAI_RX,
                                                          BENCH_LOOP_TEST ? TWAI_MODE_NORMAL : TWAI_MODE_LISTEN_ONLY);
    g.rx_queue_len = 256;
    g.tx_queue_len = BENCH_LOOP_TEST ? 4 : 0;
    g.alerts_enabled = TWAI_ALERT_RX_QUEUE_FULL | TWAI_ALERT_BUS_ERROR | TWAI_ALERT_RX_FIFO_OVERRUN;
    twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    if (twai_driver_install(&g, &t, &f) != ESP_OK || twai_start() != ESP_OK) {
        ESP_LOGE(TAG, "bus 0: TWAI start failed");
        twai_driver_uninstall();
        return false;
    }
    s_up[0] = true;
    ESP_LOGI(TAG, "bus 0 (TWAI) %s at %lu bit/s", BENCH_LOOP_TEST ? "NORMAL (bench)" : "listen-only",
             (unsigned long)rate);
    return true;
}

// bench build only: one test frame per 100 ms from each bus
static bool bench_due(int bus)
{
    static int64_t next[2];
    int64_t now = esp_timer_get_time();
    if (!BENCH_LOOP_TEST || now < next[bus]) {
        return false;
    }
    next[bus] = now + 100000;
    return true;
}

static void twai_task(void *arg)
{
    uint32_t rate = 0;
    for (;;) {
        if (s_want_rate[0] != rate) {
            rate = s_want_rate[0];
            twai_stop_bus();
            s_fault[0] = NULL;
            if (rate && !twai_start_bus(rate)) {
                s_fault[0] = "TWAI driver would not start at that bitrate";
                rate = 0;
                s_want_rate[0] = 0;
            }
            s_rate[0] = rate;
        }
        if (!s_up[0]) {
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }
        if (bench_due(0)) {
            twai_message_t t = {.identifier = BENCH_ID_BUS0, .data_length_code = 8};
            memcpy(t.data, (const uint8_t[]){0xB0, 0x5E, 0, 0, 0, 0, 0, 0}, 8);
            t.data[7] = (uint8_t)s_bench_tx[0];
            if (twai_transmit(&t, 0) == ESP_OK) {
                s_bench_tx[0]++;
            }
        }
        twai_message_t m;
        if (twai_receive(&m, pdMS_TO_TICKS(BENCH_LOOP_TEST ? 10 : 100)) == ESP_OK) {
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

#define MCP_RETRY_MS 2000

static void mcp_task(void *arg)
{
    uint32_t rate = 0;
    size_t oi = 0;                 // crystal guess in use
    bool restart = false;          // switch crystal guess
    int64_t next_try = 0, guess_t0 = 0;
    uint32_t guess_frames0 = 0, guess_errors0 = 0;
    mcp2515_result_t last = MCP_OK;
    can_frame_t buf[8];
    for (;;) {
        // (re)start on a new bitrate or crystal guess, and keep retrying a failed start: a chip that missed
        // power-up or a marginal joint shouldn't leave bus 1 dead until the next reset
        bool want_change = s_want_rate[1] != rate;
        bool retry = s_want_rate[1] && !s_up[1] && esp_timer_get_time() >= next_try;
        if (want_change || retry || restart) {
            restart = false;
            rate = s_want_rate[1];
            s_up[1] = false;
            mcp2515_result_t r = rate ? mcp2515_start(rate, s_osc[oi]) : MCP_OK;
            s_up[1] = rate && r == MCP_OK;
            s_osc_hz = s_osc[oi];
            s_fault[1] = s_up[1] || !rate ? NULL : mcp2515_result_str(r);
            if (r != last) {
                if (r == MCP_OK) {
                    ESP_LOGI(TAG, "bus 1 (MCP2515) up");
                } else {
                    ESP_LOGE(TAG, "bus 1: %s; retrying every %d s", mcp2515_result_str(r), MCP_RETRY_MS / 1000);
                }
                last = r;
            }
            if (r == MCP_ERR_TIMING) {
                s_want_rate[1] = rate = 0;   // a bitrate we can't make: wait for the host to pick another
            }
            next_try = esp_timer_get_time() + MCP_RETRY_MS * 1000LL;
            s_rate[1] = rate;
            guess_t0 = esp_timer_get_time();
            capture_stats_t st;
            capture_get_stats(&st);
            guess_frames0 = st.frames[1];
            guess_errors0 = st.bus_errors[1];
        }
        if (!s_up[1]) {
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }
        if (bench_due(1)) {
            uint8_t d[8] = {0xB1, 0x5E, 0, 0, 0, 0, 0, (uint8_t)s_bench_tx[1]};
            if (mcp2515_send(BENCH_ID_BUS1, d, 8)) {
                s_bench_tx[1]++;
            }
        }
        int n = mcp2515_receive(buf, 8, BENCH_LOOP_TEST ? 10 : 100);
        for (int i = 0; i < n; i++) {
            push(&buf[i]);
        }

        if (!s_osc_locked) {
            mcp2515_stats_t m;
            mcp2515_get_stats(&m);
            uint32_t ms = (uint32_t)((esp_timer_get_time() - guess_t0) / 1000);
            osc_action_t a = diag_osc_step(s_frames[1] - guess_frames0, m.error_polls - guess_errors0, ms);
            if (a == OSC_LOCK) {
                s_osc_locked = true;
                if (oi == 0) {
                    ESP_LOGI(TAG, "bus 1: receiving, %lu MHz crystal confirmed", (unsigned long)(s_osc[oi] / 1000000));
                } else {
                    ESP_LOGW(TAG, "bus 1: receiving with a %lu MHz crystal, not the %lu MHz on the BOM",
                             (unsigned long)(s_osc[oi] / 1000000), (unsigned long)(s_osc[0] / 1000000));
                }
            } else if (a == OSC_NEXT) {
                oi = (oi + 1) % NUM_OSC;
                ESP_LOGW(TAG, "bus 1: errors but no frames; trying a %lu MHz crystal",
                         (unsigned long)(s_osc[oi] / 1000000));
                restart = true;
            } else if (ms >= OSC_WINDOW_MS) {
                guess_t0 = esp_timer_get_time();   // silent bus: start a fresh window, same guess
                guess_frames0 = s_frames[1];
                guess_errors0 = m.error_polls;
            }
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
    s->bus_errors[0] = s_bus_errors;
    s->bus_errors[1] = m.error_polls;
    s->fault[0] = s_fault[0];
    s->fault[1] = s_fault[1];
    for (int i = 0; i < 2; i++) {
        s->bench_tx[i] = s_bench_tx[i];
        s->bench_rx[i] = s_bench_rx[i];
    }
    s->mcp_osc_hz = s_osc_hz;
    s->mcp_osc_locked = s_osc_locked;
}
