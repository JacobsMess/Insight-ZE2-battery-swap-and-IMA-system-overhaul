// Every pin and analogue scale on the dual-mode board (boards/vcu-dual), STM32G474 LQFP64. v0.2's are in pins.h.
// Checked against VCU_dual_pin_map.csv and the board's README, 30 Dec 2026. The board is untested.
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
#define PIN_COIL_P      PIN(C, 7)    // main+, high side
#define PIN_COIL_PRE    PIN(C, 8)    // precharge, high side
#define PIN_ENABLE      PIN(A, 5)    // latch data: the coil supply is on while the latch holds 1
#define PIN_KICK        PIN(A, 4)    // falling edge feeds the TPS3431 (200 ms), rising edge clocks the latch
#define PIN_INV_12V     PIN(C, 9)
#define PIN_BMS_12V     PIN(C, 10)
#define PIN_DCDC        PIN(C, 4)
#define PIN_RELAY1      PIN(C, 11)   // A7. Never switched on: what it powers in the car isn't confirmed, it may hold IGA
#define PIN_RELAY2      PIN(C, 12)   // A6. MPI mode: MPI 12 V and IPU fan. Yaris mode: pump and fan
#define PIN_HOLD        PIN(B, 14)   // keeps the 12 V supply on after key-off
#define PIN_MINI_12V    PIN(C, 14)
#define PIN_GATES       PIN(B, 5)    // MPI gate buffer. It also needs the latch
#define PIN_LED         PIN(B, 7)

// ---- PWM outputs. Pin high pulls the line low, so the duty below is the share of the time the line is low
#define PIN_PUMP_PWM    PIN(C, 6)    // TIM3_CH1, AF2. A27
#define PIN_FAN_PWM     PIN(B, 9)    // TIM17_CH1, AF1. A28, Honda's IPU fan speed wire
#define PIN_VLO_PWM     PIN(A, 9)    // TIM1_CH2, AF6. The Yaris DC-DC's voltage input
#define PUMP_PWM_HZ     100.0f       // Start: pump not chosen
#define FAN_PWM_HZ      100.0f       // Start: fan not chosen
#define VLO_PWM_HZ      19.5f        // reported on a Prius Gen3, openinverter.org thread 1039
#define PUMP_LOW_IS_FAST 1           // Start: 0 if the pump slows down as the line spends more time low
#define FAN_LOW_IS_FAST  1           // Start
// The two to the OI mini are plain 3.3 V, filtered by 1 k and 1 uF, so the duty is the voltage
#define PIN_UDC_PWM     PIN(B, 15)   // TIM15_CH2, AF1
#define PIN_TMPHS_PWM   PIN(B, 6)    // TIM4_CH1, AF2
#define MINI_PWM_STEPS  4000         // 80 MHz / 4000 = 20 kHz

// ---- Digital inputs
#define PIN_IG1         PIN(C, 13)   // high = on
#define PIN_INTERLOCK   PIN(A, 6)    // high = healthy
#define PIN_CRASH       PIN(A, 0)    // high = healthy, crash and emergency stop
// PA7 (IGA) isn't used yet: what it does at key-on is waiting for the capture. This board has no brake input

// ---- UARTs
#define PIN_LOG_TX      PIN(B, 10)   // USART3, AF7, to the ESP32
#define LOG_BAUD        2000000
#define PIN_DCDC_TX     PIN(B, 3)    // USART2, AF7. Inverted by its driver. A26
#define PIN_DCDC_RX     PIN(B, 4)    // USART2, AF7. Inverted by its receiver. A25
#define PIN_MPI_RX      PIN(A, 10)   // USART1, AF7. Inverted by its receiver. C20
#define PIN_BLOCKS_RX   PIN(D, 2)    // UART5, AF5. Through the opto-coupler, not inverted
#define DCDC_BAUD       10417
#define MPI_BAUD        10417        // inferred. 20833 if the motor processor's UART clock is 64 MHz: measure a bit, 96 or 48 us
#define BLOCKS_BAUD     2400

// ---- Analogue: ADC1 channels, then ADC2. All pins are in analogue mode from reset
enum { A_COIL_P, A_COIL_PRE, A_COOLANT_1, A_COOLANT_2, A_V12, A_DCDC, A_COIL_SUPPLY, A_BATT_NORMAL, A_BATT_T2, A_COUNT };
static const struct { uint8_t adc, ch; } ANALOGUE[A_COUNT] = {
    [A_COIL_P]      = {1, 6},        // PC0
    [A_COIL_PRE]    = {1, 7},        // PC1
    [A_COOLANT_1]   = {1, 2},        // PA1. Battery temperature 1 with the stock pack
    [A_COOLANT_2]   = {1, 15},       // PB0. Battery temperature 3 with the stock pack
    [A_V12]         = {1, 12},       // PB1
    [A_DCDC]        = {2, 12},       // PB2. Battery current, fine range, with the stock pack
    [A_COIL_SUPPLY] = {2, 11},       // PC5
    [A_BATT_NORMAL] = {1, 8},        // PC2. Battery current, normal range
    [A_BATT_T2]     = {1, 9},        // PC3. Battery temperature 2
};
#define ADC_REF_MV      3300.0f
#define COIL_MV_PER_A   2200.0f      // typical, varies between parts
#define DIVIDER_12V     0.1754f
#define V12_DROP_V      0.4f         // PB1 sits after the reverse-polarity diode
#define NTC_BETA        3435.0f      // Start: sensors not chosen. 10k at 25 C to ground, 10k pull-up to 3.3 V
