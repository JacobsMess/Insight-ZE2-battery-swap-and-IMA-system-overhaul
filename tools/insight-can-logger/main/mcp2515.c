#include "mcp2515.h"

#include <string.h>
#include "config.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "mcp2515_timing.h"

static const char *TAG = "mcp2515";

// SPI instructions
#define INS_RESET 0xC0
#define INS_READ 0x03
#define INS_WRITE 0x02
#define INS_BIT_MODIFY 0x05
#define INS_READ_RX0 0x90   // from RXB0SIDH; clears RX0IF when CS rises
#define INS_READ_RX1 0x94

// registers
#define REG_CANSTAT 0x0E
#define REG_CANCTRL 0x0F
#define REG_CNF3 0x28
#define REG_CNF2 0x29
#define REG_CNF1 0x2A
#define REG_CANINTE 0x2B
#define REG_CANINTF 0x2C
#define REG_EFLG 0x2D
#define REG_RXB0CTRL 0x60
#define REG_RXB1CTRL 0x70

#define INTF_RX0 0x01
#define INTF_RX1 0x02
#define INTF_ERR 0x20
#define EFLG_RXOVR 0xC0
#define MODE_CONFIG 0x80
#define MODE_LISTEN 0x60

static spi_device_handle_t s_spi;
static TaskHandle_t s_waiter;
static uint32_t s_overflows;

static void xfer(const uint8_t *tx, uint8_t *rx, size_t len)
{
    spi_transaction_t t = {.length = len * 8, .tx_buffer = tx, .rx_buffer = rx};
    ESP_ERROR_CHECK(spi_device_polling_transmit(s_spi, &t));
}

static uint8_t read_reg(uint8_t reg)
{
    uint8_t tx[3] = {INS_READ, reg, 0}, rx[3];
    xfer(tx, rx, 3);
    return rx[2];
}

static void write_reg(uint8_t reg, uint8_t v)
{
    uint8_t tx[3] = {INS_WRITE, reg, v};
    xfer(tx, NULL, 3);
}

static void modify_reg(uint8_t reg, uint8_t mask, uint8_t v)
{
    uint8_t tx[4] = {INS_BIT_MODIFY, reg, mask, v};
    xfer(tx, NULL, 4);
}

static void IRAM_ATTR int_isr(void *arg)
{
    BaseType_t woken = pdFALSE;
    if (s_waiter) {
        vTaskNotifyGiveFromISR(s_waiter, &woken);
    }
    portYIELD_FROM_ISR(woken);
}

static bool set_mode(uint8_t mode)
{
    modify_reg(REG_CANCTRL, 0xE0, mode);
    for (int i = 0; i < 10; i++) {
        if ((read_reg(REG_CANSTAT) & 0xE0) == mode) {
            return true;
        }
        vTaskDelay(pdMS_TO_TICKS(1));
    }
    return false;
}

bool mcp2515_start(uint32_t bitrate)
{
    if (!s_spi) {
        spi_bus_config_t bus = {.mosi_io_num = PIN_SPI_MOSI, .miso_io_num = PIN_SPI_MISO,
                                .sclk_io_num = PIN_SPI_SCK, .quadwp_io_num = -1, .quadhd_io_num = -1};
        spi_device_interface_config_t dev = {.clock_speed_hz = MCP_SPI_HZ, .mode = 0,
                                             .spics_io_num = PIN_MCP_CS, .queue_size = 1};
        ESP_ERROR_CHECK(spi_bus_initialize(SPI3_HOST, &bus, SPI_DMA_DISABLED));
        ESP_ERROR_CHECK(spi_bus_add_device(SPI3_HOST, &dev, &s_spi));
        gpio_config_t io = {.pin_bit_mask = 1ULL << PIN_MCP_INT, .mode = GPIO_MODE_INPUT,
                            .pull_up_en = GPIO_PULLUP_ENABLE, .intr_type = GPIO_INTR_NEGEDGE};
        ESP_ERROR_CHECK(gpio_config(&io));
        ESP_ERROR_CHECK(gpio_install_isr_service(0));
        ESP_ERROR_CHECK(gpio_isr_handler_add(PIN_MCP_INT, int_isr, NULL));
    }
    s_waiter = xTaskGetCurrentTaskHandle();

    mcp2515_timing_t t;
    if (!mcp2515_timing(MCP_OSC_HZ, bitrate, &t)) {
        ESP_LOGE(TAG, "no exact timing for %lu bit/s from a %d Hz crystal", (unsigned long)bitrate, MCP_OSC_HZ);
        return false;
    }
    uint8_t rst = INS_RESET;
    xfer(&rst, NULL, 1);
    vTaskDelay(pdMS_TO_TICKS(5));   // oscillator start-up
    if ((read_reg(REG_CANSTAT) & 0xE0) != MODE_CONFIG) {
        ESP_LOGE(TAG, "not responding after reset (SPI wiring, 3.3 V rail, crystal?)");
        return false;
    }
    write_reg(REG_CNF1, t.cnf1);
    write_reg(REG_CNF2, t.cnf2);
    write_reg(REG_CNF3, t.cnf3);
    write_reg(REG_RXB0CTRL, 0x64);   // accept all frames, roll over into RXB1 when RXB0 is full
    write_reg(REG_RXB1CTRL, 0x60);   // accept all frames
    write_reg(REG_CANINTF, 0);
    write_reg(REG_EFLG, 0);
    write_reg(REG_CANINTE, INTF_RX0 | INTF_RX1 | INTF_ERR);
    if (!set_mode(MODE_LISTEN)) {
        ESP_LOGE(TAG, "would not enter listen-only mode");
        return false;
    }
    ESP_LOGI(TAG, "listen-only at %lu bit/s (%u TQ, sample point %u %%)", (unsigned long)bitrate, t.tq,
             t.sample_pct);
    return true;
}

static void decode(const uint8_t *r, uint32_t ts, can_frame_t *f)
{
    // r: SIDH SIDL EID8 EID0 DLC D0..D7
    uint32_t sid = ((uint32_t)r[0] << 3) | (r[1] >> 5);
    f->ts_us = ts;
    f->bus = 1;
    f->ext = (r[1] & 0x08) ? 1 : 0;
    f->id = f->ext ? (sid << 18) | ((uint32_t)(r[1] & 0x03) << 16) | ((uint32_t)r[2] << 8) | r[3] : sid;
    f->len = (r[4] & 0x0F) > 8 ? 8 : (r[4] & 0x0F);
    memcpy(f->data, r + 5, 8);
}

int mcp2515_receive(can_frame_t *out, int max, uint32_t timeout_ms)
{
    if (gpio_get_level(PIN_MCP_INT) != 0) {
        ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(timeout_ms));
    }
    int n = 0;
    while (n < max && gpio_get_level(PIN_MCP_INT) == 0) {
        uint8_t intf = read_reg(REG_CANINTF);
        if (intf & INTF_ERR) {
            uint8_t eflg = read_reg(REG_EFLG);
            if (eflg & EFLG_RXOVR) {
                s_overflows += ((eflg & 0x40) ? 1 : 0) + ((eflg & 0x80) ? 1 : 0);
                modify_reg(REG_EFLG, EFLG_RXOVR, 0);
            }
            modify_reg(REG_CANINTF, INTF_ERR, 0);
        }
        for (int b = 0; b < 2 && n < max; b++) {
            if (!(intf & (b ? INTF_RX1 : INTF_RX0))) {
                continue;
            }
            uint8_t tx[14] = {b ? INS_READ_RX1 : INS_READ_RX0}, rx[14];
            uint32_t ts = (uint32_t)esp_timer_get_time();   // tens of us after the frame ended
            xfer(tx, rx, sizeof tx);
            decode(rx + 1, ts, &out[n++]);
        }
        if (!(intf & (INTF_RX0 | INTF_RX1 | INTF_ERR))) {
            modify_reg(REG_CANINTF, 0xFF, 0);   // anything else latched: clear it so INT releases
        }
    }
    return n;
}

void mcp2515_get_stats(mcp2515_stats_t *s)
{
    s->overflows = s_overflows;
}
