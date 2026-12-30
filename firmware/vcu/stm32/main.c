// STM32G474 drivers and main loop. Registers only, no HAL and no heap. Compiled, never run on hardware.
//   SysTick, 1 ms:       IMA-CAN transmit
//   CAN interrupts:      received frames into a ring
//   main loop:           receive, BMS polling every 1 ms, control every 10 ms, watchdogs
//   UART by DMA:         every CAN frame and the text log, to the Wi-Fi module
#include <math.h>
#include <stdio.h>
#include <string.h>

#ifdef BOARD_DUAL
#include "pins_dual.h"
#else
#include "pins.h"
#endif
#include "../src/config.h"
#include "../src/stream.h"
#include "../src/vcu.h"

#define CLOCK_HZ     80000000u
#define PARAM_FLASH  ((const void *)0x0800F000)      // keep in step with stm32g474.ld and params.py
#define LOG_MS       100

static vcu_t vcu;
static volatile uint32_t ms;
static volatile bool interlock_opened, crash_opened;      // set by SysTick, cleared when the control pass has seen them

// ------------------------------------------------------------------ pins
static void put(pin_t p, bool on) { p.port->BSRR = 1u << (p.n + (on ? 0 : 16)); }
static bool get(pin_t p) { return p.port->IDR >> p.n & 1; }
static void mode(pin_t p, uint32_t m) { p.port->MODER = (p.port->MODER & ~(3u << 2 * p.n)) | m << 2 * p.n; }
static void output(pin_t p, bool on) { put(p, on); p.port->OTYPER &= ~(1u << p.n); mode(p, 1); }
static void input(pin_t p) { p.port->PUPDR &= ~(3u << 2 * p.n); mode(p, 0); }
static void alternate(pin_t p, uint32_t af)
{
    __IO uint32_t *r = &p.port->AFR[p.n >> 3];
    uint32_t s = 4 * (p.n & 7u);
    *r = (*r & ~(15u << s)) | af << s;
    p.port->OSPEEDR |= 1u << 2 * p.n;
    mode(p, 2);
}

static uint32_t pwm(const TIM_TypeDef *t, float low) { return (uint32_t)(low * (float)(t->ARR + 1)); }

static void write_outputs(const vcu_out_t *o)
{
#ifdef BOARD_DUAL
    put(PIN_GATES, o->gates);      // before the coils: the gates must stop first
    put(PIN_MINI_12V, o->mini_12v);
    TIM15->CCR2 = (uint32_t)(o->mini_udc * MINI_PWM_STEPS);
    TIM4->CCR1 = (uint32_t)(o->mini_tmphs * MINI_PWM_STEPS);
#endif
    // the enable latch only follows PIN_ENABLE at the next kick, so the coil drives are what act at once
    put(PIN_COIL_P, o->coil[COIL_P]);
    put(PIN_COIL_PRE, o->coil[COIL_PRE]);
    put(PIN_ENABLE, o->master_enable);
    put(PIN_INV_12V, o->inverter_12v);
    put(PIN_BMS_12V, o->bms_12v);
    put(PIN_DCDC, o->dcdc);
    put(PIN_RELAY2, o->cooling);
    bool powered = o->cooling;     // no signal into an unpowered pump or fan
    TIM3->CCR1 = pwm(TIM3, !powered ? 0 : PUMP_LOW_IS_FAST ? o->pump : 1 - o->pump);
    TIM17->CCR1 = pwm(TIM17, !powered ? 0 : FAN_LOW_IS_FAST ? o->fan : 1 - o->fan);
    TIM1->CCR2 = pwm(TIM1, o->vlo_low);
    put(PIN_HOLD, o->hold);
}

static void pins_init(void)
{
    static const vcu_out_t OFF;
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN | RCC_AHB2ENR_GPIOBEN | RCC_AHB2ENR_GPIOCEN | RCC_AHB2ENR_GPIODEN | RCC_AHB2ENR_ADC12EN;
    (void)RCC->AHB2ENR;
    RCC->APB1ENR1 |= RCC_APB1ENR1_TIM3EN;
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN | RCC_APB2ENR_TIM17EN;
    (void)RCC->APB2ENR;
#ifdef BOARD_DUAL
    RCC->APB1ENR1 |= RCC_APB1ENR1_TIM4EN | RCC_APB1ENR1_PWREN;
    RCC->APB2ENR |= RCC_APB2ENR_TIM15EN;
    (void)RCC->APB2ENR;
    PWR->CR3 |= PWR_CR3_UCPD_DBDIS;      // PB4 and PB6 have USB-C pull-downs until this is set
#endif
    write_outputs(&OFF);
    const pin_t outs[] = {PIN_COIL_P, PIN_COIL_PRE, PIN_ENABLE, PIN_INV_12V, PIN_BMS_12V, PIN_DCDC,
                          PIN_RELAY1, PIN_RELAY2, PIN_HOLD, PIN_LED,
#ifdef BOARD_DUAL
                          PIN_GATES, PIN_MINI_12V};
#else
                          PIN_OUT1, PIN_OUT2};
#endif
    for (unsigned i = 0; i < sizeof outs / sizeof outs[0]; i++) output(outs[i], false);
    output(PIN_KICK, true);
    const pin_t ins[] = {PIN_IG1, PIN_INTERLOCK, PIN_CRASH,
#ifndef BOARD_DUAL
                         PIN_BRAKE,
#endif
    };
    for (unsigned i = 0; i < sizeof ins / sizeof ins[0]; i++) input(ins[i]);
}

// ------------------------------------------------------------------ clock: 8 MHz crystal, 80 MHz core and CAN
void SystemInit(void)
{
    SCB->CPACR |= 0xFu << 20;     // FPU
    __DSB(); __ISB();
}

void _init(void) {}               // called by newlib's start-up

static void clock_init(void)
{
    // No crystal: stay here with everything off until the watchdog resets us. The internal clock is too loose for CAN
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY)) {}
    FLASH->ACR = (FLASH->ACR & ~FLASH_ACR_LATENCY) | FLASH_ACR_LATENCY_2WS | FLASH_ACR_PRFTEN;
    while ((FLASH->ACR & FLASH_ACR_LATENCY) != FLASH_ACR_LATENCY_2WS) {}
    // 8 MHz / 2 x 40 = 160 MHz, / 2 for the core (R) and for CAN (Q)
    RCC->PLLCFGR = RCC_PLLCFGR_PLLSRC_HSE | 1u << RCC_PLLCFGR_PLLM_Pos | 40u << RCC_PLLCFGR_PLLN_Pos | RCC_PLLCFGR_PLLREN | RCC_PLLCFGR_PLLQEN;
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY)) {}
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {}
    RCC->CR |= RCC_CR_CSSON;      // crystal lost: NMI, reset
    RCC->CCIPR = (RCC->CCIPR & ~RCC_CCIPR_FDCANSEL) | RCC_CCIPR_FDCANSEL_0;
}

// Speed signals and the DC-DC voltage setting. Runs from the 80 MHz clock, 1 us steps
static void pwm_init(void)
{
    static const struct { TIM_TypeDef *t; float hz; } T[] = {{TIM3, PUMP_PWM_HZ}, {TIM17, FAN_PWM_HZ}, {TIM1, VLO_PWM_HZ}};
    for (unsigned i = 0; i < sizeof T / sizeof T[0]; i++) {
        TIM_TypeDef *t = T[i].t;
        t->PSC = CLOCK_HZ / 1000000 - 1;
        t->ARR = (uint32_t)(1e6f / T[i].hz) - 1;       // 16 bits: 16 Hz or more
        t->CCMR1 = 6u << TIM_CCMR1_OC1M_Pos | TIM_CCMR1_OC1PE | 6u << TIM_CCMR1_OC2M_Pos | TIM_CCMR1_OC2PE;
        t->EGR = TIM_EGR_UG;
        t->CCER = t == TIM1 ? TIM_CCER_CC2E : TIM_CCER_CC1E;
        if (t != TIM3) t->BDTR = TIM_BDTR_MOE;
        t->CR1 = TIM_CR1_CEN | TIM_CR1_ARPE;
    }
    alternate(PIN_PUMP_PWM, 2);
    alternate(PIN_FAN_PWM, 1);
    alternate(PIN_VLO_PWM, 6);
#ifdef BOARD_DUAL
    TIM15->ARR = TIM4->ARR = MINI_PWM_STEPS - 1;
    TIM15->CCMR1 = 6u << TIM_CCMR1_OC2M_Pos | TIM_CCMR1_OC2PE;
    TIM4->CCMR1 = 6u << TIM_CCMR1_OC1M_Pos | TIM_CCMR1_OC1PE;
    TIM15->CCER = TIM_CCER_CC2E;
    TIM4->CCER = TIM_CCER_CC1E;
    TIM15->BDTR = TIM_BDTR_MOE;
    TIM15->EGR = TIM4->EGR = TIM_EGR_UG;
    TIM15->CR1 = TIM4->CR1 = TIM_CR1_CEN | TIM_CR1_ARPE;
    alternate(PIN_UDC_PWM, 1);
    alternate(PIN_TMPHS_PWM, 2);
#endif
}

// Any crash: reset at once. Pins float, so the coil drives go off without waiting for the watchdogs
void NMI_Handler(void) { NVIC_SystemReset(); }
void HardFault_Handler(void) { NVIC_SystemReset(); }

// ------------------------------------------------------------------ CAN, 500 kbit/s classic
typedef struct {      // the G4's fixed message RAM layout, one per controller
    uint32_t std_filter[28], ext_filter[16];
    uint32_t rx0[3][18], rx1[3][18], tx_event[6], tx[3][18];
} msg_ram_t;
_Static_assert(sizeof(msg_ram_t) == 0x350, "message RAM layout");
#define MSG_RAM ((volatile msg_ram_t *)SRAMCAN_BASE)
static FDCAN_GlobalTypeDef *const CAN[BUS_COUNT] = {[BUS_IMA] = FDCAN1, [BUS_F] = FDCAN2, [BUS_PRIV] = FDCAN3};

#define RING 128      // power of 2
static can_t ring[RING];
static volatile uint32_t ring_in, ring_out, ring_lost;
static volatile uint32_t t_ima_sent;
static uint32_t t_tx_idle[BUS_COUNT];      // each used only in the context that sends on that bus

static void can_init(bus_t bus)
{
    FDCAN_GlobalTypeDef *c = CAN[bus];
    volatile uint32_t *ram = (volatile uint32_t *)&MSG_RAM[bus];
    c->CCCR |= FDCAN_CCCR_INIT;
    while (!(c->CCCR & FDCAN_CCCR_INIT)) {}
    c->CCCR |= FDCAN_CCCR_CCE;
    for (unsigned i = 0; i < sizeof(msg_ram_t) / 4; i++) ram[i] = 0;
    // F-CAN: listen only, no acknowledge. Transmitting there waits for the key-on capture
    if (bus == BUS_F) c->CCCR |= FDCAN_CCCR_MON;
    // 80 MHz / 5 / 32 = 500 kbit/s, sample point 87.5 %
    c->NBTP = 3u << FDCAN_NBTP_NSJW_Pos | 4u << FDCAN_NBTP_NBRP_Pos | 26u << FDCAN_NBTP_NTSEG1_Pos | 3u << FDCAN_NBTP_NTSEG2_Pos;
    c->RXGFC = 0;                          // no filters: everything goes to FIFO 0
    c->TXBTIE = 7;                         // sets IR.TC for each frame sent (polled, no interrupt)
    c->IR = 0xFFFFFFFF;
    c->IE = FDCAN_IE_RF0NE;
    c->ILE = FDCAN_ILE_EINT0;
    c->CCCR &= ~FDCAN_CCCR_INIT;
}

static void can_all_init(void)
{
    RCC->APB1ENR1 |= RCC_APB1ENR1_FDCANEN;
    (void)RCC->APB1ENR1;
    alternate(PIN_IMA_RX, 9); alternate(PIN_IMA_TX, 9);
    alternate(PIN_F_RX, 9); alternate(PIN_F_TX, 9);
    alternate(PIN_PRIV_RX, 11); alternate(PIN_PRIV_TX, 11);
    for (int b = 0; b < BUS_COUNT; b++) can_init((bus_t)b);
    NVIC_EnableIRQ(FDCAN1_IT0_IRQn); NVIC_EnableIRQ(FDCAN2_IT0_IRQn); NVIC_EnableIRQ(FDCAN3_IT0_IRQn);
}

static void can_rx_irq(bus_t bus)
{
    FDCAN_GlobalTypeDef *c = CAN[bus];
    c->IR = FDCAN_IR_RF0N;
    while (c->RXF0S & FDCAN_RXF0S_F0FL) {
        uint32_t i = (c->RXF0S & FDCAN_RXF0S_F0GI) >> FDCAN_RXF0S_F0GI_Pos;
        volatile uint32_t *e = MSG_RAM[bus].rx0[i];
        uint32_t h = e[0], w[2] = {e[2], e[3]};
        can_t f = {.ext = h >> 30 & 1, .bus = (uint8_t)bus, .len = (uint8_t)(e[1] >> 16 & 15), .ms = ms};
        f.id = f.ext ? h & 0x1FFFFFFF : h >> 18 & 0x7FF;
        if (f.len > 8) f.len = 8;
        memcpy(f.d, w, f.len);
        c->RXF0A = i;
        if (h >> 29 & 1) continue;         // remote frame
        if (ring_in - ring_out >= RING) { ring_lost++; continue; }
        ring[ring_in % RING] = f;
        __DMB();
        ring_in++;
    }
}
void FDCAN1_IT0_IRQHandler(void) { can_rx_irq(BUS_IMA); }
void FDCAN2_IT0_IRQHandler(void) { can_rx_irq(BUS_F); }
void FDCAN3_IT0_IRQHandler(void) { can_rx_irq(BUS_PRIV); }

static void stream(const can_t *f);

// IMA-CAN is sent from SysTick and the private bus from the main loop, so no bus has two callers
bool can_send(const can_t *f)
{
    if (f->bus == BUS_F) return false;
    FDCAN_GlobalTypeDef *c = CAN[f->bus];
    if (!c->TXBRP) t_tx_idle[f->bus] = ms;
    else if (ms - t_tx_idle[f->bus] > 20) c->TXBCR = 7;       // nobody is acknowledging: never deliver an old command later
    if (c->TXFQS & FDCAN_TXFQS_TFQF) return false;
    uint32_t i = (c->TXFQS & FDCAN_TXFQS_TFQPI) >> FDCAN_TXFQS_TFQPI_Pos, w[2];
    volatile uint32_t *e = MSG_RAM[f->bus].tx[i];
    memcpy(w, f->d, 8);
    e[0] = f->ext ? 1u << 30 | f->id : f->id << 18;
    e[1] = (uint32_t)f->len << 16;
    e[2] = w[0];
    e[3] = w[1];
    __DMB();
    c->TXBAR = 1u << i;
    can_t sent = *f;
    sent.ms = ms;
    stream(&sent);
    return true;
}

static void can_recover(void)      // after bus-off the controller stops until told to rejoin
{
    for (int b = 0; b < BUS_COUNT; b++)
        if (CAN[b]->PSR & FDCAN_PSR_BO && CAN[b]->CCCR & FDCAN_CCCR_INIT) CAN[b]->CCCR &= ~FDCAN_CCCR_INIT;
}

// Low for two samples in a row. The crash loop doesn't clear the latch, so if it opened and closed again between two
// control passes the coil supply would simply return
static void watch(pin_t p, uint8_t *low, volatile bool *opened)
{
    *low = get(p) ? 0 : (uint8_t)(*low + (*low < 2));
    if (*low >= 2) *opened = true;
}

void SysTick_Handler(void)
{
    static uint8_t interlock_low, crash_low;
    ms++;
    watch(PIN_INTERLOCK, &interlock_low, &interlock_opened);
    watch(PIN_CRASH, &crash_low, &crash_opened);
    if (FDCAN1->IR & FDCAN_IR_TC) { FDCAN1->IR = FDCAN_IR_TC; t_ima_sent = ms; }
    vcu_tx_1ms(&vcu, ms);
}

// ------------------------------------------------------------------ ADC, polled
static void wait_us(uint32_t us)
{
    uint32_t t0 = DWT->CYCCNT;
    while (DWT->CYCCNT - t0 < us * (CLOCK_HZ / 1000000)) {}
}

static void adc_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    ADC12_COMMON->CCR = 3u << ADC_CCR_CKMODE_Pos;          // 80 MHz / 4
    ADC_TypeDef *const adcs[] = {ADC1, ADC2};
    for (int i = 0; i < 2; i++) {
        ADC_TypeDef *a = adcs[i];
        a->CR = 0;                                         // out of deep power-down
        a->CR = ADC_CR_ADVREGEN;
        wait_us(30);
        a->CR |= ADC_CR_ADCAL;
        while (a->CR & ADC_CR_ADCAL) {}
        wait_us(2);
        a->ISR = ADC_ISR_ADRDY;
        a->CR |= ADC_CR_ADEN;
        while (!(a->ISR & ADC_ISR_ADRDY)) {}
        a->SMPR1 = a->SMPR2 = 05555555555;                 // 92.5 cycles on every channel
        a->CFGR = ADC_CFGR_JQDIS | ADC_CFGR_OVRMOD;
    }
}

static float adc_mv(int which)     // mean of 8, about 45 us
{
    ADC_TypeDef *a = ANALOGUE[which].adc == 1 ? ADC1 : ADC2;
    uint32_t sum = 0;
    a->SQR1 = (uint32_t)ANALOGUE[which].ch << ADC_SQR1_SQ1_Pos;
    for (int i = 0; i < 8; i++) {
        a->CR |= ADC_CR_ADSTART;
        while (!(a->ISR & ADC_ISR_EOC)) {}                 // a dead converter ends in a watchdog reset
        sum += a->DR;
    }
    return (float)sum * (ADC_REF_MV / 4096 / 8);
}

static float ntc_c(float mv)
{
    float r = mv / fmaxf(ADC_REF_MV - mv, 1);              // in units of 10k; an open sensor reads very cold
    return 1 / (logf(fmaxf(r, 1e-3f)) / NTC_BETA + 1 / 298.15f) - 273.15f;
}

static void read_inputs(vcu_in_t *in)
{
    in->ignition = get(PIN_IG1);
    bool interlock = interlock_opened, crash = crash_opened;
    if (interlock) interlock_opened = false;
    if (crash) crash_opened = false;
    in->interlock_ok = get(PIN_INTERLOCK) && !interlock;
    in->crash_ok = get(PIN_CRASH) && !crash;
#ifndef BOARD_DUAL
    in->brake = get(PIN_BRAKE);
#endif
    in->v12 = adc_mv(A_V12) * 0.001f / DIVIDER_12V + V12_DROP_V;
    in->coil_supply_v = adc_mv(A_COIL_SUPPLY) * 0.001f / DIVIDER_12V;
    in->coil_a[COIL_P] = adc_mv(A_COIL_P) / COIL_MV_PER_A;
    in->coil_a[COIL_PRE] = adc_mv(A_COIL_PRE) / COIL_MV_PER_A;
    in->dcdc_mv = adc_mv(A_DCDC);
    in->coolant_c = fmaxf(ntc_c(adc_mv(A_COOLANT_1)), ntc_c(adc_mv(A_COOLANT_2)));
#ifdef BOARD_DUAL
    in->nimh = (nimh_in_t){.normal_mv = adc_mv(A_BATT_NORMAL), .fine_mv = in->dcdc_mv,
                           .temp_c = {ntc_c(adc_mv(A_COOLANT_1)), ntc_c(adc_mv(A_BATT_T2)), ntc_c(adc_mv(A_COOLANT_2))}};
#endif
    uint32_t sent = t_ima_sent;
    in->ima_tx_age_ms = ms - sent;
}

// ------------------------------------------------------------------ link to the Wi-Fi module: transmit only, by DMA.
// Written from the main loop and from SysTick. When the buffer is full the whole line or frame is dropped, never waited for
#define TXBUF 8192    // power of 2. 41 ms at 2 Mbaud
static uint8_t txbuf[TXBUF];
static volatile uint32_t tx_in, tx_out, tx_lost;
static uint32_t dma_len;

static void uart_init(void)
{
    RCC->APB1ENR1 |= RCC_APB1ENR1_USART3EN;
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN | RCC_AHB1ENR_DMAMUX1EN;
    (void)RCC->AHB1ENR;
    alternate(PIN_LOG_TX, 7);
    USART3->BRR = (CLOCK_HZ + LOG_BAUD / 2) / LOG_BAUD;
    USART3->CR3 = USART_CR3_DMAT;
    USART3->CR1 = USART_CR1_TE | USART_CR1_UE;
    DMAMUX1_Channel0->CCR = 29;                       // USART3_TX
    DMA1_Channel1->CPAR = (uint32_t)&USART3->TDR;
    NVIC_SetPriority(DMA1_Channel1_IRQn, 8);
    NVIC_EnableIRQ(DMA1_Channel1_IRQn);
}

static void dma_next(void)         // interrupts off
{
    if (dma_len || tx_in == tx_out) return;
    uint32_t at = tx_out % TXBUF, n = tx_in - tx_out;
    dma_len = n < TXBUF - at ? n : TXBUF - at;
    DMA1_Channel1->CCR = 0;
    DMA1_Channel1->CMAR = (uint32_t)&txbuf[at];
    DMA1_Channel1->CNDTR = dma_len;
    __DMB();
    DMA1_Channel1->CCR = DMA_CCR_MINC | DMA_CCR_DIR | DMA_CCR_TCIE | DMA_CCR_EN;
}

void DMA1_Channel1_IRQHandler(void)
{
    uint32_t mask = __get_PRIMASK();
    __disable_irq();
    DMA1->IFCR = DMA_IFCR_CGIF1;
    tx_out += dma_len;
    dma_len = 0;
    dma_next();
    __set_PRIMASK(mask);
}

static bool uart_write(const void *data, int n)
{
    if (n <= 0) return true;
    uint32_t mask = __get_PRIMASK();
    __disable_irq();
    bool room = (uint32_t)n <= TXBUF - (tx_in - tx_out);
    if (room) {
        uint32_t at = tx_in % TXBUF, first = TXBUF - at;
        if (first > (uint32_t)n) first = (uint32_t)n;
        memcpy(&txbuf[at], data, first);
        memcpy(txbuf, (const uint8_t *)data + first, (uint32_t)n - first);
        tx_in += (uint32_t)n;
        dma_next();
    } else tx_lost++;
    __set_PRIMASK(mask);
    return room;
}

static void stream(const can_t *f)
{
    uint8_t b[GVRET_MAX];
    uart_write(b, gvret_frame(f, b));
}

static void log_step(uint32_t now)
{
    static uint32_t t_line, t_header, faults_out;
    static char buf[256];         // longest line is under 200
    if (now - t_header >= 10000 || !t_header) {        // repeated, because Wi-Fi may connect at any time
        t_header = now;
        uart_write(VCU_LOG_HEADER, (int)strlen(VCU_LOG_HEADER));
#ifdef BOARD_DUAL
        uart_write(VCU_DUAL_HEADER, (int)strlen(VCU_DUAL_HEADER));
#endif
        uart_write(buf, snprintf(buf, sizeof buf, "L,%lu,can_lost=%lu,stream_lost=%lu\n", (unsigned long)now, (unsigned long)ring_lost, (unsigned long)tx_lost));
    }
    if (vcu.faults.n_log - faults_out > 32) faults_out = vcu.faults.n_log - 32;
    if (faults_out != vcu.faults.n_log) {
        int n = vcu_fault_line(&vcu.faults.log[faults_out % 32], buf, sizeof buf);
        if (n < (int)sizeof buf && uart_write(buf, n)) faults_out++;
    }
    if (now - t_line >= LOG_MS) {
        t_line = now;
        int n = vcu_log_line(&vcu, buf, sizeof buf, now);
        uart_write(buf, n < (int)sizeof buf ? n : (int)sizeof buf - 1);
#ifdef BOARD_DUAL
        n = vcu_dual_line(&vcu, buf, sizeof buf, now);
        if (n < (int)sizeof buf) uart_write(buf, n);
#endif
    }
}

#ifdef BOARD_DUAL
// ------------------------------------------------------------------ Honda DC-DC, MPI and block monitor. 8 data bits, even parity
static USART_TypeDef *const LINK[LINK_COUNT] = {[LINK_DCDC] = USART2, [LINK_MPI] = USART1, [LINK_BLOCKS] = UART5};
static struct { volatile uint8_t b[64]; volatile uint32_t in; uint32_t out; } link_rx[LINK_COUNT];
static uint8_t dcdc_out[DCDC_LEN];
static volatile uint8_t dcdc_at = DCDC_LEN;

static void link_irq(link_t l)
{
    USART_TypeDef *u = LINK[l];
    uint32_t s = u->ISR;
    u->ICR = USART_ICR_PECF | USART_ICR_FECF | USART_ICR_NECF | USART_ICR_ORECF;
    if (s & USART_ISR_RXNE_RXFNE) {
        uint8_t byte = (uint8_t)u->RDR;
        // a damaged byte is dropped, which leaves its frame short: the next first byte starts again
        if (!(s & (USART_ISR_PE | USART_ISR_FE | USART_ISR_NE)) && link_rx[l].in - link_rx[l].out < 64) {
            link_rx[l].b[link_rx[l].in % 64] = byte;
            __DMB();
            link_rx[l].in++;
        }
    }
    if (u->CR1 & USART_CR1_TXEIE_TXFNFIE && s & USART_ISR_TXE_TXFNF) {
        u->TDR = dcdc_out[dcdc_at++];
        if (dcdc_at >= DCDC_LEN) u->CR1 &= ~USART_CR1_TXEIE_TXFNFIE;
    }
}
void USART1_IRQHandler(void) { link_irq(LINK_MPI); }
void USART2_IRQHandler(void) { link_irq(LINK_DCDC); }
void UART5_IRQHandler(void) { link_irq(LINK_BLOCKS); }

static void links_init(void)
{
    static const uint32_t BAUD[LINK_COUNT] = {[LINK_DCDC] = DCDC_BAUD, [LINK_MPI] = MPI_BAUD, [LINK_BLOCKS] = BLOCKS_BAUD};
    static const IRQn_Type IRQ[LINK_COUNT] = {[LINK_DCDC] = USART2_IRQn, [LINK_MPI] = USART1_IRQn, [LINK_BLOCKS] = UART5_IRQn};
    RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN | RCC_APB1ENR1_UART5EN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    (void)RCC->APB2ENR;
    for (int l = 0; l < LINK_COUNT; l++) {
        LINK[l]->BRR = (CLOCK_HZ + BAUD[l] / 2) / BAUD[l];
        if (l != LINK_BLOCKS) LINK[l]->CR2 = USART_CR2_RXINV | (l == LINK_DCDC ? USART_CR2_TXINV : 0);
        LINK[l]->CR1 = USART_CR1_M0 | USART_CR1_PCE | USART_CR1_RE | USART_CR1_RXNEIE_RXFNEIE | USART_CR1_UE | (l == LINK_DCDC ? USART_CR1_TE : 0);
        NVIC_SetPriority(IRQ[l], 6);
        NVIC_EnableIRQ(IRQ[l]);
    }
    alternate(PIN_DCDC_TX, 7);
    alternate(PIN_DCDC_RX, 7);
    alternate(PIN_MPI_RX, 7);
    alternate(PIN_BLOCKS_RX, 5);
}

static void links_step(uint32_t now)
{
    for (int l = 0; l < LINK_COUNT; l++)
        while (link_rx[l].out != link_rx[l].in) {
            uint8_t byte = link_rx[l].b[link_rx[l].out % 64];
            __DMB();
            link_rx[l].out++;
            vcu_serial(&vcu, (link_t)l, byte, now);
        }
}

static void dcdc_send(const uint8_t *frame)      // 12.7 ms on the wire, every 50 ms
{
    if (dcdc_at < DCDC_LEN) return;
    memcpy(dcdc_out, frame, DCDC_LEN);
    dcdc_at = 0;
    __DMB();
    USART2->CR1 |= USART_CR1_TXEIE_TXFNFIE;
}
#endif

// ------------------------------------------------------------------ watchdogs
static void iwdg_init(void)
{
    IWDG->KR = 0xCCCC;
    IWDG->KR = 0x5555;
    IWDG->PR = 0;                 // 32 kHz / 4
    IWDG->RLR = 800;              // 100 ms, before the external 200 ms one
    while (IWDG->SR) {}
    IWDG->KR = 0xAAAA;
}

static void kick(void)
{
    IWDG->KR = 0xAAAA;
    put(PIN_KICK, false);
    wait_us(2);
    put(PIN_KICK, true);
}

int main(void)
{
    uint32_t cause = RCC->CSR;
    RCC->CSR |= RCC_CSR_RMVF;
    pins_init();
    iwdg_init();                  // covers the start-up code too
    clock_init();
    pwm_init();
    adc_init();
    uart_init();
#ifdef BOARD_DUAL
    links_init();
#endif
    vcu_init(&vcu, PARAM_FLASH, cause & (RCC_CSR_IWDGRSTF | RCC_CSR_WWDGRSTF | RCC_CSR_SFTRSTF), 0);
    can_all_init();
    NVIC_SetPriorityGrouping(0);
    SysTick_Config(CLOCK_HZ / 1000);
    NVIC_SetPriority(SysTick_IRQn, 4);        // below CAN receive, whose FIFOs hold only 3 frames

    uint32_t t_poll = 0, t_control = 0, tx_runs = 0;
    bool enabled = false;
    for (;;) {
        while (ring_out != ring_in) {
            can_t f = ring[ring_out % RING];
            __DMB();
            ring_out++;
            stream(&f);
            vcu_rx(&vcu, &f);
        }
        uint32_t now = ms;
        if (now != t_poll) { t_poll = now; vcu_poll_bms(&vcu, now); }
        if (now - t_control < CONTROL_MS) continue;
        t_control = now;
#ifdef BOARD_DUAL
        links_step(now);
#endif
        vcu_in_t in;
        read_inputs(&in);
        vcu_control(&vcu, &in, now);          // checks the interlock and coil supply before the kick below
        bool drop = enabled && !vcu.out.master_enable;
        enabled = vcu.out.master_enable;
        write_outputs(&vcu.out);
#ifdef BOARD_DUAL
        if (vcu.out.dcdc_send) dcdc_send(vcu.out.dcdc_frame);
#endif
        // kick when control, fault check and the transmit interrupt have all run, and always to clock a drop into the latch
        if (vcu.tx_runs != tx_runs || drop) kick();
        tx_runs = vcu.tx_runs;
        can_recover();
        put(PIN_LED, now >> 9 & 1);
        log_step(now);
    }
}
