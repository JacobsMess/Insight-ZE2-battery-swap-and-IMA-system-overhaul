"""Netlist of the Insight ZE2 VCU: parts, nets, STM32 pin map and header pin map.

Single source for the schematic, the board, the BOM and the pin-map table. Shared KiCad helpers come from
boards/mcm-replacement/generator. No high voltage enters this board."""
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]                       # boards/vcu
SHARED = ROOT.parent / 'mcm-replacement' / 'generator'
sys.path.append(str(SHARED))
import symlib  # noqa: E402

LIBS = [str(Path(__file__).resolve().parent / 'lib')]
NAME, VERSION, PROJECT = 'ZE2 VCU', '0.1', 'vcu'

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
    'PB5': ('MAINN_EN', None, 'main- coil, low side'),
    'PA4': ('KICK', None, 'watchdog kick; its rising edge also clocks the master-enable latch'),
    'PA5': ('MASTER_REQ', None, 'master-enable request (latch data)'),
    'PC9': ('INV_EN', None, 'inverter 12 V'), 'PC10': ('BMS_EN', None, 'Captur BMS 12 V'),
    'PC4': ('DCDC_REQ', None, 'DC-DC enable (IGCT)'),
    'PC11': ('RLY1_EN', None, 'Honda relay 1 (IGHLD)'), 'PC12': ('RLY2_EN', None, 'Honda relay 2 (IGHLD2, was the IPU fan feed)'),
    'PC6': ('PUMP_PWM', 'TIM3_CH1', 'coolant pump PWM'), 'PB3': ('LAMP_EN', None, 'fault lamp'),
    'PB9': ('BUZZ_EN', 'TIM17_CH1', 'buzzer'), 'PB7': ('LED', None, 'on-board LED'),
    'PD2': ('HOLD', None, 'supply self-hold'),
    'PC13': ('IG1_SNS', None, 'ignition IG1, high = on'), 'PA7': ('IGA_SNS', None, 'IGA, high = on'),
    'PB14': ('BRAKE_SNS', None, 'brake switch, high = 12 V present'),
    'PA6': ('ILK_SNS', None, 'interlock loop, high = closed'),
    'PA0': ('SAFE_SNS', None, 'crash switch and emergency stop, high = closed'),
    'PC5': ('COIL_SNS', r'ADC\d_IN', 'coil supply after the master switch'),
    'PC0': ('MAINP_I', r'ADC\d_IN', 'main+ coil current'), 'PC1': ('PRE_I', r'ADC\d_IN', 'precharge coil current'),
    'PC2': ('MAINN_I', r'ADC\d_IN', 'main- coil current'),
    'PB1': ('V12_SNS', r'ADC\d_IN', '12 V supply'), 'PB2': ('HALL_ADC', r'ADC\d_IN', 'DC-DC output current'),
    'PA1': ('TIN_ADC', r'ADC\d_IN', 'coolant inlet temperature'), 'PB0': ('TOUT_ADC', r'ADC\d_IN', 'coolant outlet temperature'),
    'PC3': ('TSP_ADC', r'ADC\d_IN', 'spare thermistor'),
    'PB10': ('LOG_TX', 'USART3_TX', 'logger UART out'), 'PB11': ('LOG_RX', 'USART3_RX', 'logger UART in'),
    'PA2': ('DBG_TX', 'USART2_TX', 'debug UART out'), 'PA3': ('DBG_RX', 'USART2_RX', 'debug UART in'),
    'PA13': ('SWDIO', 'SYS_JTMS-SWDIO', 'SWD'), 'PA14': ('SWCLK', 'SYS_JTCK-SWCLK', 'SWD'),
    'PB8': ('BOOT0', None, 'BOOT0'), 'PG10': ('NRST', None, 'reset'),
    'PF0': ('HSE_IN', 'RCC_OSC_IN', '8 MHz crystal'), 'PF1': ('HSE_OUT', 'RCC_OSC_OUT', '8 MHz crystal'),
}

# Header pin -> (net, description). Sockets B and C carry the new wiring on the donor loom's plugs. Each switched
# return (SAFE_RET, ILK_RET) has only ground or open neighbours, so a bridged pin can't fake a closed loop.
HEADER = {
    'A1': ('IGA', 'IGA wake'), 'A2': ('VBU', 'permanent 12 V'), 'A3': ('IG1', 'ignition'), 'A4': ('GND', 'power ground'),
    'A6': ('RLY2', 'relay 2 coil, low side'), 'A7': ('RLY1', 'relay 1 coil, low side'),
    'A8': ('IMA_H', 'IMA-CAN H'), 'A9': ('IMA_L', 'IMA-CAN L'), 'A28': ('PUMP', 'pump PWM, pulls low'),
    'A30': ('FCAN_H', 'F-CAN H'), 'A31': ('FCAN_L', 'F-CAN L'),
    'B1': ('ILK_OUT', 'interlock loop out'), 'B2': ('SAFE_OUT', '12 V to crash switch and emergency stop'),
    'B3': ('GND', 'ground'), 'B4': ('BMS12', 'Captur pin 1'), 'B5': ('GND', 'Captur pin 6'),
    'B7': ('MAINN_LS', 'main- coil return'), 'B9': ('GND', 'ground'), 'B10': ('GND', 'ground'), 'B11': ('GND', 'ground'),
    'B12': ('GND', 'ground'), 'B13': ('GND', 'ground'), 'B14': ('COIL12', 'Captur pin 7'),
    'B15': ('COIL12', 'main- coil supply'), 'B16': ('MAINP_LS', 'Captur pin 4'),
    'B17': ('ILK_RET', 'interlock loop return'), 'B18': ('GND', 'ground'),
    'B19': ('SAFE_RET', 'return from crash switch and emergency stop'), 'B20': ('GND', 'ground'),
    'B21': ('PCAN_H', 'Captur pin 5'), 'B22': ('PCAN_L', 'Captur pin 10'), 'B23': ('GND', 'ground'),
    'B24': ('PRE_LS', 'Captur pin 3'),
    'C1': ('INV12', 'inverter board 12 V'), 'C2': ('DCDC_EN', 'Yaris DC-DC enable (IGCT)'),
    'C3': ('PCAN_H', 'inverter CAN H'), 'C4': ('PCAN_L', 'inverter CAN L'), 'C5': ('GND', 'ground'),
    'C6': ('LAMP', 'fault lamp, low side'), 'C7': ('BUZZ', 'buzzer, low side'), 'C8': ('GND', 'inverter ground'),
    'C9': ('GND', 'ground'), 'C10': ('GND', 'ground'), 'C11': ('GND', 'ground'), 'C12': ('GND', 'ground'),
    'C13': ('BRAKE', 'brake switch, 12 V when pressed'), 'C14': ('DRV12', '12 V for lamp and buzzer'), 'C15': ('GND', 'ground'),
    'C16': ('T_IN', 'coolant inlet NTC'), 'C17': ('T_OUT', 'coolant outlet NTC'), 'C18': ('T_SP', 'spare NTC'),
    'C19': ('GND', 'sensor ground'), 'C20': ('HALL', 'DC-DC current sensor signal'), 'C21': ('+5V_SENS', 'DC-DC current sensor 5 V'),
    'C22': ('GND', 'ground'),
}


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


def power(d):
    s = 'power'
    d.add('F', 'Device:Polyfuse', 'Fuse:Fuse_2920_7451Metric', 'PTC 3A hold', {1: 'VBU', 2: 'VBU_F'}, s)
    d.schottky('V12', 'VBU_F', 'B540C', 'Diode_SMD:D_SMC', s)
    d.tvs('V12', 'GND', 'SMBJ24A', s)
    d.add('C', 'Device:C_Polarized', 'Capacitor_SMD:CP_Elec_6.3x7.7', '47u 35V', {1: 'V12', 2: 'GND'}, s)
    d.C('V12', 'GND', '10u 50V', s, C1206)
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
    d.R('BUCK_RT', 'GND', '243k', s)
    d.R('BUCK_COMP', 'BUCK_CC', '13k7', s)
    d.C('BUCK_CC', 'GND', '4n7', s)
    d.C('BUCK_COMP', 'GND', '47p', s)
    d.C('BUCK_BOOT', 'BUCK_SW', '100n', s)
    d.schottky('BUCK_SW', 'GND', 'B360A', 'Diode_SMD:D_SMA', s)
    d.add('L', 'Device:L', 'Inductor_SMD:L_Bourns_SRR1260', '22u', {1: 'BUCK_SW', 2: '+5V'}, s)
    d.R('+5V', 'BUCK_FB', '53k6', s)
    d.R('BUCK_FB', 'GND', '10k2', s)
    d.C('+5V', 'GND', '22u', s, C1206)
    d.C('+5V', 'GND', '22u', s, C1206)
    d.add('U', 'Regulator_Linear:AMS1117-3.3', None, 'AMS1117-3.3', {'VI': '+5V', 'VO': '+3V3', 'GND': 'GND'}, s)
    d.C('+5V', 'GND', '10u', s, C1206)
    d.C('+3V3', 'GND', '22u', s, C1206)
    d.C('+3V3', 'GND', '100n', s)
    d.add('FB', 'Device:FerriteBead', 'Inductor_SMD:L_0805_2012Metric', '600R@100MHz', {1: '+5V', 2: '+5V_SENS'}, s)
    d.C('+5V_SENS', 'GND', '10u', s, C1206)
    analog_12v(d, 'V12', 'V12_SNS', s)
    digital_in(d, 'IG1', 'IG1_SNS', s)
    digital_in(d, 'IGA', 'IGA_SNS', s)
    for net in ('V12', 'GND', '+5V', '+3V3', '+5V_SENS', 'SAFE_RET', 'VDDA', 'COIL12'):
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
    d.add('U', 'VCU:TPS3431', None, 'TPS3431-Q1', {1: '+3V3', 2: 'WD_CWD', 3: '+3V3', 4: 'GND', 5: '+3V3', 6: 'KICK',
                                                 7: 'WD_OK', 9: 'GND'}, s, mpn='TPS3431SQDRBRQ1')
    d.R('WD_CWD', '+3V3', '10k', s)                   # 200 ms (170-230)
    d.C('+3V3', 'GND', '100n', s)
    d.R('WD_OK', '+3V3', '100k', s)                   # with 100n: 10 ms power-on clear
    d.C('WD_OK', 'GND', '100n', s)
    d.add('U', '74xGxx:74LVC1G17', 'Package_TO_SOT_SMD:SOT-353_SC-70-5', '74LVC1G17',
          {2: 'WD_OK', 3: 'GND', 4: 'LATCH_CLR', 5: '+3V3'}, s)
    d.C('+3V3', 'GND', '100n', s)
    d.add('U', 'VCU:74LVC1G74', None, '74LVC1G74', {1: 'KICK', 2: 'MASTER_REQ', 4: 'GND', 5: 'MASTER_EN', 6: 'LATCH_CLR',
                                                  7: '+3V3', 8: '+3V3'}, s)
    d.C('+3V3', 'GND', '100n', s)
    d.R('KICK', 'GND', '100k', s)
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
    chan = [('MAINP_EN', 'MAINP_D'), ('PRE_EN', 'PRE_D'), ('MAINN_EN', 'MAINN_D'), ('RLY1_EN', 'RLY1_D'),
            ('RLY2_EN', 'RLY2_D'), ('PUMP_PWM', 'PUMP_D'), ('LAMP_EN', 'LAMP_D'), ('BUZZ_EN', 'BUZZ_D')]
    conns = {'1OE': 'GND', '2OE': 'GND', 'VCC': '+5V', 'GND': 'GND'}
    for (i, o), n in zip(chan, ('1A0 1A1 1A2 1A3 2A0 2A1 2A2 2A3').split()):
        conns[n], conns[n.replace('A', 'Y')] = i, o
    d.add('U', '74xx:74HCT244', 'Package_SO:SOIC-20W_7.5x12.8mm_P1.27mm', '74HCT244', conns, s, mpn='SN74HCT244DWR')
    d.C('+5V', 'GND', '100n', s)
    for i, _ in chan:
        d.R(i, 'GND', '100k', s)
    for name in ('MAINP', 'PRE', 'MAINN'):            # contactor coils: clamp and 0.47 ohm current sense
        d.R(name + '_D', name + '_G', '100R', s)
        d.R(name + '_G', 'GND', '100k', s)
        d.add('Q', 'Device:Q_NMOS_GDS', 'Package_TO_SOT_SMD:TO-252-2', 'NCE6020AK',
              {'G': name + '_G', 'D': name + '_LS', 'S': name + '_S'}, s)
        d.tvs(name + '_LS', 'GND', 'SMBJ33A', s)
        d.R(name + '_S', 'GND', '0R47', s, 'Resistor_SMD:R_2512_6332Metric')
        d.R(name + '_S', name + '_I', '1k', s)
        d.C(name + '_I', 'GND', '100n', s)
        d.clamp(name + '_I', s)
    for name in ('RLY1', 'RLY2'):
        d.R(name + '_D', name + '_G', '100R', s)
        d.R(name + '_G', 'GND', '100k', s)
        d.add('Q', 'Device:Q_NMOS_GDS', 'Package_TO_SOT_SMD:TO-252-2', 'NCE6020AK',
              {'G': name + '_G', 'D': name, 'S': 'GND'}, s)
        d.tvs(name, 'GND', 'SMBJ33A', s)
    for name in ('PUMP', 'LAMP', 'BUZZ'):
        d.R(name + '_D', name + '_G', '100R', s)
        d.R(name + '_G', 'GND', '100k', s)
        d.add('Q', 'Transistor_FET:2N7002', None, '2N7002', {'G': name + '_G', 'S': 'GND', 'D': name}, s)
    d.add('F', 'Device:Polyfuse', 'Fuse:Fuse_1812_4532Metric', '2A PTC', {1: 'V12', 2: 'DRV12'}, s)
    for en, out in (('INV_EN', 'INV12'), ('BMS_EN', 'BMS12'), ('DCDC_REQ', 'DCDC_EN')):
        d.R(en, en + '_IN', '4k7', s)
        d.R(en + '_IN', 'GND', '100k', s)
        d.add('U', 'Power_Management:BTS5090-1EJA', None, 'BTS5090-1EJA',
              {'IN': en + '_IN', 'VS': 'V12', 'OUT': out, 'GND': 'GND', 'DEN': 'GND', 'IS': en + '_IS'}, s)
        d.R(en + '_IS', 'GND', '1k2', s)
        d.C(out, 'GND', '10n 50V', s)
        d.C('V12', 'GND', '100n 50V', s)


def can(d):
    s = 'can'
    for bus, label, term in (('IMA', 'IMA-CAN', True), ('FCAN', 'F-CAN', False), ('PCAN', 'private CAN', True)):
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
        d.add('JP', f'Jumper:SolderJumper_2_{"Bridged" if term else "Open"}', JP_SHUT if term else JP_OPEN,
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
    digital_in(d, 'BRAKE', 'BRAKE_SNS', s)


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
    d.add('J', 'Connector_Generic:Conn_01x04', HDR.format(4), 'ESP32 logger', {1: '+5V', 2: 'GND', 3: 'LOG_TX', 4: 'LOG_RX'}, s)


def build(variant=PROJECT):
    d = Design()
    d.add('J', 'VCU:MCM_HEADER_108', 'VCU:Honda_MCM_Header_108', 'MCM header', {k: v[0] for k, v in HEADER.items()}, 'harness')
    for _ in range(7):
        d.add('H', 'Mechanical:MountingHole', 'VCU:MountingHole_4mm', 'M4', {}, 'harness')
    for f in (power, safety, drivers, can, inputs, mcu):
        f(d)
    return d
