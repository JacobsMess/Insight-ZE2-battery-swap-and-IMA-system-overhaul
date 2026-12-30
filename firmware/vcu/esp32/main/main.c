// Wi-Fi module on the VCU board (ESP32-DevKitC V4). It passes the VCU's three CAN buses to SavvyCAN and its text log to
// anyone on the hotspot. It only listens: nothing sent over Wi-Fi can reach the VCU or the car.
#include <string.h>

#include "can_capture.h"      // the interface net.c expects; this file provides it from the serial link
#include "driver/uart.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "link.h"
#include "lwip/sockets.h"
#include "net.h"
#include "nvs_flash.h"

#define LINK_UART     UART_NUM_1
#define LINK_RX_PIN   32          // from the VCU's PB10. GPIO33, back to PB11, is left alone
#define LINK_BAUD     2000000
#define LINK_BUF      16384       // 80 ms
#define FRAME_QUEUE   2048
#define TEXT_PORT     2324        // UDP broadcast

static const char *TAG = "vcu";
static QueueHandle_t s_frames;
static volatile bool s_streaming;
static volatile uint32_t s_count[GVRET_NUM_BUSES], s_dropped, s_text, s_overrun, s_bad;

// ---- what net.c asks for
void capture_set_streaming(bool on) { s_streaming = on; }
void capture_set_bus(int bus, uint32_t bitrate, bool enabled) {}       // the VCU owns its buses
board_mode_t capture_get_mode(void) { return MODE_TAP; }               // shown as listen-only in SavvyCAN
void capture_get_stats(capture_stats_t *s)
{
    *s = (capture_stats_t){0};
    for (int i = 0; i < GVRET_NUM_BUSES; i++) { s->up[i] = true; s->bitrate[i] = 500000; }
}

static void link_task(void *arg)
{
    static link_t link;
    static uint8_t in[1024];
    QueueHandle_t events;
    const uart_config_t cfg = {.baud_rate = LINK_BAUD, .data_bits = UART_DATA_8_BITS, .parity = UART_PARITY_DISABLE,
                               .stop_bits = UART_STOP_BITS_1, .flow_ctrl = UART_HW_FLOWCTRL_DISABLE, .source_clk = UART_SCLK_APB};
    ESP_ERROR_CHECK(uart_driver_install(LINK_UART, LINK_BUF, 0, 64, &events, ESP_INTR_FLAG_IRAM));
    ESP_ERROR_CHECK(uart_param_config(LINK_UART, &cfg));
    ESP_ERROR_CHECK(uart_set_pin(LINK_UART, UART_PIN_NO_CHANGE, LINK_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    ESP_ERROR_CHECK(uart_set_rx_full_threshold(LINK_UART, 60));        // half the FIFO: 300 us to spare

    int s = socket(AF_INET, SOCK_DGRAM, IPPROTO_IP), one = 1;
    setsockopt(s, SOL_SOCKET, SO_BROADCAST, &one, sizeof one);
    const struct sockaddr_in to = {.sin_family = AF_INET, .sin_port = htons(TEXT_PORT), .sin_addr.s_addr = htonl(INADDR_BROADCAST)};
    uint32_t offset = 0;

    for (;;) {
        uart_event_t ev;
        while (xQueueReceive(events, &ev, 0) == pdTRUE)
            if (ev.type == UART_FIFO_OVF || ev.type == UART_BUFFER_FULL) s_overrun++;
        size_t waiting = 0;
        uart_get_buffered_data_len(LINK_UART, &waiting);
        int n = uart_read_bytes(LINK_UART, in, waiting > sizeof in ? sizeof in : waiting ? waiting : 1, pdMS_TO_TICKS(10));
        for (int i = 0; i < n; i++) {
            link_put(&link, in[i]);
            link_ev_t e;
            while ((e = link_next(&link)) != LINK_NONE) {
                if (e == LINK_TEXT) {
                    s_text++;
                    sendto(s, link.text, link.text_len, MSG_DONTWAIT, (const struct sockaddr *)&to, sizeof to);
                    continue;
                }
                // SavvyCAN sets its clock from this module's, so move the VCU's times onto it. Again after a VCU restart
                uint32_t now = (uint32_t)esp_timer_get_time();
                can_frame_t *f = &link.frame;
                int32_t behind = (int32_t)(now - (f->ts_us + offset));
                if (behind < -1000000 || behind > 1000000) offset = now - f->ts_us;
                f->ts_us += offset;
                s_count[f->bus]++;
                if (s_streaming && xQueueSend(s_frames, f, 0) != pdTRUE) s_dropped++;
            }
        }
        s_bad = link.bad;
    }
}

void app_main(void)
{
    esp_err_t e = nvs_flash_init();       // Wi-Fi keeps its calibration here
    if (e == ESP_ERR_NVS_NO_FREE_PAGES || e == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        e = nvs_flash_init();
    }
    ESP_ERROR_CHECK(e);
    s_frames = xQueueCreate(FRAME_QUEUE, sizeof(can_frame_t));
    configASSERT(s_frames);
    net_start(s_frames);
    xTaskCreatePinnedToCore(link_task, "link", 4096, NULL, 10, NULL, 1);       // Wi-Fi runs on core 0

    uint32_t prev[GVRET_NUM_BUSES] = {0};
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(10000));
        uint32_t c[GVRET_NUM_BUSES], rate[GVRET_NUM_BUSES];
        for (int i = 0; i < GVRET_NUM_BUSES; i++) { c[i] = s_count[i]; rate[i] = (c[i] - prev[i]) / 10; prev[i] = c[i]; }
        ESP_LOGI(TAG, "frames/s: F-CAN %lu, IMA-CAN %lu, private %lu. Dropped by Wi-Fi %lu, serial overruns %lu, bad bytes %lu, text lines %lu. SavvyCAN %s",
                 (unsigned long)rate[0], (unsigned long)rate[1], (unsigned long)rate[2], (unsigned long)s_dropped, (unsigned long)s_overrun,
                 (unsigned long)s_bad, (unsigned long)s_text, net_client_connected() ? "connected" : "not connected");
    }
}
