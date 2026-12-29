// Every pin and analogue scale on the VCU board, STM32G474 LQFP64. Change the board, change only this file.
// Checked against the v0.1 board's VCU_pin_map.csv and README, 28 Dec 2026. The board is untested.
#pragma once
#include "stm32g4xx.h"

typedef struct { GPIO_TypeDef *port; uint8_t n; } pin_t;
#define PIN(p, n) ((pin_t){GPIO##p, n})

// ---- CAN. F-CAN is also held silent by a pull-up on its transceiver until a jumper is fitted; no pin controls that
#define PIN_IMA_RX      PIN(A, 11)   // FDCAN1, AF9
#define PIN_IMA_TX      PIN(A, 12)
#define PIN_F_RX        PIN(B, 12)   // FDCAN2, AF9
#define PIN_F_TX        PIN(B, 13)
#define PIN_PRIV_RX     PIN(A, 8)    // FDCAN3, AF11
#define PIN_PRIV_TX     PIN(A, 15)

// ---- Outputs, high = on, low in reset
#define PIN_COIL_P      PIN(C, 7)    // main+
#define PIN_COIL_PRE    PIN(C, 8)    // precharge
#define PIN_COIL_N      PIN(B, 5)    // main-
#define PIN_ENABLE      PIN(A, 5)    // latch data: the coil supply is on while the latch holds 1
#define PIN_KICK        PIN(A, 4)    // falling edge feeds the TPS3431 (200 ms), rising edge clocks the latch
#define PIN_INV_12V     PIN(C, 9)
#define PIN_BMS_12V     PIN(C, 10)
#define PIN_DCDC        PIN(C, 4)
#define PIN_RELAY1      PIN(C, 11)   // A7. Never switched on: what it powers in the car isn't confirmed, it may hold IGA
#define PIN_RELAY2      PIN(C, 12)   // A6, once the IPU fan's feed: coolant pump and fan
#define PIN_HOLD        PIN(D, 2)    // keeps the 12 V supply on after key-off
#define PIN_LAMP        PIN(B, 3)
#define PIN_BUZZER      PIN(B, 9)
#define PIN_LED         PIN(B, 7)
// PC6 (pump PWM, A28) isn't driven: the pump runs from its relay

// ---- Digital inputs
#define PIN_IG1         PIN(C, 13)   // high = on
#define PIN_INTERLOCK   PIN(A, 6)    // high = healthy
#define PIN_CRASH       PIN(A, 0)    // high = healthy, crash and emergency stop
#define PIN_BRAKE       PIN(B, 14)   // high = pressed
// PA7 (IGA) isn't used yet: what it does at key-on is waiting for the capture

// ---- UART, transmit only
#define PIN_LOG_TX      PIN(B, 10)   // USART3, AF7, to the ESP32 logger
#define LOG_BAUD        921600

// ---- Analogue: ADC1 channels, then ADC2. All pins are in analogue mode from reset
enum { A_COIL_P, A_COIL_PRE, A_COIL_N, A_COOLANT_1, A_COOLANT_2, A_V12, A_DCDC, A_COIL_SUPPLY, A_COUNT };
static const struct { uint8_t adc, ch; } ANALOGUE[A_COUNT] = {
    [A_COIL_P]      = {1, 6},        // PC0
    [A_COIL_PRE]    = {1, 7},        // PC1
    [A_COIL_N]      = {1, 8},        // PC2
    [A_COOLANT_1]   = {1, 2},        // PA1
    [A_COOLANT_2]   = {1, 15},       // PB0
    [A_V12]         = {1, 12},       // PB1
    [A_DCDC]        = {2, 12},       // PB2
    [A_COIL_SUPPLY] = {2, 11},       // PC5
};  // PC3 (motor winding sensor) isn't read: the sensor doesn't exist yet
#define ADC_REF_MV      3300.0f
#define COIL_MV_PER_A   470.0f
#define DIVIDER_12V     0.1754f
#define V12_DROP_V      0.4f         // PB1 sits after the reverse-polarity diode
#define NTC_BETA        3435.0f      // Start: sensors not chosen. 10k at 25 C to ground, 10k pull-up to 3.3 V
