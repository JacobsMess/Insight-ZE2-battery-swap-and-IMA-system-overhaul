// The GUI control port: ctrl.c's protocol on TCP 2323 (one client) and on the USB serial console.
#include "ctrl_net.h"

#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "can_capture.h"
#include "config.h"
#include "driver/uart.h"
#include "driver/uart_vfs.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "nvs.h"

static const char *TAG = "ctrl";

static QueueHandle_t s_q;
static SemaphoreHandle_t s_out_lock;   // keeps log lines and protocol lines whole on the serial console
static ctrl_session_t s_tcp, s_uart;
static diag_guard_t s_guard;
static int s_sock = -1;
static char s_tcp_buf[1400];
static size_t s_tcp_fill;

// ---- stored settings ----

#define NVS_NS "logger"

static void nvs_put_u32(const char *key, uint32_t v)
{
    nvs_handle_t h;
    if (nvs_open(NVS_NS, NVS_READWRITE, &h) == ESP_OK) {
        nvs_set_u32(h, key, v);
        nvs_commit(h);
        nvs_close(h);
    }
}

uint32_t ctrl_setting(const char *key, uint32_t dflt)
{
    nvs_handle_t h;
    uint32_t v = dflt;
    if (nvs_open(NVS_NS, NVS_READONLY, &h) == ESP_OK) {
        nvs_get_u32(h, key, &v);
        nvs_close(h);
    }
    return v;
}

static void save_osc(uint32_t hz)
{
    nvs_put_u32("osc", hz);
}

// ---- hooks for ctrl.c ----

static board_mode_t hk_get_mode(void) { return capture_get_mode(); }

static bool hk_set_mode(board_mode_t m)
{
    if (!capture_set_mode(m)) {
        return false;
    }
    nvs_put_u32("mode", (uint32_t)m);
    return true;
}

static int hk_tx(const can_frame_t *f) { return capture_tx(f); }

static void hk_stats(ctrl_stats_t *o)
{
    capture_stats_t s;
    capture_get_stats(&s);
    for (int i = 0; i < 2; i++) {
        o->rx[i] = s.frames[i];
        o->fwd[i] = s.fwd[i];
        o->bus_errors[i] = s.bus_errors[i];
        o->up[i] = s.up[i];
    }
    o->rewritten = s.rewritten;
    o->tx_diag = s.tx_diag;
    o->dropped = s.ctrl_dropped + s.fwd_lost[0] + s.fwd_lost[1];
}

static const ctrl_hooks_t HOOKS = {hk_get_mode,      hk_set_mode, capture_get_cfg,   capture_set_cfg,
                                   hk_tx,            hk_stats,    capture_get_state, capture_keepalive};

// ---- output ----

static int locked_vprintf(const char *fmt, va_list ap)
{
    xSemaphoreTake(s_out_lock, portMAX_DELAY);
    int n = vprintf(fmt, ap);
    xSemaphoreGive(s_out_lock);
    return n;
}

static void uart_emit(void *ctx, const char *line)
{
    xSemaphoreTake(s_out_lock, portMAX_DELAY);
    fputs(line, stdout);
    fflush(stdout);
    xSemaphoreGive(s_out_lock);
}

static void tcp_close(void)
{
    if (s_sock >= 0) {
        close(s_sock);
        s_sock = -1;
        ESP_LOGI(TAG, "GUI disconnected");
    }
    s_tcp_fill = 0;
}

static void tcp_flush(void)
{
    size_t off = 0;
    while (s_sock >= 0 && off < s_tcp_fill) {
        int w = send(s_sock, s_tcp_buf + off, s_tcp_fill - off, 0);
        if (w < 0) {
            tcp_close();   // includes SO_SNDTIMEO: a client stalled for 2 s is dropped
            return;
        }
        off += (size_t)w;
    }
    s_tcp_fill = 0;
}

static void tcp_emit(void *ctx, const char *line)
{
    size_t n = strlen(line);
    if (s_tcp_fill + n > sizeof s_tcp_buf) {
        tcp_flush();
    }
    if (s_sock >= 0 && n <= sizeof s_tcp_buf) {
        memcpy(s_tcp_buf + s_tcp_fill, line, n);
        s_tcp_fill += n;
    }
}

static bool subscribed(const ctrl_session_t *s)
{
    return s->sub.n || s->sub.all;
}

// ---- task ----

static int listen_socket(void)
{
    int ls = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
    int one = 1;
    setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    struct sockaddr_in addr = {.sin_family = AF_INET, .sin_port = htons(CTRL_TCP_PORT),
                               .sin_addr.s_addr = htonl(INADDR_ANY)};
    if (bind(ls, (struct sockaddr *)&addr, sizeof addr) != 0 || listen(ls, 1) != 0) {
        ESP_LOGE(TAG, "listen on port %d failed", CTRL_TCP_PORT);
        close(ls);
        return -1;
    }
    fcntl(ls, F_SETFL, O_NONBLOCK);
    return ls;
}

static void ctrl_task(void *arg)
{
    int ls = listen_socket();
    int64_t last_flush = 0;
    for (;;) {
        bool busy = false;
        uint32_t now = (uint32_t)esp_timer_get_time();

        if (ls >= 0 && s_sock < 0) {
            int s = accept(ls, NULL, NULL);
            if (s >= 0) {
                int one = 1;
                setsockopt(s, IPPROTO_TCP, TCP_NODELAY, &one, sizeof one);
                struct timeval to = {.tv_sec = 2};
                setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &to, sizeof to);
                s_sock = s;
                ctrl_session_init(&s_tcp);
                ESP_LOGI(TAG, "GUI connected on port %d", CTRL_TCP_PORT);
            }
        }
        if (s_sock >= 0) {
            char in[128];
            int r = recv(s_sock, in, sizeof in, MSG_DONTWAIT);
            if (r == 0 || (r < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
                tcp_close();
            } else if (r > 0) {
                ctrl_feed(&s_tcp, &HOOKS, &s_guard, in, (size_t)r, now, tcp_emit, NULL);
                tcp_flush();
                busy = true;
            }
        }
        char uin[128];
        int u = uart_read_bytes(UART_NUM_0, uin, sizeof uin, 0);
        if (u > 0) {
            ctrl_feed(&s_uart, &HOOKS, &s_guard, uin, (size_t)u, now, uart_emit, NULL);
            busy = true;
        }

        bool tcp_sub = s_sock >= 0 && subscribed(&s_tcp), uart_sub = subscribed(&s_uart);
        capture_set_ctrl_streaming(tcp_sub || uart_sub);
        ctrl_item_t it;
        for (int k = 0; k < 64 && xQueueReceive(s_q, &it, 0) == pdTRUE; k++) {
            char line[64];
            busy = true;
            if (tcp_sub && ctrl_want(&s_tcp, &it.f)) {
                ctrl_format_frame(&it.f, it.flag, line, sizeof line);
                tcp_emit(NULL, line);
            }
            if (uart_sub && ctrl_want(&s_uart, &it.f)) {
                ctrl_format_frame(&it.f, it.flag, line, sizeof line);
                uart_emit(NULL, line);
            }
        }
        int64_t t = esp_timer_get_time();
        if (s_tcp_fill && t - last_flush > 5000) {
            tcp_flush();
            last_flush = t;
        }
        if (!busy) {
            vTaskDelay(1);
        }
    }
}

void ctrl_net_init(void)
{
    s_out_lock = xSemaphoreCreateMutex();
    esp_log_set_vprintf(locked_vprintf);
    capture_on_osc_locked(save_osc);
}

void ctrl_net_start(QueueHandle_t ctrl_q)
{
    s_q = ctrl_q;
    ctrl_session_init(&s_uart);
    // serial console input through the UART driver, so the GUI can talk over USB as well
    ESP_ERROR_CHECK(uart_driver_install(UART_NUM_0, 1024, 0, 0, NULL, 0));
    uart_vfs_dev_use_driver(UART_NUM_0);
    xTaskCreatePinnedToCore(ctrl_task, "ctrl", 6144, NULL, 4, NULL, 0);
    ESP_LOGI(TAG, "GUI control: TCP port %d, or this serial port at %d baud", CTRL_TCP_PORT,
             CONFIG_ESP_CONSOLE_UART_BAUDRATE);
}
