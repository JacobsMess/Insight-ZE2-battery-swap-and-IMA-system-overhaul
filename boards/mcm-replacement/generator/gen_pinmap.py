"""Full MCM connector pin map -> CSV + JSON (for the design document)."""
import csv, json
import design

def dest(net, variant):
    """Where a net ends up: controller pin(s), OI mini pin(s), or circuit."""
    d = design.build(variant)
    return d

def route(net):
    if net is None:
        return ('Not connected', '', '')
    mini = [f'JP1-{k} {design.MINI_JP1_NAMES[k]}' for k, v in design.MINI_JP1.items() if v == net]
    mini += [f'JP2-{k} {design.MINI_JP2_NAMES[k]}' for k, v in design.MINI_JP2.items() if v == net]
    return net, mini

CIRCUIT = {
    'IGA': ('Wake OR + IGA_SNS divider', 'IGA_SNS'), 'VBU': ('Fuse, reverse diode, TVS -> V12 rail', None),
    'IG1': ('Wake OR + IG1_SNS divider', 'IG1_SNS'), 'GND': ('Ground', None),
    'IGHLD2': ('2N7002 low-side + flyback', 'IGHLD2_EN'), 'IGHLD': ('2N7002 low-side + flyback', 'IGHLD_EN'),
    'IMA_H': ('TJA1051 #1 (IMA-CAN)', 'IMA_TXD/RXD'), 'IMA_L': ('TJA1051 #1 (IMA-CAN)', 'IMA_TXD/RXD'),
    'SCIDM': ('NPN level shift (inverting)', 'SCI_RX'), 'SCIMD': ('2N7002 open-drain, 1k pull-up to 12 V', 'SCI_TX'),
    'FANCTL': ('2N7002 low-side PWM', 'FAN_PWM'), 'FCAN_H': ('TJA1051 #2 (F-CAN)', 'FCAN_TXD/RXD'),
    'FCAN_L': ('TJA1051 #2 (F-CAN)', 'FCAN_TXD/RXD'), 'RES_R1': ('Direct', None), 'RES_R2': ('Direct', None),
    'ISOC': ('10k/20k divider', 'ISOC_ADC'), 'ISOCF': ('10k/20k divider', 'ISOCF_ADC'),
    'PRE_OUT': ('BTS5090 high-side', 'PRE_EN'), 'CNT_OUT': ('BTS5090 high-side', 'CNT_EN'),
    'RES_S1': ('0R link', None), 'RES_S2': ('0R link', None), 'RES_S3': ('0R link to RES_BIAS', None),
    'RES_S4': ('0R link to RES_BIAS', None), 'TB1': ('10k pull-up, 1k + 100n', 'TB1_ADC'),
    'TB2': ('10k pull-up, 1k + 100n', 'TB2_ADC'), 'TB3': ('10k pull-up, 1k + 100n', 'TB3_ADC'),
    'VSENS_ISOC': ('5 V sensor rail via 10R', None), 'VSENS_U': ('5 V sensor rail via 10R', None),
    'VSENS_V': ('5 V sensor rail via 10R', None), 'VSENS_W': ('5 V sensor rail via 10R', None),
    'IUPH': ('10k/20k divider -> I_L1', None), 'IVPH': ('10k/20k divider -> I_L2', None),
    'IWPH': ('10k/20k divider', 'IW_ADC'), 'IPUA': ('NPN level shift (inverting), optional 4k7 pull-up', 'IPUA_IN'),
    'BMS12': ('BTS5090 high-side', 'BMS_PWR_EN'), 'PCAN_H': ('TJA1051 #3 (private CAN), shared with OI mini', 'PCAN_TXD/RXD'),
    'PCAN_L': ('TJA1051 #3 (private CAN), shared with OI mini', 'PCAN_TXD/RXD'),
    'SPIO1': ('1k + BAT54S clamp', 'SPIO1_MCU'), 'SPIO2': ('1k + BAT54S clamp', 'SPIO2_MCU'),
    'SPAI': ('47k/10k divider', 'SPAI_ADC'),
}
for ph in ('UH', 'UL', 'VH', 'VL', 'WH', 'WL'):
    CIRCUIT['MPI_' + ph] = ('74HCT244 5 V push-pull (default) or 2N7002 open-collector', 'GATE_EN')

def ctrl_pin(sig, variant):
    if not sig:
        return ''
    out = []
    for s in sig.split('/'):
        s = s if s.endswith(('_SNS', '_ADC', '_EN', '_IN', '_MCU', 'PWM', '_TX', '_RX')) or '_' in s else s
        names = [s] if not s.endswith(('TXD', 'RXD')) and '/' not in s else [s]
        for n in (sig.replace('TXD/RXD', 'TXD'), sig.replace('TXD/RXD', 'RXD')) if 'TXD/RXD' in sig else (sig,):
            pass
    nets = [sig.replace('TXD/RXD', 'TXD'), sig.replace('TXD/RXD', 'RXD')] if 'TXD/RXD' in sig else [sig]
    for n in nets:
        if variant == 'stm32':
            out += [p for p, v in design.STM32_MAP.items() if v == n]
        else:
            g = [p for p, v in design.ESP_MAP.items() if v == n]
            g += [f'TCA9535 {p}' for p, v in design.TCA_MAP.items() if v == n]
            g += [f'ADS7828 {p}' for p, v in design.ADS_MAP.items() if v == n]
            if n == 'PCAN_TXD' or n == 'PCAN_RXD':
                g = ['MCP2518FD (SPI)']
            out += g
    return ' / '.join(dict.fromkeys(out))

rows = []
for cid, (n, *_ ) in design.CONN.items():
    for pin in range(1, n + 1):
        sig = design.MCM_PINS[cid].get(pin)
        if not sig:
            rows.append(dict(conn=cid, pin=pin, oem='-', net='', role='Not in ETM table: leave open, check harness', circuit='', stm32='', esp32='', mini=''))
            continue
        oem, net, role = sig
        circ, csig = CIRCUIT.get(net, ('', None)) if net else ('Not connected', None)
        mini = []
        if net and net != 'GND':
            mini = [f'JP1-{k} {design.MINI_JP1_NAMES[k]}' for k, v in design.MINI_JP1.items() if v == net]
            mini += [f'JP2-{k} {design.MINI_JP2_NAMES[k]}' for k, v in design.MINI_JP2.items() if v == net]
            via = {'IUPH': 'JP1-19 I_L1', 'IVPH': 'JP1-20 I_L2', 'RES_S1': 'JP1-14 ENC_A', 'RES_S2': 'JP1-15 ENC_B',
                   'RES_S3': 'JP1-16 RES_BIAS', 'RES_S4': 'JP1-16 RES_BIAS', 'MPI_UH': 'JP1-6 TIM1_CH1',
                   'MPI_UL': 'JP1-7 TIM1_CH1N', 'MPI_VH': 'JP1-8 TIM1_CH2', 'MPI_VL': 'JP1-9 TIM1_CH2N',
                   'MPI_WH': 'JP1-10 TIM1_CH3', 'MPI_WL': 'JP1-11 TIM1_CH3N'}
            if net in via:
                mini.append(via[net] + ' (via conditioning)')
        rows.append(dict(conn=cid, pin=pin, oem=oem, net=net or '', role=role, circuit=circ,
                         stm32=ctrl_pin(csig, 'stm32') + (' (gate enable)' if csig == 'GATE_EN' else ''), esp32=ctrl_pin(csig, 'esp32') + (' (gate enable)' if csig == 'GATE_EN' else ''), mini=', '.join(mini)))

with open(design.ROOT / 'MCM_pin_map.csv', 'w', newline='') as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0]))
    w.writeheader(); w.writerows(rows)
used = [r for r in rows if r['oem'] != '-']
print(len(rows), 'pins,', len(used), 'used')
for r in used[:60]:
    print(r['conn'], r['pin'], r['oem'], '|', r['circuit'], '|', r['stm32'], '|', r['esp32'], '|', r['mini'])
