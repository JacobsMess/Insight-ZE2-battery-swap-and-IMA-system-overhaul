// Insight CAN logger: two CAN buses streamed to SavvyCAN over Wi-Fi (GVRET), plus the GUI control port.
// Board modes (ctrl.h): tap = listen-only (default), diag = OBD/UDS reads on bus 0, inline = MITM on IMA-CAN.
#include "can_capture.h"
#include "config.h"
#include "ctrl_net.h"
#include "diag.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "net.h"
#include "nvs_flash.h"

static const char *TAG = "main";

void app_main(void)
{
    esp_err_t e = nvs_flash_init();   // Wi-Fi keeps its calibration here
    if (e == ESP_ERR_NVS_NO_FREE_PAGES || e == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        e = nvs_flash_init();
    }
    ESP_ERROR_CHECK(e);

    ctrl_net_init();
    board_mode_t mode = (board_mode_t)ctrl_setting("mode", MODE_TAP);
    QueueHandle_t ctrl_q;
    QueueHandle_t q = capture_start(BUS0_BITRATE, BUS1_BITRATE, mode > MODE_INLINE ? MODE_TAP : mode,
                                    ctrl_setting("osc", 0), &ctrl_q);
    net_start(q);
    ctrl_net_start(ctrl_q);

    capture_stats_t prev = {0};
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(STATS_PERIOD_MS));
        capture_stats_t s;
        capture_get_stats(&s);
        for (int i = 0; i < 2; i++) {
            uint32_t frames = s.frames[i] - prev.frames[i], errors = s.bus_errors[i] - prev.bus_errors[i];
            ESP_LOGI(TAG, "bus %d: %s %lu bit/s, %lu frames/s, errors %lu, dropped %lu, controller overruns %lu, "
                     "forwarded %lu, forward lost %lu", i,
                     s.up[i] ? "up" : "DOWN", (unsigned long)s.bitrate[i],
                     (unsigned long)(frames * 1000 / STATS_PERIOD_MS), (unsigned long)errors,
                     (unsigned long)s.dropped[i], (unsigned long)s.hw_overruns[i], (unsigned long)s.fwd[i],
                     (unsigned long)s.fwd_lost[i]);
            const char *hint = diag_bus(i, s.up[i] || s.fault[i], s.up[i], frames, errors, s.fault[i]);
            if (hint) {
                ESP_LOGW(TAG, "bus %d: %s", i, hint);
            }
        }
        ESP_LOGI(TAG, "mode %s; bus 1 crystal %lu MHz (%s); SavvyCAN %s", mode_name(capture_get_mode()), (unsigned long)(s.mcp_osc_hz / 1000000),
                 s.mcp_osc_locked ? "confirmed" : "searching", net_client_connected() ? "connected" : "not connected");
        if (BENCH_LOOP_TEST) {
            ESP_LOGW(TAG, "BENCH LOOP TEST BUILD: transmits on both buses, never connect to a car");
            for (int i = 0; i < 2; i++) {
                uint32_t tx = s.bench_tx[i] - prev.bench_tx[i], rx = s.bench_rx[1 - i] - prev.bench_rx[1 - i];
                ESP_LOGW(TAG, "bench: bus %d -> bus %d: sent %lu, received %lu: %s", i, 1 - i, (unsigned long)tx,
                         (unsigned long)rx, tx && rx * 10 >= tx * 9 ? "PASS" : "FAIL");
            }
        }
        prev = s;
    }
}
