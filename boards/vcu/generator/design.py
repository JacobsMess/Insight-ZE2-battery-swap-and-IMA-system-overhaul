"""Netlist of the Insight ZE2 VCU: parts, nets, STM32 pin map and header pin map.

Single source for the schematic, the board, the BOM and the pin-map table. Shared KiCad helpers come from
boards/mcm-replacement/generator. No high voltage enters this board."""
import csv
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]                       # boards/vcu
SHARED = ROOT.parent / 'mcm-replacement' / 'generator'
sys.path.append(str(SHARED))
import symlib  # noqa: E402

LIBS = [str(Path(__file__).resolve().parent / 'lib')]
NAME, VERSION, PROJECT = 'ZE2 VCU', '0.2', 'vcu'

R0603, C0603, C1206 = 'Resistor_SMD:R_0603_1608Metric', 'Capacitor_SMD:C_0603_1608Metric', 'Capacitor_SMD:C_1206_3216Metric'
SOT23 = 'Package_TO_SOT_SMD:SOT-23'
JP_OPEN = 'Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm'
JP_SHUT = 'Jumper:SolderJumper-2_P1.3mm_Bridged_RoundedPad1.0x1.5mm'
HDR = 'Connector_PinHeader_2.54mm:PinHeader_1x0{}_P2.54mm_Vertical'

# STM32G474RBT3 pin -> (net, function the pin must offer or None for plain GPIO, description)
STM32 = {
    'PA11': ('IMA_RXD', 'FDCAN1_RX', 'IMA-CAN receive'), 'PA12': ('IMA_TXD', 'FDCAN1_TX', 'IMA-CAN transmit'),
    'PB12': ('FCAN_RXD', 'FDCAN2_RX', 'F-CAN receive'), 'PB13': ('FCAN_TXD', 'FDCAN2_TX', 'F-CAN transmit'),
    'PA8': ('PCAN_RXD', 'FDCAN3_RX', 'private CAN receive'), 'PA15': ('PCAN_TXD', 'FDCAN3_TX', 'private CAN transmit'),
    'PC7': ('MAINP_EN', None, 'main+ coil, low side'), 'PC8': ('PRE_EN', None, 'precharge coil, low side'),
    'PB5': ('OUT1_EN', None, 'spare output 1, low side with current sense'),
    'PA4': ('KICK', None, 'watchdog kick; its rising edge also clocks the master-enable latch'),
    'PA5': ('MASTER_REQ', None, 'master-enable request (latch data)'),
    'PC9': ('INV_EN', None, 'inverter 12 V'), 'PC10': ('BMS_EN', None, 'Captur BMS 12 V'),
    'PC4': ('DCDC_REQ', None, 'DC-DC enable (IGCT)'),
    'PC11': ('RLY1_EN', None, 'Honda relay 1 (IGHLD)'), 'PC12': ('RLY2_EN', None, 'Honda relay 2 (IGHLD2, was the IPU fan feed): pump and fan supply'),
    'PC6': ('PUMP_PWM', 'TIM3_CH1', 'coolant pump speed PWM'), 'PB3': ('OUT2_EN', None, 'spare output 2'),
    'PB9': ('FAN_PWM', 'TIM17_CH1', 'radiator fan speed PWM'), 'PA9': ('VLO_PWM', 'TIM1_CH2', 'Yaris DC-DC voltage setting (VLO), about 20 Hz'), 'PB7': ('LED', None, 'on-board LED'),
    'PD2': ('HOLD', None, 'supply self-hold'),
    'PC13': ('IG1_SNS', None, 'ignition IG1, high = on'), 'PA7': ('IGA_SNS', None, 'IGA, high = on'),
    'PB14': ('BRAKE_SNS', None, 'brake switch, high = 12 V present'),
    'PB15': ('IN1_SNS', None, 'spare input 1, high = 12 V present'), 'PB6': ('IN2_SNS', None, 'spare input 2, high = 12 V present'),
    'PA6': ('ILK_SNS', None, 'interlock loop, high = closed'),
    'PA0': ('SAFE_SNS', None, 'crash switch and emergency stop, high = closed'),
    'PC5': ('COIL_SNS', r'ADC\d_IN', 'coil supply after the master switch'),
    'PC0': ('MAINP_I', r'ADC\d_IN', 'main+ coil current'), 'PC1': ('PRE_I', r'ADC\d_IN', 'precharge coil current'),
    'PC2': ('OUT1_I', r'ADC\d_IN', 'spare output 1 current'),
    'PB1': ('V12_SNS', r'ADC\d_IN', '12 V supply'), 'PB2': ('HALL_ADC', r'ADC\d_IN', 'DC-DC output current'),
    'PA1': ('TIN_ADC', r'ADC\d_IN', 'coolant inlet temperature'), 'PB0': ('TOUT_ADC', r'ADC\d_IN', 'coolant outlet temperature'),
    'PC3': ('TSP_ADC', r'ADC\d_IN', 'spare thermistor'),
    'PB10': ('LOG_TX', 'USART3_TX', 'UART to the ESP32'), 'PB11': ('LOG_RX', 'USART3_RX', 'UART from the ESP32'),
    'PA2': ('DBG_TX', 'USART2_TX', 'debug UART out'), 'PA3': ('DBG_RX', 'USART2_RX', 'debug UART in'),
    'PA13': ('SWDIO', 'SYS_JTMS-SWDIO', 'SWD'), 'PA14': ('SWCLK', 'SYS_JTCK-SWCLK', 'SWD'),
    'PB8': ('BOOT0', None, 'BOOT0'), 'PG10': ('NRST', None, 'reset'),
    'PF0': ('HSE_IN', 'RCC_OSC_IN', '8 MHz crystal'), 'PF1': ('HSE_OUT', 'RCC_OSC_OUT', '8 MHz crystal'),
}

# Header pin -> (net, description). Every pin used here has a wire in the stock plug (2010-11 ZE2 ETM connector tables),
# because there are no spare terminals. Sockets B and C carry new looms spliced to the donor's plugs. Socket E only goes
# to an empty set of headers. Each switched return (SAFE_RET, ILK_RET) has only ground or open neighbours, so a bridged pin can't fake
# a closed loop. The CAN pairs use the resolver's two twisted pairs.
HEADER = {
    'A1': ('IGA', 'IGA wake'), 'A2': ('VBU', 'permanent 12 V'), 'A3': ('IG1', 'ignition'), 'A4': ('GND', 'power ground'),
    'A6': ('RLY2', 'relay 2 coil, low side: feeds the pump and fan'), 'A7': ('RLY1', 'relay 1 coil, low side'),
    'A8': ('IMA_H', 'IMA-CAN H'), 'A9': ('IMA_L', 'IMA-CAN L'), 'A26': ('PUMP', 'coolant pump speed PWM, pulls low'),
    'A28': ('FAN', 'radiator fan speed PWM, pulls low'), 'A30': ('FCAN_H', 'F-CAN H'), 'A31': ('FCAN_L', 'F-CAN L'),
    'B1': ('SAFE_OUT', '12 V to crash switch and emergency stop'), 'B2': ('BMS12', 'Captur pin 1'),
    'B5': ('SAFE_RET', 'return from crash switch and emergency stop'), 'B6': ('PRE_LS', 'Captur pin 3, precharge coil'),
    'B7': ('OUT1', 'spare output 1, low side'), 'B8': ('PCAN_H', 'Captur pin 5'), 'B9': ('PCAN_L', 'Captur pin 10'),
    'B10': ('GND', 'DC-DC current sensor ground'), 'B12': ('HALL', 'DC-DC current sensor signal'),
    'B13': ('GND', 'Captur pin 6'), 'B14': ('MAINP_LS', 'Captur pin 4, main+ coil'),
    'B15': ('COIL12', 'Captur pin 7, coil supply'), 'B17': ('PCAN_H', 'inverter CAN H'), 'B18': ('PCAN_L', 'inverter CAN L'),
    'B19': ('GND', 'coolant sensor ground'), 'B20': ('T_IN', 'coolant inlet NTC'), 'B21': ('T_OUT', 'coolant outlet NTC'),
    'B24': ('+5V_SENS', 'DC-DC current sensor 5 V'),
    'C1': ('INV12', 'inverter board 12 V'), 'C2': ('ILK_OUT', 'interlock loop out'), 'C3': ('ILK_RET', 'interlock loop return'),
    'C6': ('BRAKE', 'brake switch, 12 V when pressed'), 'C7': ('IN1', 'spare input 1, 12 V when on'),
    'C8': ('INV12', 'inverter board 12 V, second wire'), 'C9': ('DCDC_EN', 'Yaris DC-DC enable (IGCT), inverter board CONN4 pin 2'),
    'C11': ('GND', 'inverter ground'), 'C14': ('OUT2', 'spare output 2, low side'), 'C15': ('IN2', 'spare input 2, 12 V when on'),
    'C16': ('T_SP', 'spare NTC'), 'C17': ('VLO', 'Yaris DC-DC voltage setting (VLO), inverter board CONN10 pin 5'),
    'C19': ('GND', 'inverter ground, second wire'), 'C22': ('GND', 'spare ground'),
}
# positions with a wire in the stock plugs, from the ETM tables in boards/mcm-replacement/MCM_pin_map.csv
WIRED = {r['conn'] + r['pin'] for r in csv.DictReader(open(ROOT.parent / 'mcm-replacement' / 'MCM_pin_map.csv')) if r['oem'] != '-'}


class Design:
    variant = PROJECT

    def __init__(self):
        self.parts, self.count = [], defaultdict(int)

    def add(self, prefix, lib, fp, value, conns, sheet, mpn='', note=''):
        pins = symlib.pins(symlib.get(lib, LIBS))
        nums, pinnet = {p['num'] for p in pins}, {}
        for k, net in conns.items():
            hits = [str(k)] if str(k) in nums else [p['num'] for p in pins if p['name'] == k]
            if not hits:
                raise KeyError(f'{lib}: no pin {k}')
            pinnet.update({h: net for h in hits})
        self.count[prefix] += 1
        self.parts.append(dict(ref=f'{prefix}{self.count[prefix]}', lib=lib, value=value, mpn=mpn, sheet=sheet, dnp=False,
                               fp=fp or symlib.prop(symlib.get(lib, LIBS), 'Footprint'), pins=pinnet, note=note))

    def R(self, a, b, val, s, fp=R0603):
        self.add('R', 'Device:R', fp, val, {1: a, 2: b}, s)

    def C(self, a, b, val, s, fp=C0603):
        self.add('C', 'Device:C', fp, val, {1: a, 2: b}, s)

    def clamp(self, net, s):
        """Schottky clamp to 3.3 V and ground for a processor pin fed from the harness."""
        self.add('D', 'Diode:BAT54S', SOT23, 'BAT54S', {'A': 'GND', 'K': '+3V3', 'COM': net}, s)

    def tvs(self, k, a, val, s):
        self.add('D', 'Device:D_Zener', 'Diode_SMD:D_SMB', val, {1: k, 2: a}, s, mpn=val)   # pad 1 = cathode

    def schottky(self, k, a, val, fp, s):
        self.add('D', 'Device:D_Schottky', fp, val, {1: k, 2: a}, s)

    def nets(self):
        n = defaultdict(list)
        for p in self.parts:
            for pin, net in p['pins'].items():
                if net:
                    n[net].append((p['ref'], pin))
        return n


def digital_in(d, src, dst, s, top='22k'):
    """12 V level to a logic input: above 2.31 V (0.7 x 3.3) from about 7.4 V in."""
    d.R(src, dst, top, s)
    d.R(dst, 'GND', '10k', s)
    d.C(dst, 'GND', '100n', s)
    d.clamp(dst, s)


def analog_12v(d, src, dst, s):
    d.R(src, dst, '47k', s)
    d.R(dst, 'GND', '10k', s)
    d.C(dst, 'GND', '100n', s)
    d.clamp(dst, s)


def high_side(d, en, out, vs, s):
    d.R(en, en + '_IN', '4k7', s)
    d.R(en + '_IN', 'GND', '100k', s)
    d.add('U', 'Power_Management:BTS5090-1EJA', None, 'BTS5090-1EJA',
          {'IN': en + '_IN', 'VS': vs, 'OUT': out, 'GND': 'GND', 'DEN': 'GND', 'IS': en + '_IS'}, s)
    d.R(en + '_IS', 'GND', '1k2', s)
    d.C(out, 'GND', '10n 50V', s)
    d.C(vs, 'GND', '100n 50V', s)


def power(d):
    s = 'power'
    d.add('F', 'Device:Polyfuse', 'Fuse:Fuse_2920_7451Metric', 'PTC 3A hold', {1: 'VBU', 2: 'VBU_F'}, s)
    d.schottky('V12', 'VBU_F', 'B540C', 'Diode_SMD:D_SMC', s)
    d.tvs('V12', 'GND', 'SMBJ24A', s)
    d.add('C', 'Device:C_Polarized', 'Capacitor_SMD:CP_Elec_6.3x7.7', '47u 35V', {1: 'V12', 2: 'GND'}, s)
    d.C('V12', 'GND', '10u 50V', s, C1206)
    # the inverter board draws about 2 A, so it has its own feed: two fuses in parallel, about 4 A hold when hot
    for _ in range(2):
        d.add('F', 'Device:Polyfuse', 'Fuse:Fuse_2920_7451Metric', 'PTC 3A hold', {1: 'VBU', 2: 'INV_F'}, s)
    d.schottky('V12_INV', 'INV_F', 'B540C', 'Diode_SMD:D_SMC', s)
    d.tvs('V12_INV', 'GND', 'SMBJ24A', s)
    high_side(d, 'INV_EN', 'INV12', 'V12_INV', s)
    # wake: IG1 or IGA, then HOLD from the processor
    d.add('D', 'Diode:BAT54C', SOT23, 'BAT54C', {1: 'IG1', 2: 'IGA', 3: 'WAKE'}, s)
    d.R('WAKE', 'BUCK_EN', '100k', s)
    d.R('BUCK_EN', 'GND', '22k', s)
    d.schottky('BUCK_EN', 'HOLD', 'BAT54WS', 'Diode_SMD:D_SOD-323', s)
    # 5 V buck, same circuit as the MCM replacement board
    d.add('U', 'Regulator_Switching:TPS54360DDA', None, 'TPS54360DDA',
          {'VIN': 'V12', 'EN': 'BUCK_EN', 'RT/CLK': 'BUCK_RT', 'FB': 'BUCK_FB', 'COMP': 'BUCK_COMP', 'BOOT': 'BUCK_BOOT',
           'SW': 'BUCK_SW', 'GND': 'GND', 'GNDPAD': 'GND'}, s)
    d.C('V12', 'GND', '4u7 50V', s, C1206)
    d.C('V12', 'GND', '4u7 50V', s, C1206)
    d.R('BUCK_RT', 'GND', '220k', s)                # about 440 kHz
    d.R('BUCK_COMP', 'BUCK_CC', '15k', s)
    d.C('BUCK_CC', 'GND', '4n7', s)
    d.C('BUCK_COMP', 'GND', '47p', s)
    d.C('BUCK_BOOT', 'BUCK_SW', '100n', s)
    d.schottky('BUCK_SW', 'GND', 'B360A', 'Diode_SMD:D_SMA', s)
    d.add('L', 'Device:L', 'Inductor_SMD:L_Bourns_SRR1260', '22u', {1: 'BUCK_SW', 2: '+5V'}, s)
    d.R('+5V', 'BUCK_FB', '47k', s)                   # 4.93 V, from JLC basic values
    d.R('BUCK_FB', 'GND', '9k1', s)
    d.C('+5V', 'GND', '22u', s, C1206)
    d.C('+5V', 'GND', '22u', s, C1206)
    d.add('U', 'Regulator_Linear:AMS1117-3.3', None, 'AMS1117-3.3', {'VI': '+5V', 'VO': '+3V3', 'GND': 'GND'}, s)
    d.C('+5V', 'GND', '10u', s, C1206)
    d.C('+3V3', 'GND', '22u', s, C1206)
    d.C('+3V3', 'GND', '100n', s)
    d.add('FB', 'Device:FerriteBead', 'Inductor_SMD:L_0805_2012Metric', '600R@100MHz', {1: '+5V', 2: '+5V_SENS'}, s)
    d.C('+5V_SENS', 'GND', '10u', s, C1206)
    analog_12v(d, 'V12', 'V12_SNS', s)
    for net in ('V12', 'GND', '+5V', '+3V3', '+5V_SENS', 'SAFE_RET', 'VDDA', 'COIL12', 'V12_INV'):
        d.add('#FLG', 'power:PWR_FLAG', None, 'PWR_FLAG', {1: net}, s)


def safety(d):
    """Coil supply: VBU -> fuse -> crash switch and e-stop (harness) -> master switch -> coils -> low-side drivers.
    The master switch follows a latch that only a live processor can set and that a stall or an open interlock clears."""
    s = 'safety'
    d.add('F', 'Device:Polyfuse', 'Fuse:Fuse_2920_7451Metric', 'PTC 3A hold', {1: 'VBU', 2: 'SAFE_F'}, s)
    d.schottky('SAFE_OUT', 'SAFE_F', 'B540C', 'Diode_SMD:D_SMC', s)
    d.tvs('SAFE_RET', 'GND', 'SMBJ24A', s)            # also the freewheel path if the loop opens under load
    d.C('SAFE_RET', 'GND', '10u 50V', s, C1206)
    d.R('MASTER_EN', 'MASTER_IN', '4k7', s)
    d.R('MASTER_IN', 'GND', '100k', s)
    d.add('U', 'Power_Management:BTS5090-1EJA', None, 'BTS5090-1EJA',
          {'IN': 'MASTER_IN', 'VS': 'SAFE_RET', 'OUT': 'COIL12', 'GND': 'GND', 'DEN': 'GND', 'IS': 'MASTER_IS'}, s)
    d.R('MASTER_IS', 'GND', '1k2', s)
    # fast release: lets the coil supply swing to about -27 V when the master switch opens
    d.tvs('GND', 'COIL_CL', 'SMBJ24A', s)
    d.schottky('COIL12', 'COIL_CL', 'B360A', 'Diode_SMD:D_SMA', s)
    digital_in(d, 'SAFE_RET', 'SAFE_SNS', s)
    analog_12v(d, 'COIL12', 'COIL_SNS', s)
    # watchdog and latch
    d.add('U', 'VCU:TPS3820', None, 'TPS3820-33', {1: 'WD_RST', 2: 'GND', 3: '+3V3', 4: 'KICK', 5: '+3V3'}, s,
          mpn='TPS3820-33DBVR')                       # 200 ms (112-300); also resets below 2.93 V and for 25 ms at power-on
    d.C('+3V3', 'GND', '100n', s)
    d.R('WD_RST', 'WD_OK', '10k', s)                  # push-pull output, and the interlock below also pulls WD_OK low
    d.C('WD_OK', 'GND', '100n', s)
    d.add('U', '74xGxx:74LVC1G17', 'Package_TO_SOT_SMD:SOT-353_SC-70-5', '74LVC1G17',
          {2: 'WD_OK', 3: 'GND', 4: 'LATCH_CLR', 5: '+3V3'}, s)
    d.C('+3V3', 'GND', '100n', s)
    d.add('U', 'VCU:74LVC1G74', None, '74LVC1G74', {1: 'KICK', 2: 'MASTER_REQ', 4: 'GND', 5: 'MASTER_EN', 6: 'LATCH_CLR',
                                                  7: '+3V3', 8: '+3V3'}, s)
    d.C('+3V3', 'GND', '100n', s)
    d.R('KICK', 'GND', '1k', s)                       # not weaker: a floating WDI turns the TPS3820 watchdog off
    d.R('MASTER_REQ', 'GND', '100k', s)
    # interlock loop: about 6 mA, low = open = latch cleared
    d.R('V12', 'ILK_OUT', '1k', s, 'Resistor_SMD:R_1206_3216Metric')
    d.R('ILK_RET', 'GND', '1k', s, 'Resistor_SMD:R_1206_3216Metric')
    digital_in(d, 'ILK_RET', 'ILK_SNS', s, top='4k7')
    d.R('ILK_RET', 'ILK_G', '10k', s)
    d.C('ILK_G', 'GND', '100n', s)
    d.R('ILK_BAD', '+3V3', '10k', s)
    d.add('Q', 'Transistor_FET:2N7002', None, '2N7002', {'G': 'ILK_G', 'S': 'GND', 'D': 'ILK_BAD'}, s)
    d.add('Q', 'Transistor_FET:2N7002', None, '2N7002', {'G': 'ILK_BAD', 'S': 'GND', 'D': 'WD_OK'}, s)


def drivers(d):
    s = 'drivers'
    # 3.3 V logic to 5 V gate drive
    chan = [('MAINP_EN', 'MAINP_D'), ('PRE_EN', 'PRE_D'), ('OUT1_EN', 'OUT1_D'), ('RLY1_EN', 'RLY1_D'),
            ('RLY2_EN', 'RLY2_D'), ('PUMP_PWM', 'PUMP_D'), ('FAN_PWM', 'FAN_D'), ('OUT2_EN', 'OUT2_D')]
    conns = {'1OE': 'GND', '2OE': 'GND', 'VCC': '+5V', 'GND': 'GND'}
    for (i, o), n in zip(chan, ('1A0 1A1 1A2 1A3 2A0 2A1 2A2 2A3').split()):
        conns[n], conns[n.replace('A', 'Y')] = i, o
    d.add('U', '74xx:74HCT244', 'Package_SO:SOIC-20W_7.5x12.8mm_P1.27mm', '74HCT244', conns, s, mpn='SN74HCT244DWR')
    d.C('+5V', 'GND', '100n', s)
    for i, _ in chan:
        d.R(i, 'GND', '100k', s)
    for name in ('MAINP', 'PRE', 'OUT1'):            # contactor coils and spare output 1: clamp and 0.47 ohm current sense
        d.R(name + '_D', name + '_G', '100R', s)
        d.R(name + '_G', 'GND', '100k', s)
        d.add('Q', 'Device:Q_NMOS_GDS', 'Package_TO_SOT_SMD:TO-252-2', 'NCE6020AK',
              {'G': name + '_G', 'D': name + ('' if name == 'OUT1' else '_LS'), 'S': name + '_S'}, s)
        d.tvs(name + ('' if name == 'OUT1' else '_LS'), 'GND', 'SMBJ33A', s)
        d.R(name + '_S', 'GND', '0R47', s, 'Resistor_SMD:R_2512_6332Metric')
        d.R(name + '_S', name + '_I', '1k', s)
        d.C(name + '_I', 'GND', '100n', s)
        d.clamp(name + '_I', s)
    for name in ('RLY1', 'RLY2', 'OUT2'):
        d.R(name + '_D', name + '_G', '100R', s)
        d.R(name + '_G', 'GND', '100k', s)
        d.add('Q', 'Device:Q_NMOS_GDS', 'Package_TO_SOT_SMD:TO-252-2', 'NCE6020AK',
              {'G': name + '_G', 'D': name, 'S': 'GND'}, s)
        d.tvs(name, 'GND', 'SMBJ33A', s)
    for gate, name in (('PUMP_D', 'PUMP'), ('FAN_D', 'FAN'), ('VLO_PWM', 'VLO')):     # open drain
        d.R(gate, name + '_G', '100R', s)
        d.R(name + '_G', 'GND', '100k', s)
        d.add('Q', 'Transistor_FET:2N7002', None, '2N7002', {'G': name + '_G', 'S': 'GND', 'D': name}, s)
    for en, out in (('BMS_EN', 'BMS12'), ('DCDC_REQ', 'DCDC_EN')):
        high_side(d, en, out, 'V12', s)


def can(d):
    s = 'can'
    for bus, label in (('IMA', 'IMA-CAN'), ('FCAN', 'F-CAN'), ('PCAN', 'private CAN')):
        silent = 'FCAN_S' if bus == 'FCAN' else 'GND'
        d.add('U', 'Interface_CAN_LIN:TJA1051T-3', None, 'TJA1051T/3',
              {'TXD': bus + '_TXD', 'RXD': bus + '_RXD', 'VCC': '+5V', 'VIO': '+3V3', 'GND': 'GND',
               'CANH': bus + '_H', 'CANL': bus + '_L', 'S': silent}, s, note=label)
        d.C('+5V', 'GND', '100n', s)
        d.C('+3V3', 'GND', '100n', s)
        d.add('D', 'Power_Protection:NUP2105L', None, 'NUP2105L', {1: bus + '_H', 2: bus + '_L', 3: 'GND'}, s)
        if bus == 'FCAN':                             # listen-only until this jumper is closed
            d.R('FCAN_S', '+3V3', '10k', s)
            d.add('JP', 'Jumper:SolderJumper_2_Open', JP_OPEN, 'F-CAN transmit', {1: 'FCAN_S', 2: 'GND'}, s)
        d.add('JP', 'Jumper:SolderJumper_2_Bridged', JP_SHUT,
              f'{label} 120R', {1: bus + '_H', 2: bus + '_TA'}, s)
        d.R(bus + '_TA', bus + '_TM', '60R4', s)
        d.R(bus + '_TM', bus + '_L', '60R4', s)
        d.C(bus + '_TM', 'GND', '4n7', s)


def inputs(d):
    s = 'inputs'
    for src, dst in (('T_IN', 'TIN_ADC'), ('T_OUT', 'TOUT_ADC'), ('T_SP', 'TSP_ADC')):
        d.R(dst, '+3V3', '10k', s)
        d.R(src, dst, '1k', s)
        d.C(dst, 'GND', '100n', s)
        d.clamp(dst, s)
    d.R('HALL', 'HALL_ADC', '10k', s)
    d.R('HALL_ADC', 'GND', '20k', s)
    d.C('HALL_ADC', 'GND', '10n', s)
    d.clamp('HALL_ADC', s)
    for src in ('BRAKE', 'IN1', 'IN2', 'IG1', 'IGA'):
        digital_in(d, src, src + '_SNS', s)


def mcu(d):
    s = 'mcu'
    conns = {k: v[0] for k, v in STM32.items()}
    conns.update({'VDD': '+3V3', 'VSS': 'GND', 'VBAT': '+3V3', 'VDDA': 'VDDA', 'VSSA': 'GND', 'VREF+': 'VDDA'})
    d.add('U', 'MCU_ST_STM32G4:STM32G474RETx', None, 'STM32G474RBT3', conns, s, mpn='STM32G474RBT3')
    for _ in range(4):
        d.C('+3V3', 'GND', '100n', s)
    d.C('+3V3', 'GND', '4u7', s)
    d.add('FB', 'Device:FerriteBead', 'Inductor_SMD:L_0805_2012Metric', '600R@100MHz', {1: '+3V3', 2: 'VDDA'}, s)
    d.C('VDDA', 'GND', '1u', s)
    d.C('VDDA', 'GND', '100n', s)
    d.add('Y', 'Device:Crystal_GND24', 'Crystal:Crystal_SMD_3225-4Pin_3.2x2.5mm', '8MHz',
          {1: 'HSE_IN', 3: 'HSE_OUT', 2: 'GND', 4: 'GND'}, s)
    d.C('HSE_IN', 'GND', '12p', s)
    d.C('HSE_OUT', 'GND', '12p', s)
    d.R('BOOT0', 'GND', '10k', s)
    d.C('NRST', 'GND', '100n', s)
    d.R('LED', 'LED_A', '1k', s)
    d.add('D', 'Device:LED', 'LED_SMD:LED_0603_1608Metric', 'red', {2: 'LED_A', 1: 'GND'}, s)
    d.add('J', 'Connector_Generic:Conn_01x05', HDR.format(5), 'SWD',
          {1: '+3V3', 2: 'SWCLK', 3: 'GND', 4: 'SWDIO', 5: 'NRST'}, s)
    d.add('J', 'Connector_Generic:Conn_01x04', HDR.format(4), 'Debug UART', {1: '+3V3', 2: 'GND', 3: 'DBG_TX', 4: 'DBG_RX'}, s)
    # plug-in ESP32-DevKitC V4 for Wi-Fi. The diode stops its USB port powering this board
    d.schottky('ESP_5V', '+5V', 'B540C', 'Diode_SMD:D_SMC', s)
    d.C('ESP_5V', 'GND', '22u', s, C1206)
    d.R('LOG_TX', 'ESP_RX', '1k', s)
    d.R('ESP_TX', 'LOG_RX', '1k', s)
    d.add('J', 'VCU:ESP32_DEVKITC_SOCKET', 'VCU:ESP32_DevKitC_Socket', 'ESP32-DevKitC V4',
          {'L19_5V': 'ESP_5V', 'L14_GND': 'GND', 'L7_IO32': 'ESP_RX', 'L8_IO33': 'ESP_TX'}, s)


def build(variant=PROJECT):
    d = Design()
    d.add('J', 'VCU:MCM_HEADER_108', 'VCU:Honda_MCM_Header_108', 'MCM header', {**{k: v[0] for k, v in HEADER.items()}, **{f'E{n}': f'E{n}' for n in range(1, 32)}}, 'harness')
    # left unfitted, for a future board: socket E pin for pin, and the inverter's switched 12 V and CAN
    d.add('J', 'Connector_Generic:Conn_02x16_Odd_Even', 'Connector_PinHeader_2.54mm:PinHeader_2x16_P2.54mm_Vertical', 'Socket E breakout',
          {**{n: f'E{n}' for n in range(1, 32)}, 32: 'GND'}, 'harness')
    d.add('J', 'Connector_Generic:Conn_01x04', HDR.format(4), 'Future board', {1: 'INV12', 2: 'GND', 3: 'PCAN_H', 4: 'PCAN_L'}, 'harness')
    for _ in range(7):
        d.add('H', 'Mechanical:MountingHole', 'VCU:MountingHole_4mm', 'M4', {}, 'harness')
    for f in (power, safety, drivers, can, inputs, mcu):
        f(d)
    return d
