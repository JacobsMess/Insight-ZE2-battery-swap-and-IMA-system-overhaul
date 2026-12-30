"""Netlist of the dual-mode VCU, a fork of boards/vcu v0.2. It runs either the Yaris inverter, or an OI mini mainboard
driving Honda's MPI, and reads the stock pack's block voltages.

Circuits that didn't change come from boards/vcu/generator/design.py. The pack side of the block monitor (PACK) shares no
connection with the rest of the board; build.py measures the gap on the finished layout."""
import importlib.util
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]                       # boards/vcu-dual
BASE = ROOT.parent / 'vcu' / 'generator'
_spec = importlib.util.spec_from_file_location('vcu_design', BASE / 'design.py')
base = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(base)                                   # also puts the shared generator folder on the path
SHARED, LIBS, WIRED, Design = base.SHARED, base.LIBS, base.WIRED, base.Design
R1206, C1206, SOT23, HDR = 'Resistor_SMD:R_1206_3216Metric', base.C1206, base.SOT23, base.HDR
NAME, VERSION, PROJECT = 'ZE2 VCU DUAL', '0.1', 'vcu_dual'
Design.variant = PROJECT

# STM32G474RBT3: v0.2's map less its spare inputs and outputs, plus the MPI side
STM32 = {k: v for k, v in base.STM32.items() if v[0] not in
         ('OUT1_EN', 'OUT1_I', 'OUT2_EN', 'BRAKE_SNS', 'IN1_SNS', 'IN2_SNS', 'TSP_ADC', 'HOLD')}
STM32.update({
    'PC7': ('MAINP_EN', None, 'main+ coil, high side'), 'PC8': ('PRE_EN', None, 'precharge coil, high side'),
    'PC12': ('RLY2_EN', None, 'Honda relay 2 (IGHLD2): MPI 12 V and IPU fan, or pump and fan'),
    'PB9': ('FAN_PWM', 'TIM17_CH1', 'fan speed PWM'),
    'PB14': ('HOLD', None, 'supply self-hold (PD2 on v0.2)'),
    'PC14': ('MINI_EN', None, 'OI mini 12 V'), 'PB5': ('GATE_EN', None, 'MPI gate buffer enable'),
    'PB15': ('UDC_PWM', 'TIM15_CH2', 'bus voltage for the OI mini, filtered PWM'),
    'PB6': ('TMPHS_PWM', 'TIM4_CH1', 'MPI temperature for the OI mini, filtered PWM'),
    'PB3': ('SCI_TX', 'USART2_TX', 'Honda DC-DC serial out, inverted by the driver'),
    'PB4': ('SCI_RX', 'USART2_RX', 'Honda DC-DC serial in, inverted by the receiver'),
    'PA10': ('IPUA_RX', 'USART1_RX', 'MPI serial in, inverted by the receiver'),
    'PD2': ('BMON_RX', 'UART5_RX', 'stock pack block voltages, through the opto-coupler'),
    'PA2': ('DBG_TX', 'LPUART1_TX', 'debug UART out'), 'PA3': ('DBG_RX', 'LPUART1_RX', 'debug UART in'),
    'PB2': ('HALL_ADC', r'ADC\d_IN', 'battery current, fine range, or DC-DC output current'),
    'PC2': ('ISOC_ADC', r'ADC\d_IN', 'battery current, normal range'),
    'PA1': ('TIN_ADC', r'ADC\d_IN', 'battery temperature 1, or coolant inlet'),
    'PB0': ('TOUT_ADC', r'ADC\d_IN', 'battery temperature 3, or coolant outlet'),
    'PC3': ('TB2_ADC', r'ADC\d_IN', 'battery temperature 2'),
})

# Header pin -> (net, description). A, B and C keep Honda's wires on Honda's functions, so the car's own plugs fit. NEW positions
# are empty in the stock plug A and take terminals from the donor's B and C plugs. Numbers follow the Insight manual.
NEW = {f'A{n}' for n in (5, 11, 12, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 27)}
HEADER = {
    'A1': ('IGA', 'IGA wake'), 'A2': ('VBU', 'permanent 12 V'), 'A3': ('IG1', 'ignition'), 'A4': ('GND', 'power ground'),
    'A5': ('INV12', 'NEW: inverter board 12 V'),
    'A6': ('RLY2', 'relay 2 coil, low side'), 'A7': ('RLY1', 'relay 1 coil, low side'),
    'A8': ('IMA_H', 'IMA-CAN H'), 'A9': ('IMA_L', 'IMA-CAN L'),
    'A11': ('GND', 'NEW: inverter ground'), 'A12': ('ILK_RET', 'NEW: interlock loop return'),
    'A15': ('ILK_OUT', 'NEW: interlock loop out'), 'A16': ('DCDC_EN', 'NEW: Yaris DC-DC enable (IGCT), inverter board CONN4 pin 2'),
    'A17': ('VLO', 'NEW: Yaris DC-DC voltage setting (VLO), inverter board CONN10 pin 5'),
    'A18': ('BMS12', 'NEW: Captur pin 1'), 'A19': ('SAFE_OUT', 'NEW: 12 V to crash switch and emergency stop'),
    'A20': ('PCAN_H', 'NEW: private CAN H'), 'A21': ('PCAN_L', 'NEW: private CAN L'),
    'A22': ('SAFE_RET', 'NEW: return from crash switch and emergency stop'), 'A23': ('GND', 'NEW: Captur pin 6'),
    'A24': ('GND', 'NEW: spare ground'), 'A25': ('SCIDM', 'Honda DC-DC serial in'), 'A26': ('SCIMD', 'Honda DC-DC serial out'),
    'A27': ('PUMP', 'NEW: coolant pump speed PWM, pulls low'), 'A28': ('FAN', 'fan speed PWM, pulls low'),
    'A30': ('FCAN_H', 'F-CAN H'), 'A31': ('FCAN_L', 'F-CAN L'),
    'B1': ('RES_R1', 'resolver R1'), 'B2': ('RES_R2', 'resolver R2'), 'B5': ('ISOC', 'battery current, normal range'),
    'B6': ('PRE_HS', 'precharge coil +, 12 V side'), 'B8': ('ENC_S1', 'resolver S1'), 'B9': ('RES_BIAS', 'resolver S3'),
    'B10': ('GND', 'battery current sensor ground'), 'B12': ('HALL', 'battery current, fine range, or DC-DC current sensor'),
    'B13': ('T_TB2', 'battery temperature 2'), 'B14': ('MAINP_HS', 'main+ coil +, 12 V side'), 'B15': ('GND', 'contactor coil ground'),
    'B17': ('ENC_S2', 'resolver S2'), 'B18': ('RES_BIAS', 'resolver S4'), 'B19': ('GND', 'temperature sensor ground'),
    'B20': ('T_IN', 'battery temperature 1, or coolant inlet NTC'), 'B21': ('T_OUT', 'battery temperature 3, or coolant outlet NTC'),
    'B24': ('+5V_SENS', 'battery current sensor 5 V'),
    'C1': ('VSENS_U', 'U current sensor 5 V'), 'C2': ('IUPH', 'U current'), 'C3': ('GND', 'U current sensor ground'),
    'C6': ('MPI_WH', 'gate, W high'), 'C7': ('MPI_VH', 'gate, V high'), 'C8': ('VSENS_V', 'V current sensor 5 V'),
    'C9': ('IVPH', 'V current'), 'C11': ('GND', 'V current sensor ground'), 'C14': ('MPI_WL', 'gate, W low'),
    'C15': ('MPI_UL', 'gate, U low'), 'C16': ('VSENS_W', 'W current sensor 5 V'), 'C19': ('GND', 'W current sensor ground'),
    'C20': ('IPUA', 'MPI serial'), 'C21': ('MPI_VL', 'gate, V low'), 'C22': ('MPI_UH', 'gate, U high'),
    # stock pack taps, up to about 130 V end to end. E2 is one side of the service switch and the monitor's reference
    'E22': ('BT0', 'pack tap VHB0'), 'E10': ('BT1', 'pack tap VHB1'), 'E11': ('BT2', 'pack tap VHB2'), 'E1': ('BT3', 'pack tap VHB3'),
    'E2': ('BT4', 'pack tap VHB4, monitor reference'), 'E18': ('BT5', 'pack tap VHB5'), 'E19': ('BT6', 'pack tap VHB6'),
    'E8': ('BT7', 'pack tap VHB7'), 'E9': ('BT8', 'pack tap VHB8'),
}
TAPS = (0, 1, 2, 3, 5, 6, 7, 8)                                  # measured against tap 4


def pack_side(net):
    return bool(re.match(r'BT\d|.*_B$', net))


def with_sense(d, en, out, vs, sense, s):
    """High-side coil switch with its current read back (about 1.2 k / 550 = 2.2 V per A, typical, confirm on the bench)."""
    d.R(en, en + '_IN', '4k7', s)
    d.R(en + '_IN', 'GND', '100k', s)
    d.R('+3V3', en + '_DEN', '4k7', s)
    d.add('U', 'Power_Management:BTS5090-1EJA', None, 'BTS5090-1EJA',
          {'IN': en + '_IN', 'VS': vs, 'OUT': out, 'GND': 'GND', 'DEN': en + '_DEN', 'IS': en + '_IS'}, s)
    d.R(en + '_IS', 'GND', '1k2', s)
    d.R(en + '_IS', sense, '1k', s)
    d.C(sense, 'GND', '100n', s)
    d.clamp(sense, s)
    d.C(out, 'GND', '10n 50V', s)
    d.C(vs, 'GND', '100n 50V', s)
    d.schottky(out, 'COIL_CL', 'B360A', 'Diode_SMD:D_SMA', s)    # fast release, shared clamp


def safety(d):
    """v0.2's chain, except that the coils are now switched on the 12 V side. The coil supply rail may no longer swing
    negative, because it feeds the coil switches, so the fast-release clamp moves to the coil outputs."""
    base.safety(d)
    tvs, = [p for p in d.parts if p['value'] == 'SMBJ24A' and p['pins'] == {'1': 'GND', '2': 'COIL_CL'}]
    tvs['value'] = tvs['mpn'] = 'SMBJ18A'                        # 14 V + 23 V stays under the switch's own 41 V clamp
    rail, = [p for p in d.parts if p['pins'] == {'1': 'COIL12', '2': 'COIL_CL'}]
    rail['pins']['2'] = 'GND'


def buffer(d, chan, oe, s):
    conns = {'1OE': oe, '2OE': oe, 'VCC': '+5V', 'GND': 'GND'}
    for (i, o), n in zip(chan, '1A0 1A1 1A2 1A3 2A0 2A1 2A2 2A3'.split()):
        conns[n] = i
        if o:
            conns[n.replace('A', 'Y')] = o
    d.add('U', '74xx:74HCT244', 'Package_SO:SOIC-20W_7.5x12.8mm_P1.27mm', '74HCT244', conns, s, mpn='SN74HCT244DWR')
    d.C('+5V', 'GND', '100n', s)


def fet(d, src, name, out, s, gnd='GND'):
    d.R(src, name + '_G', '100R', s)
    d.R(name + '_G', 'GND', '100k', s)
    d.add('Q', 'Transistor_FET:2N7002', None, '2N7002', {'G': name + '_G', 'S': gnd, 'D': out}, s)


def drivers(d):
    s = 'drivers'
    buffer(d, [('RLY1_EN', 'RLY1_D'), ('RLY2_EN', 'RLY2_D')] + [('GND', None)] * 6, 'GND', s)
    for name in ('RLY1', 'RLY2'):
        d.R(name + '_EN', 'GND', '100k', s)
        d.R(name + '_D', name + '_G', '100R', s)
        d.R(name + '_G', 'GND', '100k', s)
        d.add('Q', 'Device:Q_NMOS_GDS', 'Package_TO_SOT_SMD:TO-252-2', 'NCE6020AK', {'G': name + '_G', 'D': name, 'S': 'GND'}, s)
        d.tvs(name, 'GND', 'SMBJ33A', s)
    for src, name in (('PUMP_PWM', 'PUMP'), ('FAN_PWM', 'FAN'), ('VLO_PWM', 'VLO')):
        fet(d, src, name, name, s)
    with_sense(d, 'MAINP_EN', 'MAINP_HS', 'COIL12', 'MAINP_I', s)
    with_sense(d, 'PRE_EN', 'PRE_HS', 'COIL12', 'PRE_I', s)
    for en, out in (('BMS_EN', 'BMS12'), ('DCDC_REQ', 'DCDC_EN'), ('MINI_EN', 'MINI12')):
        base.high_side(d, en, out, 'V12', s)


def serial(d):
    """Honda's three 10,417 baud lines. Idle is high; each stage inverts once."""
    s = 'inputs'
    fet(d, 'SCI_TX', 'SCIMD', 'SCIMD', s)                        # the DC-DC has the pull-up
    d.R('SCIDM', 'IG1', '4k7', s)                                # the MCM has the pull-up; ignition 12 V, so nothing drains at key-off
    d.R('IPUA', '+5V', '4k7', s)                                 # 5 V to start with; the receiver takes 5 V or 12 V
    for src, dst in (('SCIDM', 'SCI_RX'), ('IPUA', 'IPUA_RX')):
        d.R(src, src + '_Q', '22k', s)
        d.R(src + '_Q', 'GND', '10k', s)
        d.add('Q', 'Transistor_BJT:MMBT3904', None, 'MMBT3904', {'B': src + '_Q', 'E': 'GND', 'C': dst}, s)
        d.R(dst, '+3V3', '10k', s)


def inputs(d):
    s = 'inputs'
    for src, dst in (('T_IN', 'TIN_ADC'), ('T_OUT', 'TOUT_ADC'), ('T_TB2', 'TB2_ADC')):
        d.R(dst, '+3V3', '10k', s)
        d.R(src, dst, '1k', s)
        d.C(dst, 'GND', '100n', s)
        d.clamp(dst, s)
    for src, dst in (('HALL', 'HALL_ADC'), ('ISOC', 'ISOC_ADC')):
        d.R(src, dst, '10k', s)
        d.R(dst, 'GND', '20k', s)
        d.C(dst, 'GND', '10n', s)
        d.clamp(dst, s)
    for src in ('IG1', 'IGA'):
        base.digital_in(d, src, src + '_SNS', s)
    serial(d)


def mpi(d):
    """OI mini mainboard on two 1x20 sockets, and the 5 V gate buffer to Honda's MPI. The buffer needs both the
    processor's enable and the hardware latch, so a stalled processor or an open interlock also stops the gates."""
    s = 'mpi'
    sock = 'Connector_PinSocket_2.54mm:PinSocket_1x20_P2.54mm_Vertical'
    jp1 = {1: 'PCAN_H', 2: 'PCAN_L', 3: 'MINI_RX', 4: 'MINI_TX', 6: 'G_UH', 7: 'G_UL', 8: 'G_VH', 9: 'G_VL', 10: 'G_WH', 11: 'G_WL',
           12: 'RES_R2', 13: 'RES_R1', 14: 'ENC_S1', 15: 'ENC_S2', 16: 'RES_BIAS', 17: 'MINI_TMPHS', 18: 'MINI_UDC', 19: 'IUPH', 20: 'IVPH'}
    d.add('J', 'Connector_Generic:Conn_01x20', sock, 'OI mini JP1 socket', jp1, s)
    d.add('J', 'Connector_Generic:Conn_01x20', sock, 'OI mini JP2 socket',
          {1: 'GND', 2: 'MINI12', 3: 'MINI_VCC', 9: 'MINI_EMCY', 13: 'GND'}, s)
    phases = ('UH', 'UL', 'VH', 'VL', 'WH', 'WL')
    buffer(d, [('G_' + p, 'BUF_' + p) for p in phases] + [('GND', None)] * 2, 'OE_N', s)
    for p in phases:
        d.R('G_' + p, 'GND', '100k', s)
        d.R('BUF_' + p, 'MPI_' + p, '220R', s)              # Honda's own value
        d.R('MPI_' + p, 'GND', '10k', s)
    d.R('OE_N', '+5V', '10k', s)
    fet(d, 'GATE_EN', 'GATE', 'OE_N', s, gnd='OE_M')
    fet(d, 'MASTER_EN', 'GLATCH', 'OE_M', s)
    d.R('MINI12', 'MINI_EMCY', '1k', s)                          # emergency-stop input: healthy whenever the mini has power
    for src, dst in (('UDC_PWM', 'MINI_UDC'), ('TMPHS_PWM', 'MINI_TMPHS')):
        d.R(src, dst, '1k', s)
        d.C(dst, 'GND', '1u', s)
    for ph in 'UVW':
        d.R('+5V_SENS', 'VSENS_' + ph, '10R', s)
        d.C('VSENS_' + ph, 'GND', '100n', s)
    d.C('MINI12', 'GND', '10u 50V', s, C1206)
    d.add('J', 'Connector_Generic:Conn_01x04', HDR.format(4), 'OI web/Wi-Fi module', {1: 'MINI_VCC', 2: 'GND', 3: 'MINI_TX', 4: 'MINI_RX'}, s)
    d.C('MINI_VCC', 'GND', '22u', s, C1206)


def block_monitor(d):
    """Stock pack block voltages. Everything on the pack side is behind 3 M of resistors, or 1 k at the reference tap.
    Reads -100 to +100 V about tap 4, so it works whichever end of the pack is positive."""
    s = 'bmon'
    d.R('BT4', 'GND_B', '1k', s, R1206)
    pins = {}
    for i, t in enumerate(TAPS):
        d.R(f'BT{t}', f'BT{t}_1', '1M', s, R1206)
        d.R(f'BT{t}_1', f'BT{t}_2', '1M', s, R1206)
        d.R(f'BT{t}_2', f'V{t}_B', '1M', s, R1206)
        d.R(f'V{t}_B', '3V3_B', '100k', s)
        d.R(f'V{t}_B', 'GND_B', '100k', s)
        d.C(f'V{t}_B', 'GND_B', '100n', s)
        pins[f'PA{i}'] = f'V{t}_B'
    d.add('U', 'MCU_ST_STM32G0:STM32G030F6Px', None, 'STM32G030F6P6',
          {**pins, 'VDD': '3V3_B', 'VSS': 'GND_B', 'NRST': 'NRST_B', 'PA13': 'SWDIO_B', 'PA14/PA15': 'SWCLK_B', 'PB3/PB4/PB5/PB6': 'TX_B'}, s)
    d.C('3V3_B', 'GND_B', '100n', s)
    d.C('NRST_B', 'GND_B', '100n', s)
    d.add('J', 'Connector_Generic:Conn_01x05', HDR.format(5), 'Pack side SWD',
          {1: '3V3_B', 2: 'SWCLK_B', 3: 'GND_B', 4: 'SWDIO_B', 5: 'NRST_B'}, s)
    d.R('3V3_B', 'LEDA_B', '1k', s)                              # 2 mA; low = on, so idle is dark
    d.add('U', 'Isolator:EL817', 'Package_DIP:SMDIP-4_W9.53mm', 'EL817S1', {1: 'LEDA_B', 2: 'TX_B', 3: 'GND', 4: 'BMON_RX'}, s)
    d.R('BMON_RX', '+3V3', '1k', s)
    d.add('U', 'Converter_DCDC:TMA-0505S', None, 'B0505LS-1W', {1: '+5V', 2: 'GND', 4: 'GND_B', 6: '5V_B'}, s)
    d.C('+5V', 'GND', '10u', s, C1206)
    d.C('5V_B', 'GND_B', '10u', s, C1206)
    d.add('U', 'Regulator_Linear:AMS1117-3.3', None, 'AMS1117-3.3', {'VI': '5V_B', 'VO': '3V3_B', 'GND': 'GND_B'}, s)
    d.C('3V3_B', 'GND_B', '22u', s, C1206)


def build(variant=PROJECT):
    d = Design()
    d.add('J', 'VCU:MCM_HEADER_108', 'VCU:Honda_MCM_Header_108', 'MCM header', {k: v[0] for k, v in HEADER.items()}, 'harness')
    for _ in range(7):
        d.add('H', 'Mechanical:MountingHole', 'VCU:MountingHole_4mm', 'M4', {}, 'harness')
    base.STM32 = STM32                                           # base.mcu() reads its pin map from there
    for f in (base.power, safety, drivers, base.can, inputs, base.mcu, mpi, block_monitor):
        f(d)
    return d
