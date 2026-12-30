// Pack translator on the CAN logger board: Captur BMS on bus 0 (TWAI), IMA-CAN on bus 1 (MCP2515).
// Fit no 120 ohm resistor on the IMA-CAN side.
#include <string.h>

#include "config.h"          // the logger's pins
#include "driver/twai.h"
#include "esp_log.h"
#include "esp_task_wdt.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "mcp2515.h"
#include "translator.h"

static const char *TAG = "pack";
static captur_t s_bms;
static translator_t s_tr;
static uint32_t s_sent, s_lost;

bool can_send(const can_t *f)          // called by captur.c
{
    twai_message_t m = {.identifier = f->id, .extd = f->ext, .data_length_code = f->len};
    memcpy(m.data, f->d, f->len);
    return twai_transmit(&m, 0) == ESP_OK;
}

static void send_ima(uint16_t id, const uint8_t d[8])
{
    can_frame_t f = {.id = id, .bus = 1, .len = 8};
    memcpy(f.data, d, 8);
    if (mcp2515_send_frame(&f)) s_sent++; else s_lost++;
}

// The board's crystal may be 8, 16 or 20 MHz. Listen until frames arrive cleanly, and only then join the bus.
static void join_ima(void)
{
    static const uint32_t osc[] = MCP_OSC_CANDIDATES;
    for (unsigned i = 0;; i = (i + 1) % (sizeof osc / sizeof osc[0])) {
        mcp2515_result_t r = mcp2515_start(500000, osc[i], false);
        if (r != MCP_OK) { ESP_LOGE(TAG, "IMA-CAN: %s", mcp2515_result_str(r)); vTaskDelay(500); continue; }
        mcp2515_stats_t a, b;
        mcp2515_get_stats(&a);
        can_frame_t in[8];
        int n = 0;
        for (int64_t end = esp_timer_get_time() + 1000000; esp_timer_get_time() < end;) n += mcp2515_receive(in, 8, 20);
        mcp2515_get_stats(&b);
        if (n < 100 || b.error_polls != a.error_polls) continue;
        if (mcp2515_start(500000, osc[i], true) == MCP_OK) { ESP_LOGI(TAG, "IMA-CAN joined, %lu Hz crystal", (unsigned long)osc[i]); return; }
    }
}

static void translator_task(void *arg)
{
    join_ima();
    twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(PIN_TWAI_TX, PIN_TWAI_RX, TWAI_MODE_NORMAL);
    g.rx_queue_len = 64;
    g.tx_queue_len = 16;
    g.alerts_enabled = TWAI_ALERT_BUS_OFF | TWAI_ALERT_BUS_RECOVERED;
    const twai_timing_config_t t = TWAI_TIMING_CONFIG_500KBITS();
    const twai_filter_config_t all = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    ESP_ERROR_CHECK(twai_driver_install(&g, &t, &all));
    ESP_ERROR_CHECK(twai_start());
    ESP_ERROR_CHECK(esp_task_wdt_add(NULL));

    uint8_t state = 0;                 // Honda's battery state from 0x179 B5: 1, 2 starting (inferred), 3 running
    uint32_t t_state = 0;
    uint32_t done = (uint32_t)(esp_timer_get_time() / 1000);
    TickType_t wake = xTaskGetTickCount();
    for (;;) {
        vTaskDelayUntil(&wake, 1);
        esp_task_wdt_reset();
        uint32_t now = (uint32_t)(esp_timer_get_time() / 1000);
        can_frame_t in[8];
        for (int i = 0, n = mcp2515_receive(in, 8, 0); i < n; i++)
            if (!in[i].ext && in[i].id == 0x179 && in[i].len == 8) { state = in[i].data[5]; t_state = now; }
        if (now - t_state > 500) state = 0;

        twai_message_t m;
        while (twai_receive(&m, 0) == ESP_OK) {
            can_t f = {.id = m.identifier, .ext = m.extd, .bus = BUS_PRIV, .len = m.data_length_code > 8 ? 8 : m.data_length_code, .ms = now};
            memcpy(f.d, m.data, 8);
            captur_rx(&s_bms, &f);
        }
        uint32_t alerts;
        if (twai_read_alerts(&alerts, 0) == ESP_OK) {
            if (alerts & TWAI_ALERT_BUS_OFF) twai_initiate_recovery();
            if (alerts & TWAI_ALERT_BUS_RECOVERED) twai_start();
        }
        if (now - done > 5) done = now - 1;           // after a stall, don't send a burst
        while (done != now) {                         // one pass per millisecond, none skipped
            done++;
            captur_tx(&s_bms, done, state == 1 || state == 2, state == 3);
            // the MCM works the contactors, so this end doesn't know their state: 15 = not monitored
            translator_tick(&s_tr, &s_bms, 15, done, send_ima);
        }
        if (now % 5000 == 0) ESP_LOGI(TAG, "sent %lu, lost %lu, cells %.3f to %.3f V", (unsigned long)s_sent, (unsigned long)s_lost,
                                      s_bms.v[B_CELL_MIN], s_bms.v[B_CELL_MAX]);
    }
}

void app_main(void)
{
    xTaskCreatePinnedToCore(translator_task, "pack", 6144, NULL, 20, NULL, 1);
}
