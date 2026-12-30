// Block monitor of the dual-mode board: STM32G030F6P6 (U19), on the pack side. Reads eight taps and sends the raw readings to
// the VCU, which does all the scaling. Nothing to set here. Compiled, never run on hardware.
// It is powered from an isolated 5 V supply, but its ground is the pack's tap 4: unplug E before touching J8.
#include "stm32g0xx.h"

#include "../src/serial.h"

void _init(void) {}
void SystemInit(void) {}          // stays on the internal 16 MHz clock, good to about 1 %
void HardFault_Handler(void) { NVIC_SystemReset(); }

static uint16_t read_tap(uint32_t ch)      // 256 samples, about 5.5 ms, 14 bits
{
    ADC1->ISR = ADC_ISR_CCRDY;
    ADC1->CHSELR = 1u << ch;
    while (!(ADC1->ISR & ADC_ISR_CCRDY)) {}
    ADC1->CR |= ADC_CR_ADSTART;
    while (!(ADC1->ISR & ADC_ISR_EOC)) {}
    return (uint16_t)ADC1->DR;
}

int main(void)
{
    IWDG->KR = 0xCCCC;            // about 0.5 s
    RCC->IOPENR = RCC_IOPENR_GPIOBEN;
    RCC->APBENR2 = RCC_APBENR2_ADCEN | RCC_APBENR2_USART1EN;
    (void)RCC->APBENR2;

    // The taps are PA0 to PA7, analogue from reset. TX is PB6, AF0. PB3 to PB5 share its package pin and stay analogue
    USART1->BRR = (16000000 + 1200) / 2400;
    USART1->CR1 = USART_CR1_M0 | USART_CR1_PCE | USART_CR1_TE | USART_CR1_UE;
    GPIOB->MODER = (GPIOB->MODER & ~(3u << 12)) | 2u << 12;

    ADC1->CFGR2 = 1u << ADC_CFGR2_CKMODE_Pos | ADC_CFGR2_OVSE | 7u << ADC_CFGR2_OVSR_Pos | 6u << ADC_CFGR2_OVSS_Pos;    // 8 MHz, 256 samples / 64
    ADC1->SMPR = 7;               // 160.5 cycles
    ADC1->CR = ADC_CR_ADVREGEN;
    for (volatile int i = 0; i < 200; i++) {}
    ADC1->CR |= ADC_CR_ADCAL;
    while (ADC1->CR & ADC_CR_ADCAL) {}
    for (volatile int i = 0; i < 20; i++) {}
    ADC1->ISR = ADC_ISR_ADRDY;
    ADC1->CR |= ADC_CR_ADEN;
    while (!(ADC1->ISR & ADC_ISR_ADRDY)) {}

    for (;;) {
        uint16_t raw[TAPS];
        uint8_t frame[BLOCK_LEN];
        for (uint32_t i = 0; i < TAPS; i++) raw[i] = read_tap(i);
        blocks_encode(raw, frame);
        for (int i = 0; i < BLOCK_LEN; i++) {
            while (!(USART1->ISR & USART_ISR_TXE_TXFNF)) {}
            USART1->TDR = frame[i];
            IWDG->KR = 0xAAAA;
        }
    }
}
