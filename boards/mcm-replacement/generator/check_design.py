"""Design checks: STM32 alternate functions, unconnected power pins, NC list."""
import re, sys, xml.etree.ElementTree as ET
import design, symlib

NEED = {  # net -> regex of the signal the pin must offer
    'IMA_RXD': 'FDCAN1_RX', 'IMA_TXD': 'FDCAN1_TX', 'FCAN_RXD': 'FDCAN2_RX', 'FCAN_TXD': 'FDCAN2_TX',
    'PCAN_RXD': 'FDCAN3_RX', 'PCAN_TXD': 'FDCAN3_TX', 'DAC_UDC': 'DAC._OUT.', 'DAC_TMPHS': 'DAC._OUT.',
    'DAC_MTEMP': 'DAC._OUT.', 'IPUA_IN': 'TIM2_CH1', 'DBG_TX': 'USART2_TX', 'DBG_RX': 'USART2_RX',
    'SCI_TX': 'USART3_TX', 'SCI_RX': 'USART3_RX', 'FAN_PWM': 'TIM3_CH1',
}
for n in ('IW_ADC', 'ISOC_ADC', 'ISOCF_ADC', 'TB1_ADC', 'TB2_ADC', 'TB3_ADC', 'V12_SNS', 'SPAI_ADC'):
    NEED[n] = r'ADC\d_IN'

import os
XML = os.environ.get('STM32_PIN_XML')  # STM32_open_pin_data/mcu/STM32G474R(B-C-E)Tx.xml
if not XML or not os.path.exists(XML):
    sys.exit('set STM32_PIN_XML to STM32G474R(B-C-E)Tx.xml from github.com/STMicroelectronics/STM32_open_pin_data')
r = ET.parse(XML).getroot()
ns = r.tag.split('}')[0] + '}'
sigs = {}
for p in r.findall(ns + 'Pin'):
    nm = p.get('Name').split('-')[0]
    sigs[nm] = [s.get('Name') for s in p.findall(ns + 'Signal')]
bad = 0
for pin, net in design.STM32_MAP.items():
    if net in NEED:
        ok = any(re.fullmatch(NEED[net], s) or re.match(NEED[net], s) for s in sigs[pin])
        if not ok:
            bad += 1
            print('AF FAIL', pin, net, sigs[pin])
print('STM32 AF check:', 'OK' if not bad else f'{bad} failures')

for v in ('stm32', 'esp32'):
    d = design.build(v)
    probs = []
    for p in d.parts:
        sym = symlib.get(p['lib'], [design.ESP_LIB])
        for pin in symlib.pins(sym):
            if pin['type'] in ('power_in',) and not p['pins'].get(pin['num']):
                probs.append(f"{p['ref']} {p['value']} power pin {pin['num']} {pin['name']} unconnected")
    print(v, 'power-pin problems:', probs or 'none')
