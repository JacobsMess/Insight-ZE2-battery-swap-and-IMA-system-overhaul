#include "net.h"

#include <errno.h>
#include <string.h>
#include "can_capture.h"
#include "config.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/task.h"
#include "gvret.h"
#include "lwip/sockets.h"

static const char *TAG = "net";

static QueueHandle_t s_frames;
static volatile bool s_connected;

static void wifi_ap_start(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_ap();   // 192.168.4.1, DHCP server on
    wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&init));
    wifi_config_t ap = {.ap = {.ssid = WIFI_SSID, .ssid_len = strlen(WIFI_SSID), .password = WIFI_PASS,
                               .channel = WIFI_CHANNEL, .max_connection = 2, .authmode = WIFI_AUTH_WPA2_PSK}};
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_wifi_set_ps(WIFI_PS_NONE));   // latency over power: it's on USB power anyway
    ESP_LOGI(TAG, "AP \"%s\" up; SavvyCAN: GVRET network connection to 192.168.4.1:%d", WIFI_SSID, GVRET_TCP_PORT);
}

static bool send_all(int sock, const uint8_t *p, size_t n)
{
    while (n) {
        int w = send(sock, p, n, 0);
        if (w < 0) {
            return false;   // includes SO_SNDTIMEO expiring: a client stalled for 2 s is dropped
        }
        p += w;
        n -= (size_t)w;
    }
    return true;
}

static void apply_setup(const gvret_t *g)
{
    for (int i = 0; i < GVRET_NUM_BUSES; i++) {
        uint32_t rate = g->req[i].bitrate ? g->req[i].bitrate : g->bitrate[i];
        ESP_LOGI(TAG, "host: bus %d %s at %lu bit/s", i, g->req[i].enabled ? "on" : "off", (unsigned long)rate);
        capture_set_bus(i, rate, g->req[i].enabled);
    }
}

// One SavvyCAN session: commands in, frames out, until the socket fails or closes.
static void serve(int sock)
{
    static uint8_t tx[1440];   // ~one TCP segment of frames
    const uint32_t defaults[GVRET_NUM_BUSES] = {BUS0_BITRATE, BUS1_BITRATE};
    gvret_t g;
    gvret_init(&g, defaults);
    bool streaming = false;
    size_t fill = 0;
    int64_t last_flush = esp_timer_get_time();

    for (;;) {
        // keep the replies in step with what the capture tasks are actually doing
        capture_stats_t st;
        capture_get_stats(&st);
        board_mode_t mode = capture_get_mode();
        for (int i = 0; i < GVRET_NUM_BUSES; i++) {
            g.enabled[i] = st.up[i];
            g.listen_only[i] = mode == MODE_TAP || (mode == MODE_DIAG && i == 1);
            if (st.bitrate[i]) {
                g.bitrate[i] = st.bitrate[i];
            }
        }

        uint8_t in[64];
        int r = recv(sock, in, sizeof in, MSG_DONTWAIT);
        if (r == 0 || (r < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            return;
        }
        for (int i = 0; i < r; i++) {
            uint8_t out[32];
            size_t n;
            gvret_event_t ev = gvret_feed(&g, in[i], (uint32_t)esp_timer_get_time(), out, &n);
            if (n && !send_all(sock, out, n)) {
                return;
            }
            if (ev == GVRET_EV_BINARY_MODE && !streaming) {
                streaming = true;
                xQueueReset(s_frames);
                capture_set_streaming(true);
            } else if (ev == GVRET_EV_SETUP_BUSES) {
                apply_setup(&g);
            }
        }

        // frames: fill a segment, wait at most 5 ms for it to fill
        can_frame_t f;
        while (streaming && fill + GVRET_FRAME_MAX <= sizeof tx && xQueueReceive(s_frames, &f, 0) == pdTRUE) {
            fill += gvret_encode_frame(&f, tx + fill);
        }
        int64_t now = esp_timer_get_time();
        if (fill && (fill + GVRET_FRAME_MAX > sizeof tx || now - last_flush > 5000)) {
            if (!send_all(sock, tx, fill)) {
                return;
            }
            fill = 0;
            last_flush = now;
        }
        if (!streaming || uxQueueMessagesWaiting(s_frames) == 0) {
            vTaskDelay(1);
        }
    }
}

static void server_task(void *arg)
{
    int ls = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
    int one = 1;
    setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    struct sockaddr_in addr = {.sin_family = AF_INET, .sin_port = htons(GVRET_TCP_PORT),
                               .sin_addr.s_addr = htonl(INADDR_ANY)};
    if (bind(ls, (struct sockaddr *)&addr, sizeof addr) != 0 || listen(ls, 1) != 0) {
        ESP_LOGE(TAG, "listen on port %d failed", GVRET_TCP_PORT);
        vTaskDelete(NULL);
    }
    for (;;) {
        int s = accept(ls, NULL, NULL);
        if (s < 0) {
            continue;
        }
        setsockopt(s, IPPROTO_TCP, TCP_NODELAY, &one, sizeof one);
        struct timeval to = {.tv_sec = 2};
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &to, sizeof to);
        ESP_LOGI(TAG, "SavvyCAN connected");
        s_connected = true;
        serve(s);
        capture_set_streaming(false);
        s_connected = false;
        close(s);
        ESP_LOGI(TAG, "SavvyCAN disconnected");
    }
}

// SavvyCAN lists any host that sends to UDP 17222 under Connection > Add > Network; ESP32RET's payload.
static void beacon_task(void *arg)
{
    const uint8_t ping[4] = {0x1C, 0xEF, 0xAC, 0xED};
    int s = socket(AF_INET, SOCK_DGRAM, IPPROTO_IP);
    int one = 1;
    setsockopt(s, SOL_SOCKET, SO_BROADCAST, &one, sizeof one);
    struct sockaddr_in to = {.sin_family = AF_INET, .sin_port = htons(17222),
                             .sin_addr.s_addr = htonl(INADDR_BROADCAST)};
    for (;;) {
        sendto(s, ping, sizeof ping, 0, (struct sockaddr *)&to, sizeof to);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void net_start(QueueHandle_t frames)
{
    s_frames = frames;
    wifi_ap_start();
    xTaskCreatePinnedToCore(server_task, "gvret", 6144, NULL, 5, NULL, 0);
    xTaskCreatePinnedToCore(beacon_task, "beacon", 2560, NULL, 2, NULL, 0);
}

bool net_client_connected(void)
{
    return s_connected;
}
