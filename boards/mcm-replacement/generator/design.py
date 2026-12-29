"""Single source of truth for the ZE2 MCM replacement board.

build(variant) returns a Design with parts (symbol, footprint, value, MPN,
sheet, pin->net) for variant 'socket' (v0.3 target: STM32G474 VCU + OI mini mainboard on two
1x20 headers), 'stm32' or 'esp32' (OI circuit built in, v0.2 line). The schematic
and the PCB are generated from this, so they cannot drift apart.

v0.3: BENCH holds the answers from the donor-IPU bench tests
(docs/bench-tests-v0.3.md). Each None keeps the solder-jumper option for that
unknown; setting it removes the jumper and the unused circuit.
"""
from collections import defaultdict
import symlib

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]   # boards/mcm-replacement
ESP_LIB = str(ROOT / 'esp32' / 'lib')        # project copy of the Espressif ESP32-C6 symbol (KiCad 7 format)
OI_LIB = str(Path(__file__).resolve().parent / 'lib')   # TDA2822 / RT8259 symbols for the OI circuit
LIBS = [ESP_LIB, OI_LIB]

FP = dict(
    R='Resistor_SMD:R_0603_1608Metric', C='Capacitor_SMD:C_0603_1608Metric',
    C1206='Capacitor_SMD:C_1206_3216Metric',
    CPE='Capacitor_SMD:CP_Elec_6.3x7.7', SOT23='Package_TO_SOT_SMD:SOT-23',
    SOD323='Diode_SMD:D_SOD-323', SOD123='Diode_SMD:D_SOD-123', SMA='Diode_SMD:D_SMA',
    SMB='Diode_SMD:D_SMB', SMC='Diode_SMD:D_SMC', FUSE='Fuse:Fuse_2920_7451Metric',
    FB='Inductor_SMD:L_0805_2012Metric', L22='Inductor_SMD:L_Bourns_SRR1260',
    LED='LED_SMD:LED_0603_1608Metric', XTAL='Crystal:Crystal_SMD_3225-4Pin_3.2x2.5mm',
    JP2B='Jumper:SolderJumper-2_P1.3mm_Bridged_RoundedPad1.0x1.5mm', JP2O='Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm',
    JP3='Jumper:SolderJumper-3_P1.3mm_Bridged12_RoundedPad1.0x1.5mm', SW='Button_Switch_SMD:SW_SPST_TL3342',
    MH='MountingHole:MountingHole_3.2mm_M3', SOIC20W='Package_SO:SOIC-20W_7.5x12.8mm_P1.27mm',
    H4='Connector_PinHeader_2.54mm:PinHeader_1x04_P2.54mm_Vertical',
    H5='Connector_PinHeader_2.54mm:PinHeader_1x05_P2.54mm_Vertical',
    USBC='Connector_USB:USB_C_Receptacle_HRO_TYPE-C-31-M-12',
    ESP='Espressif:ESP32-C6-WROOM-1U',
    RN4='Resistor_SMD:R_Array_Convex_4x0603', L0805='Inductor_SMD:L_0805_2012Metric',
    L4R7='Inductor_SMD:L_Taiyo-Yuden_NR-40xx', TANT_B='Capacitor_Tantalum_SMD:CP_EIA-3528-21_Kemet-B',
    SOIC8='Package_SO:SOIC-8_3.9x4.9mm_P1.27mm', SOIC14='Package_SO:SOIC-14_3.9x8.7mm_P1.27mm',
    SOT363='Package_TO_SOT_SMD:SOT-363_SC-70-6', SOT23_6='Package_TO_SOT_SMD:SOT-23-6',
    SOT23_3='Package_TO_SOT_SMD:SOT-23', LQFP64='Package_QFP:LQFP-64_10x10mm_P0.5mm',
    HDR20='Connector_PinSocket_2.54mm:PinSocket_1x20_P2.54mm_Vertical',
)

# Bench-test answers (docs/bench-tests-v0.3.md). None = unknown: keep the jumper option.
BENCH = dict(
    gate=None,          # T1: 'pp' (MPI gate inputs are logic/opto driven high) or 'oc' (open-collector to a pull-up)
    gate_pu=None,       # T1: '5V' or '12V' pull-up rail, only if gate == 'oc'
    ima_term=None,      # T2: True if the MCM end of IMA-CAN must carry 120R (harness reads ~120R with MCM unplugged)
    fcan_term=None,     # T2: True if the MCM terminated F-CAN (expected False: mid-bus node)
    scimd_pu=None,      # T3: True if SCIMD needs our 1k pull-up to 12 V (DC-DC input is open-collector-driven)
    ipua_pu=None,       # T4: True if IPUA is open-collector at the MPI and needs our 4k7 pull-up to 5 V
    resolver=None,      # T5: {'S1': 'MINI_ENCA', 'S2': 'MINI_ENCB', 'S3': 'RES_BIAS', 'S4': 'RES_BIAS'} once paired
)

# OI mini mainboard headers JP1/JP2 (socket variant), from the v0.1 socketed board
MINI_JP1 = {1: 'PCAN_H', 2: 'PCAN_L', 3: 'MINI_RX', 4: 'MINI_TX', 5: None, 6: 'G_UH', 7: 'G_UL',
            8: 'G_VH', 9: 'G_VL', 10: 'G_WH', 11: 'G_WL', 12: 'RES_R2', 13: 'RES_R1',
            14: 'MINI_ENCA', 15: 'MINI_ENCB', 16: 'RES_BIAS', 17: 'MINI_TMPHS', 18: 'MINI_UDC',
            19: 'IUPH', 20: 'IVPH'}
MINI_JP2 = {1: 'GND', 2: 'MINI12', 3: 'MINI_VCC', 9: 'MINI_EMCY', 13: 'GND', 14: 'MINI_MTEMP',
            17: 'MINI_ERR_RAW'}

# MCM harness connectors: KiCad placeholder footprints (2.54 mm 2-row) until the
# real Honda headers are measured. MCM pin numbers map 1:1 to placeholder pads.
CONN = {
    'A': (31, 'Connector_Generic:Conn_02x16_Odd_Even', 'Connector_PinHeader_2.54mm:PinHeader_2x16_P2.54mm_Vertical', 'MCM conn A (31P GRY) placeholder'),
    'B': (24, 'Connector_Generic:Conn_02x12_Odd_Even', 'Connector_PinHeader_2.54mm:PinHeader_2x12_P2.54mm_Vertical', 'MCM conn B (24P WHT) placeholder'),
    'C': (22, 'Connector_Generic:Conn_02x11_Odd_Even', 'Connector_PinHeader_2.54mm:PinHeader_2x11_P2.54mm_Vertical', 'MCM conn C (22P BLK) placeholder'),
    'E': (31, 'Connector_Generic:Conn_02x16_Odd_Even', 'Connector_PinHeader_2.54mm:PinHeader_2x16_P2.54mm_Vertical', 'MCM conn E (31P WHT) placeholder'),
}

# MCM pin -> (OEM signal, board net, role). From the 2010-11 ZE2 ETM pin tables.
MCM_PINS = {
    'A': {1: ('IGA', 'IGA', 'Wake/hold-on input'), 2: ('VBU', 'VBU', 'Permanent 12 V supply in'),
          3: ('IG1', 'IG1', 'Key-on input / wake'), 4: ('PG1', 'GND', 'Power ground'),
          6: ('IGHLD2', 'IGHLD2', 'Relay 2 drive (low-side), feeds IPU fan/pump'),
          7: ('IGHLD', 'IGHLD', 'Relay 1 drive (low-side)'),
          8: ('IMACANH', 'IMA_H', 'IMA-CAN high'), 9: ('IMACANL', 'IMA_L', 'IMA-CAN low'),
          25: ('SCIDM', 'SCIDM', 'DC-DC serial in (12 V level)'),
          26: ('SCIMD', 'SCIMD', 'DC-DC serial out (12 V level)'),
          28: ('FANCTL', 'FANCTL', 'Fan PWM (pull-low), reused for pump PWM'),
          30: ('CANH', 'FCAN_H', 'F-CAN high'), 31: ('CANL', 'FCAN_L', 'F-CAN low')},
    'B': {1: ('R1', 'RES_R1', 'Resolver excitation +'), 2: ('R2', 'RES_R2', 'Resolver excitation -'),
          5: ('ISOC', 'ISOC', 'Battery current sensor (normal range)'),
          6: ('PRE', 'PRE_OUT', 'Precharge (bypass) contactor drive, high-side'),
          7: ('NFAN', None, 'IPU fan signal (~5 V key-on) - left open, verify'),
          8: ('S1', 'RES_S1', 'Resolver winding'), 9: ('S3', 'RES_S3', 'Resolver winding'),
          10: ('SGISOC', 'GND', 'Current sensor ground'), 12: ('ISOCF', None, 'Battery current sensor fine range: unused (v0.3)'),
          13: ('TBATT2', None, 'Unused (NiMH pack temperature)'),
          14: ('CNT', 'CNT_OUT', 'Main contactor drive, high-side'),
          15: ('CNTPG', 'GND', 'Contactor power ground'),
          17: ('S2', 'RES_S2', 'Resolver winding'), 18: ('S4', 'RES_S4', 'Resolver winding'),
          19: ('SGTB', 'GND', 'Temperature sensor ground'),
          20: ('TBATT1', 'TB1', 'Motor casing NTC (v0.3)'),
          21: ('TBATT3', None, 'Unused (NiMH pack temperature)'),
          24: ('VCCISOC', 'VSENS_ISOC', 'Current sensor 5 V supply')},
    'C': {1: ('VCCIU', 'VSENS_U', 'U-phase sensor 5 V'), 2: ('IUPH', 'IUPH', 'U-phase current'),
          3: ('SGIU', 'GND', 'U-phase sensor ground'), 6: ('WH', 'MPI_WH', 'W high gate'),
          7: ('VH', 'MPI_VH', 'V high gate'), 8: ('VCCIV', 'VSENS_V', 'V-phase sensor 5 V'),
          9: ('IVPH', 'IVPH', 'V-phase current'), 11: ('SGIV', 'GND', 'V-phase sensor ground'),
          14: ('WL', 'MPI_WL', 'W low gate'), 15: ('UL', 'MPI_UL', 'U low gate'),
          16: ('VCCIW', 'VSENS_W', 'W-phase sensor 5 V'), 17: ('IWPH', 'IWPH', 'W-phase current'),
          19: ('SGIW', 'GND', 'W-phase sensor ground'), 20: ('IPUA', 'IPUA', 'MPI serial (temperature, maybe DC-link V)'),
          21: ('VL', 'MPI_VL', 'V low gate'), 22: ('UH', 'MPI_UH', 'U high gate')},
    'E': {22: ('VHB0', 'GND', 'Repurposed: Captur BMS ground'),
          10: ('VHB1', 'BMS12', 'Repurposed: Captur BMS 12 V (switched)'),
          11: ('VHB2', 'PCAN_H', 'Repurposed: private CAN H (Captur BMS)'),
          1: ('VHB3', 'PCAN_L', 'Repurposed: private CAN L (Captur BMS)'),
          2: ('VHB4', 'SPIO1', 'Repurposed: spare digital I/O 1'),
          18: ('VHB5', 'SPIO2', 'Repurposed: spare digital I/O 2'),
          19: ('VHB6', 'SPAI', 'Repurposed: spare 0-15 V analogue in'),
          8: ('VHB7', None, 'Unused tap wire'), 9: ('VHB8', None, 'Unused tap wire')},
}

# OpenInverter mini mainboard, integrated (circuit imported from upstream by import_oi_mini.py).
# Upstream net -> board net for the signals that used to cross the JP1/JP2 headers. Every
# other upstream net is kept private to the OI circuit as OI_<name>.
OI_EXT = {
    'GND': 'GND', '+12V': 'MINI12', 'VCC': 'MINI_VCC', 'VCCIO': 'OI_3V3',
    'CANH': 'PCAN_H', 'CANL': 'PCAN_L',
    'PB11/USART3_RX': 'MINI_RX', 'PB10/USART3_TX': 'MINI_TX',
    'PA8/TIM1_CH1': 'G_UH', 'TIM1_CH1N': 'G_UL', 'PA9/TIM1_CH2': 'G_VH', 'TIM1_CH2N': 'G_VL',
    'PA10/TIM1_CH3': 'G_WH', 'TIM1_CH3N': 'G_WL',
    'R1': 'RES_R1', 'R2': 'RES_R2', 'ENC_A/S2': 'MINI_ENCA', 'ENC_B/S3': 'MINI_ENCB', 'RES_BIAS': 'RES_BIAS',
    'I_L1': 'IUPH', 'I_L2': 'IVPH',            # phase sensors straight in: the OI divides by 0.67 itself
    'TMPHS': 'MINI_TMPHS', 'UDC': 'MINI_UDC',
    'PC2/ADC12': 'MINI_MTEMP',                 # motor-temp ADC node, fed from the controller DAC
    'SIG_EMCYSTOP': 'MINI_EMCY', 'OUT_ERR': 'MINI_ERR_RAW',
}
OI_SIGNAL = {v: k for k, v in OI_EXT.items() if v not in ('GND',)}   # board net -> OI signal name


def oi_net(n):
    return OI_EXT.get(n) or 'OI_' + n.split('/')[0].replace('$', '')


# Controller signal -> STM32G474RBT3 pin (validated against ST open pin data)
STM32_MAP = {
    'PA11': 'IMA_RXD', 'PA12': 'IMA_TXD',          # FDCAN1
    'PB12': 'FCAN_RXD', 'PB13': 'FCAN_TXD',        # FDCAN2
    'PA8': 'PCAN_RXD', 'PA15': 'PCAN_TXD',         # FDCAN3
    'PA4': 'DAC_UDC', 'PA5': 'DAC_TMPHS', 'PA6': 'DAC_MTEMP',   # DAC1_OUT1/2, DAC2_OUT1
    'PC0': 'IW_ADC', 'PC1': 'ISOC_ADC', 'PC3': 'TB1_ADC',
    'PB1': 'V12_SNS', 'PB2': 'SPAI_ADC',
    'PA0': 'IPUA_IN',                              # TIM2_CH1 capture
    'PA2': 'DBG_TX', 'PA3': 'DBG_RX',              # USART2
    'PB10': 'SCI_TX', 'PB11': 'SCI_RX',            # USART3
    'PC6': 'FAN_PWM',                              # TIM3_CH1
    'PC7': 'CNT_EN', 'PC8': 'PRE_EN', 'PC9': 'MINI_PWR_EN', 'PC10': 'BMS_PWR_EN',
    'PC11': 'IGHLD_EN', 'PC12': 'IGHLD2_EN', 'PD2': 'HOLD', 'PB5': 'GATE_EN',
    'PB6': 'EMCY_EN', 'PB7': 'LED_DRV', 'PB14': 'SPIO1_MCU', 'PB15': 'SPIO2_MCU',
    'PC13': 'IG1_SNS', 'PA7': 'IGA_SNS', 'PB3': 'MINI_ERR',
    'PA13': 'SWDIO', 'PA14': 'SWCLK', 'PB8': 'BOOT0', 'PG10': 'NRST',
    'PF0': 'HSE_IN', 'PF1': 'HSE_OUT',
}

ESP_MAP = {  # ESP32-C6 GPIO -> net
    'GPIO0': 'SCI_TX', 'GPIO1': 'SCI_RX', 'GPIO2': 'SPI_MISO', 'GPIO3': 'IPUA_IN',
    'GPIO6': 'SPI_SCK', 'GPIO7': 'SPI_MOSI', 'GPIO8': 'STRAP8', 'GPIO9': 'BOOT_BTN',
    'GPIO10': 'MCP_CS', 'GPIO11': 'MCP_INT', 'GPIO12': 'USB_DN', 'GPIO13': 'USB_DP',
    'GPIO16': 'FAN_PWM', 'GPIO17': 'HOLD', 'GPIO18': 'I2C_SCL', 'GPIO19': 'I2C_SDA',
    'GPIO20': 'FCAN_TXD', 'GPIO21': 'FCAN_RXD', 'GPIO22': 'IMA_TXD', 'GPIO23': 'IMA_RXD',
}
TCA_MAP = {'P00': 'CNT_EN', 'P01': 'PRE_EN', 'P02': 'MINI_PWR_EN', 'P03': 'BMS_PWR_EN',
           'P04': 'IGHLD_EN', 'P05': 'IGHLD2_EN', 'P06': 'GATE_EN', 'P07': 'EMCY_EN',
           'P10': 'LED_SINK', 'P11': 'SPIO1_MCU', 'P12': 'SPIO2_MCU', 'P13': 'IG1_SNS',
           'P14': 'IGA_SNS', 'P15': 'MINI_ERR'}
ADS_MAP = {'CH0': 'IW_ADC', 'CH1': 'ISOC_ADC', 'CH2': None, 'CH3': 'TB1_ADC',
           'CH4': None, 'CH5': None, 'CH6': 'V12_SNS', 'CH7': 'SPAI_ADC'}


class Design:
    def __init__(self, variant):
        self.variant = variant
        self.parts = []
        self.count = defaultdict(int)

    def add(self, prefix, lib, fp, value, conns, sheet, mpn='', dnp=False, note=''):
        """conns: {pin number or pin name: net}. Names resolve to every pin of that name."""
        sym = symlib.get(lib, LIBS)
        pins = symlib.pins(sym)
        bynum = {p['num']: p for p in pins}
        pinnet = {}
        for k, net in conns.items():
            k = str(k)
            if k in bynum:
                pinnet[k] = net
            else:
                hits = [p['num'] for p in pins if p['name'] == k]
                if not hits:
                    hits = [p['num'] for p in pins if k in p['name'].split('/')]
                if not hits:
                    raise KeyError(f'{lib}: no pin {k}')
                for h in hits:
                    pinnet[h] = net
        self.count[prefix] += 1
        ref = f'{prefix}{self.count[prefix]}'
        self.parts.append(dict(ref=ref, lib=lib, fp=fp or symlib.prop(sym, 'Footprint'), value=value,
                               mpn=mpn, sheet=sheet, pins=pinnet, dnp=dnp, note=note))
        return ref

    # shorthands
    def R(self, a, b, val, sheet, dnp=False, fp=None):
        return self.add('R', 'Device:R', fp or FP['R'], val, {1: a, 2: b}, sheet, dnp=dnp)

    def C(self, a, b, val, sheet, fp=None, mpn=''):
        return self.add('C', 'Device:C', fp or FP['C'], val, {1: a, 2: b}, sheet, mpn=mpn)

    def nets(self):
        n = defaultdict(list)
        for p in self.parts:
            for pin, net in p['pins'].items():
                if net:
                    n[net].append((p['ref'], pin))
        return n


def power(d):
    s = 'power'
    d.add('F', 'Device:Polyfuse', FP['FUSE'], 'PTC 3A hold', {1: 'VBU', 2: 'VBU_F'}, s, mpn='Littelfuse 2920L300/33MR')
    d.add('D', 'Device:D_Schottky', FP['SMC'], 'B540C', {2: 'VBU_F', 1: 'V12'}, s, mpn='B540C-13-F')
    d.add('D', 'Device:D_TVS', FP['SMB'], 'SMBJ24A', {1: 'V12', 2: 'GND'}, s, mpn='SMBJ24A')  # pad 1 = cathode
    d.add('C', 'Device:C_Polarized', FP['CPE'], '47u 35V', {1: 'V12', 2: 'GND'}, s)
    d.C('V12', 'GND', '10u 50V', s, FP['C1206'])
    d.C('V12', 'GND', '100n 50V', s)
    # wake: IG1 / IGA diode-OR, plus HOLD from the controller
    d.add('D', 'Diode:BAT54C', FP['SOT23'], 'BAT54C', {1: 'IG1', 2: 'IGA', 3: 'WAKE'}, s)
    d.R('WAKE', 'BUCK_EN', '100k', s)
    d.R('BUCK_EN', 'GND', '22k', s)
    d.add('D', 'Device:D_Schottky', FP['SOD323'], 'BAT54WS', {2: 'HOLD', 1: 'BUCK_EN'}, s)
    # 5 V buck, TPS54360 (60 V in), ~400 kHz
    d.add('U', 'Regulator_Switching:TPS54360DDA', None, 'TPS54360DDA',
          {'VIN': 'V12', 'EN': 'BUCK_EN', 'RT/CLK': 'BUCK_RT', 'FB': 'BUCK_FB', 'COMP': 'BUCK_COMP',
           'BOOT': 'BUCK_BOOT', 'SW': 'BUCK_SW', 'GND': 'GND', 'GNDPAD': 'GND'}, s, mpn='TPS54360DDAR')
    d.C('V12', 'GND', '4u7 50V', s, FP['C1206'])
    d.C('V12', 'GND', '4u7 50V', s, FP['C1206'])
    d.R('BUCK_RT', 'GND', '243k', s)
    d.R('BUCK_COMP', 'BUCK_CC', '13k7', s)
    d.C('BUCK_CC', 'GND', '4n7', s)
    d.C('BUCK_COMP', 'GND', '47p', s)
    d.C('BUCK_BOOT', 'BUCK_SW', '100n', s)
    d.add('D', 'Device:D_Schottky', FP['SMA'], 'B360A', {1: 'BUCK_SW', 2: 'GND'}, s, mpn='B360A-13-F')
    d.add('L', 'Device:L', FP['L22'], '22u', {1: 'BUCK_SW', 2: '+5V'}, s, mpn='Bourns SRR1260-220M')
    d.R('+5V', 'BUCK_FB', '53k6', s)
    d.R('BUCK_FB', 'GND', '10k2', s)
    d.C('+5V', 'GND', '22u', s, FP['C1206'])
    d.C('+5V', 'GND', '22u', s, FP['C1206'])
    d.add('U', 'Regulator_Linear:AMS1117-3.3', None, 'AMS1117-3.3', {'VI': '+5V', 'VO': '+3V3', 'GND': 'GND'}, s)
    d.C('+5V', 'GND', '10u', s, FP['C1206'])
    d.C('+3V3', 'GND', '22u', s, FP['C1206'])
    d.C('+3V3', 'GND', '100n', s)
    d.add('FB', 'Device:FerriteBead', FP['FB'], '600R@100MHz', {1: '+5V', 2: '+5V_SENS'}, s)
    d.C('+5V_SENS', 'GND', '10u', s, FP['C1206'])
    for net in ('VSENS_U', 'VSENS_V', 'VSENS_W', 'VSENS_ISOC'):
        d.R('+5V_SENS', net, '10R', s)
        d.C(net, 'GND', '100n', s)
    # supply / wake sensing
    for src, dst in (('V12', 'V12_SNS'), ('IG1', 'IG1_SNS'), ('IGA', 'IGA_SNS')):
        d.R(src, dst, '47k', s)
        d.R(dst, 'GND', '10k', s)
        d.C(dst, 'GND', '100n', s)
    for i in range(4):
        d.add('H', 'Mechanical:MountingHole', FP['MH'], 'M3 (placeholder)', {}, s)
    for net in ('V12', 'GND', '+5V', '+3V3', '+5V_SENS'):
        d.add('#FLG', 'power:PWR_FLAG', None, 'PWR_FLAG', {1: net}, s)


def drivers(d):
    s = 'drivers'
    for en, out in (('CNT_EN', 'CNT_OUT'), ('PRE_EN', 'PRE_OUT'), ('MINI_PWR_EN', 'MINI12'),
                    ('BMS_PWR_EN', 'BMS12')):
        d.R(en, en + '_HS', '4k7', s)
        d.add('U', 'Power_Management:BTS5090-1EJA', None, 'BTS5090-1EJA',
              {'IN': en + '_HS', 'VS': 'V12', 'OUT': out, 'GND': 'GND', 'DEN': 'GND',
               'IS': en + '_IS', 'NC': None}, s, mpn='BTS5090-1EJA')
        d.R(en + '_IS', 'GND', '1k2', s)
        d.C(out, 'GND', '10n 50V', s)
    # low-side: relay holds and fan/pump PWM, plus the DC-DC serial TX
    for en, out, clamp in (('IGHLD_EN', 'IGHLD', True), ('IGHLD2_EN', 'IGHLD2', True),
                           ('FAN_PWM', 'FANCTL', False), ('SCI_TX', 'SCIMD', False)):
        d.R(en, en + '_G', '100R', s)
        d.R(en + '_G', 'GND', '100k', s)
        d.add('Q', 'Transistor_FET:2N7002', None, '2N7002', {'G': en + '_G', 'S': 'GND', 'D': out}, s)
        if clamp:
            d.add('D', 'Device:D', FP['SOD123'], '1N4148W', {2: out, 1: 'V12'}, s)  # flyback; coil <115 mA (2N7002)
    if BENCH['scimd_pu'] is None:
        d.add('JP', 'Jumper:SolderJumper_2_Bridged', FP['JP2B'], 'SCIMD pull-up', {1: 'SCIMD', 2: 'SCIMD_PU'}, s)
        d.R('SCIMD_PU', 'V12', '1k', s)
    elif BENCH['scimd_pu']:
        d.R('SCIMD', 'V12', '1k', s)
    # DC-DC serial RX and IPUA: NPN level shift (inverting; UART RX inverted in firmware)
    for src, dst in (('SCIDM', 'SCI_RX'), ('IPUA', 'IPUA_IN')):
        d.R(src, src + '_B', '22k', s)
        d.R(src + '_B', 'GND', '47k', s)
        d.add('Q', 'Transistor_BJT:MMBT3904', None, 'MMBT3904', {'B': src + '_B', 'E': 'GND', 'C': dst}, s)
        d.R(dst, '+3V3', '10k', s)
    if BENCH['ipua_pu'] is None:
        d.add('JP', 'Jumper:SolderJumper_2_Open', FP['JP2O'], 'IPUA pull-up', {1: 'IPUA', 2: 'IPUA_PU'}, s)
        d.R('IPUA_PU', '+5V', '4k7', s)
    elif BENCH['ipua_pu']:
        d.R('IPUA', '+5V', '4k7', s)
    # spare I/O on old tap wires
    for wire, mcu in (('SPIO1', 'SPIO1_MCU'), ('SPIO2', 'SPIO2_MCU')):
        d.R(wire, mcu, '1k', s)
        d.add('D', 'Diode:BAT54S', None, 'BAT54S', {'A': 'GND', 'K': '+3V3', 'COM': mcu}, s)
    d.R('SPAI', 'SPAI_ADC', '47k', s)
    d.R('SPAI_ADC', 'GND', '10k', s)
    d.C('SPAI_ADC', 'GND', '100n', s)
    for tb in ('TB1',):
        d.R(tb, tb + '_ADC', '1k', s)
        d.R(tb + '_ADC', '+3V3', '10k', s)
        d.C(tb + '_ADC', 'GND', '100n', s)
    for src in ('ISOC',):
        d.R(src, src + '_ADC', '10k', s)
        d.R(src + '_ADC', 'GND', '20k', s)
        d.C(src + '_ADC', 'GND', '10n', s)


def can(d):
    s = 'can'
    for bus, term, label, known in (('IMA', True, 'IMA-CAN', BENCH['ima_term']),
                                    ('FCAN', False, 'F-CAN', BENCH['fcan_term']),
                                    ('PCAN', True, 'Private CAN', True)):
        d.add('U', 'Interface_CAN_LIN:TJA1051T-3', None, 'TJA1051T/3',
              {'TXD': bus + '_TXD', 'RXD': bus + '_RXD', 'VCC': '+5V', 'VIO': '+3V3', 'GND': 'GND',
               'CANH': bus + '_H', 'CANL': bus + '_L', 'S': 'GND'}, s, note=label)
        d.C('+5V', 'GND', '100n', s)
        d.C('+3V3', 'GND', '100n', s)
        d.add('D', 'Power_Protection:NUP2105L', None, 'NUP2105L', {1: bus + '_H', 2: bus + '_L', 3: 'GND'}, s)
        if known is None:      # unknown: solder jumper, default as before
            jp = 'Jumper:SolderJumper_2_Bridged' if term else 'Jumper:SolderJumper_2_Open'
            d.add('JP', jp, FP['JP2B' if term else 'JP2O'], f'{label} 120R term', {1: bus + '_H', 2: bus + '_TA'}, s)
        elif not known:        # measured: not terminated at this node
            continue
        ta = bus + '_TA' if known is None else bus + '_H'   # measured: fixed split termination
        d.R(ta, bus + '_TM', '60R4', s)
        d.R(bus + '_TM', bus + '_L', '60R4', s)
        d.C(bus + '_TM', 'GND', '4n7', s)


def mpi(d):
    s = 'mpi'
    # 74HCT244: 3.3 V mini PWM in, 5 V push-pull out, gated by GATE_EN
    d.add('U', '74xx:74HCT244', FP['SOIC20W'], '74HCT244',
          {'1OE': 'OE_N', '2OE': 'OE_N', 'VCC': '+5V', 'GND': 'GND',
           '1A0': 'G_UH', '1A1': 'G_UL', '1A2': 'G_VH', '1A3': 'G_VL', '2A0': 'G_WH', '2A1': 'G_WL',
           '2A2': 'GND', '2A3': 'GND', '1Y0': 'B_UH', '1Y1': 'B_UL', '1Y2': 'B_VH', '1Y3': 'B_VL',
           '2Y0': 'B_WH', '2Y1': 'B_WL', '2Y2': None, '2Y3': None}, s, mpn='SN74HCT244DWR')
    d.C('+5V', 'GND', '100n', s)
    d.R('OE_N', '+5V', '10k', s)
    d.R('GATE_EN', 'GATE_EN_G', '100R', s)
    d.R('GATE_EN_G', 'GND', '100k', s)
    d.add('Q', 'Transistor_FET:2N7002', None, '2N7002', {'G': 'GATE_EN_G', 'S': 'GND', 'D': 'OE_N'}, s)
    gate, pu = BENCH['gate'], BENCH['gate_pu']
    if gate is None:
        d.add('JP', 'Jumper:SolderJumper_3_Bridged12', FP['JP3'], 'Gate pull-up rail 5V/12V',
              {1: '+5V', 2: 'GATE_PU', 3: 'V12'}, s)
    pu_net = 'GATE_PU' if gate is None else {'5V': '+5V', '12V': 'V12'}.get(pu)
    for ph in ('UH', 'UL', 'VH', 'VL', 'WH', 'WL'):
        out = 'MPI_' + ph
        if gate in (None, 'pp'):     # 74HCT244 push-pull through 100R
            pp = 'PP_' + ph if gate is None else out
            d.R('B_' + ph, pp, '100R', s)
            if gate is None:
                d.add('JP', 'Jumper:SolderJumper_2_Bridged', FP['JP2B'], 'push-pull', {1: pp, 2: out}, s)
        if gate in (None, 'oc'):     # 2N7002 open-collector to the pull-up rail
            oc = 'OC_' + ph if gate is None else out
            src = 'G_' + ph if gate is None else 'B_' + ph   # measured OC: drive the FET from the buffered, GATE_EN-gated signal
            d.R(src, 'OCG_' + ph, '100R', s)
            d.R('OCG_' + ph, 'GND', '100k', s)
            d.add('Q', 'Transistor_FET:2N7002', None, '2N7002', {'G': 'OCG_' + ph, 'S': 'GND', 'D': oc}, s)
            d.R(oc, pu_net, '1k', s)
            if gate is None:
                d.add('JP', 'Jumper:SolderJumper_2_Open', FP['JP2O'], 'open-collector', {1: oc, 2: out}, s)
        d.R(out, 'GND', '10k', s)
        if gate is None:
            d.R(out, '+5V', '10k', s, dnp=True)
    # phase current sensors: U and V go straight to the OI (it scales them itself), W to the controller
    d.R('IWPH', 'IW_ADC', '10k', s)
    d.R('IW_ADC', 'GND', '20k', s)
    d.C('IW_ADC', 'GND', '1n', s)
    # resolver: 0R links so winding pairing can be swapped
    if BENCH['resolver'] is None:    # 0R links so winding pairing can be swapped
        d.R('RES_S1', 'MINI_ENCA', '0R', s)
        d.R('RES_S2', 'MINI_ENCB', '0R', s)
        d.R('RES_S3', 'RES_BIAS', '0R', s)
        d.R('RES_S4', 'RES_BIAS', '0R', s)
    else:                            # measured pairing: the harness pins land on the right nets directly
        for w, net in BENCH['resolver'].items():
            RESOLVER_NET['RES_' + w] = net
    # analogue values the controller synthesises for the OI
    for dac, dst in (('DAC_UDC', 'MINI_UDC'), ('DAC_TMPHS', 'MINI_TMPHS'), ('DAC_MTEMP', 'MINI_MTEMP')):
        d.R(dac, dst, '1k', s)
        d.C(dst, 'GND', '100n', s)
    # OI emergency-stop input: 12 V-level high when enabled
    d.add('Q', 'Transistor_FET:BSS84', None, 'BSS84', {'S': 'MINI12', 'G': 'EMCY_PG', 'D': 'MINI_EMCY'}, s)
    d.R('MINI12', 'EMCY_PG', '100k', s)
    d.R('EMCY_PG', 'EMCY_ND', '10k', s)
    d.R('EMCY_EN', 'EMCY_EN_G', '100R', s)
    d.R('EMCY_EN_G', 'GND', '100k', s)
    d.add('Q', 'Transistor_FET:2N7002', None, '2N7002', {'G': 'EMCY_EN_G', 'S': 'GND', 'D': 'EMCY_ND'}, s)
    d.R('MINI_EMCY', 'GND', '10k', s)
    d.R('MINI_ERR_RAW', 'MINI_ERR', '10k', s)
    d.R('MINI_ERR', 'GND', '100k', s)
    d.C('MINI12', 'GND', '10u 50V', s, FP['C1206'])
    d.add('J', 'Connector_Generic:Conn_01x04', FP['H4'], 'OI web/Wi-Fi module',
          {1: 'MINI_VCC', 2: 'GND', 3: 'MINI_TX', 4: 'MINI_RX'}, s)
    d.add('C', 'Device:C', FP['C1206'], '22u', {1: 'MINI_VCC', 2: 'GND'}, s, note='OIU Wi-Fi supply')
    d.add('C', 'Device:C', FP['C'], '100n', {1: 'MINI_VCC', 2: 'GND'}, s, note='OIU Wi-Fi supply')


# Upstream Eagle part kind -> (symbol, footprint, {Eagle pad: symbol pin}). None = pads map 1:1.
OI_KINDS = {
    'C-EU/C0603': ('Device:C', FP['C'], None),
    'CPOL-EU/B/3528-21R': ('Device:C_Polarized', FP['TANT_B'], {'+': '1', '-': '2'}),
    'R-EU_/R0603': ('Device:R', FP['R'], None),
    'CTS742C083/CTS742C083': ('Device:R_Pack04', FP['RN4'], None),
    'LED/SML0805': ('Device:LED', FP['LED'], {'A': '2', 'C': '1'}),
    'BAT20JFILM/SOD-323': ('Device:D_Schottky', FP['SOD323'], None),       # pad 1 = cathode
    'L-EU/L2012C': ('Device:L', FP['L0805'], None),
    'L-EU/L2825P': ('Device:L', FP['L4R7'], None),
    'REG1117/SOT223': ('Regulator_Linear:XC6206PxxxMR', FP['SOT23_3'], None),  # upstream value is XC6206
    'LM339/SO14': ('Comparator:LM2901', FP['SOIC14'], None),
    '74*1G10/SC70-6': ('74xGxx:74LVC1G10', FP['SOT363'], None),
    'STM32F10XRXT6/TQFP64': ('MCU_ST_STM32F1:STM32F103RCTx', FP['LQFP64'], None),
    'TDA2822/SO08': ('OI:TDA2822', FP['SOIC8'], None),
    'MCP2551/SO08': ('Interface_CAN_LIN:SN65HVD230', FP['SOIC8'], None),
    'MB2359/SOT23-6': ('OI:RT8259', FP['SOT23_6'], None),
    # Tag-Connect pads -> plain 1x5 SWD header, same pin order as the controller's
    'TC2030_SWD/TC2030-MCP': ('Connector_Generic:Conn_01x05', FP['H5'], {'1': '1', '4': '2', '5': '3', '2': '4', '3': '5'}),
    'CRYSTAL/CRYSTAL-TXC-7A': ('Device:Crystal_GND24', FP['XTAL'], {'P$1': '1', 'P$2': '3'}),
    'SOLDERJUMPER/SJ_2S-NO': ('Jumper:SolderJumper_2_Open', FP['JP2O'], None),
    # upstream default bridges pads 2-3; KiCad's bridged footprint bridges pins 1-2
    'SOLDERJUMPER_2WAY/SJ_3_PASTE2&3': ('Jumper:SolderJumper_3_Bridged12', FP['JP3'], {'3': '1', '2': '2', '1': '3'}),
}
OI_SKIP = {'PINHD-1X20/1X20'}
OI_PREFIX = {'Device:C': 'C', 'Device:C_Polarized': 'C', 'Device:R': 'R', 'Device:R_Pack04': 'RN', 'Device:LED': 'D',
             'Device:D_Schottky': 'D', 'Device:L': 'L', 'Device:Crystal_GND24': 'Y',
             'Connector_Generic:Conn_01x05': 'J', 'Jumper:SolderJumper_2_Open': 'JP',
             'Jumper:SolderJumper_3_Bridged12': 'JP'}   # everything else is an IC: 'U'   # the old JP1/JP2 headers: their nets are joined via OI_EXT instead


def oi_value(ref, kind, v):
    v = v.replace('\u00b5', 'u').replace('µ', 'u')
    if kind.startswith('CTS742'):
        return {'470': '4x470R', '4k7': '4x4k7', '1k2': '4x1k2', '10k': '4x10k'}[v]
    if kind.startswith('R-EU'):
        return {'510': '510R', '220': '220R'}.get(v, v)
    if kind.startswith('C-EU'):
        return {'10u': '10u 25V', '1nF': '1n', '20p': '12p'}.get(v, v)   # 12p: 3225 crystal, CL 10 pF
    if kind.startswith('CPOL'):
        return '100u 10V'
    if kind.startswith('L-EU'):
        return {'4.7uH': '4u7', '100uH': '100u', '10uH': '10u'}[v]
    if kind.startswith('LED'):
        return 'red'
    if kind.startswith('BAT20'):
        return '1N5819WS'
    if kind.startswith('STM32'):
        return 'STM32F103RCT6'   # pin-compatible, stocked, runs the same stm32-sine build as the RBT6
    if kind.startswith('TC2030'):
        return 'OI SWD'
    if kind.startswith('CRYSTAL'):
        return '8MHz'
    if kind.startswith('SOLDERJUMPER_2WAY'):
        return 'OI SIG_CRUISE filter/direct'
    if kind.startswith('SOLDERJUMPER'):
        return 'OI encoder pull-up'
    return {'XC6206P332MR': 'XC6206P332MR', 'LM2901': 'LM2901', 'NC7SZ10P6X': '74LVC1G10',
            'TDA2822': 'TDA2822', 'SN65HVD230': 'SN65HVD230', 'RT8259GE': 'RT8259GE'}[v]


def oi_order(parts):
    """Each IC followed by the passives on its signal nets, so placement keeps circuits together."""
    rails = {'GND', 'VCC', 'VCCIO', '+12V'}
    left = [r for r in sorted(parts) if parts[r]['kind'] not in OI_SKIP]
    order = []
    for ic in ('IC4', 'Q1', 'IC6', 'IC2', 'IC3', 'IC5', 'IC7', 'IC1'):
        nets = set(parts[ic]['pads'].values()) - rails
        group = [ic] + [r for r in left if r != ic and not r.startswith('IC') and set(parts[r]['pads'].values()) & nets]
        order += [r for r in group if r in left and r not in order]
        left = [r for r in left if r not in order]
    return order + left


NAME, VERSION = 'Open-sight', '0.2'  # board name (silk, schematic, docs) and revision


# Upstream parts left out on purpose, each replaced by an OI_UPDATES part (notes 'OIU ...').
OI_REMOVED = {'L3': 'CAN transceiver gets its own 3V3 LDO (openinverter.org forum, mini rail-noise fix)'}


def oi(d):
    """The OpenInverter mini mainboard circuit, part for part (CC BY-SA 4.0, see oi_mini.py), plus the
    rail fixes from the openinverter.org forum thread on the mini (OI_REMOVED / oi_updates)."""
    import oi_mini
    s = 'oi'
    for ref in oi_order(oi_mini.PARTS):
        if ref in OI_REMOVED:
            continue
        p = oi_mini.PARTS[ref]
        lib, fp, padmap = OI_KINDS[p['kind']]
        conns = {(padmap[pad] if padmap else pad): oi_net(net) for pad, net in p['pads'].items()}
        if p['kind'].startswith('CRYSTAL'):
            conns.update({'2': 'GND', '4': 'GND'})
        d.add(OI_PREFIX.get(lib, 'U'), lib, fp, oi_value(ref, p['kind'], p['value']),
              conns, s, note=f'OI {ref}')
    oi_updates(d, s)


def oi_updates(d, s):
    """Forum fix: SN65HVD230 (OI IC6, net N$16) on a dedicated LDO from the 5 V rail, 1u in and out,
    22u + 100n at the transceiver. Upstream fed it from VCCIO through L3 and the shared rail upset Udc/current."""
    note = 'OIU CAN LDO'
    d.add('U', 'Regulator_Linear:XC6206PxxxMR', FP['SOT23_3'], 'XC6206P332MR',
          {1: 'GND', 2: 'OI_N16', 3: 'MINI_VCC'}, s, note=note)
    d.add('C', 'Device:C', FP['C'], '1u', {1: 'MINI_VCC', 2: 'GND'}, s, note=note)
    d.add('C', 'Device:C', FP['C'], '1u', {1: 'OI_N16', 2: 'GND'}, s, note=note)
    d.add('C', 'Device:C', FP['C1206'], '22u', {1: 'OI_N16', 2: 'GND'}, s, note=note)
    d.add('C', 'Device:C', FP['C'], '100n', {1: 'OI_N16', 2: 'GND'}, s, note=note)


RESOLVER_NET = {}   # filled by mpi() once BENCH['resolver'] is known


def harness(d):
    s = 'harness'
    for cid, (n, lib, fp, val) in CONN.items():
        conns = {}
        total = int(lib.split('_02x')[1][:2]) * 2
        for pin in range(1, total + 1):
            sig = MCM_PINS[cid].get(pin)
            net = sig[1] if sig else None
            conns[pin] = RESOLVER_NET.get(net, net)
        d.add('J', lib, fp, val, conns, s, note=f'MCM connector {cid}')


def mcu_stm32(d):
    s = 'mcu'
    conns = {k: v for k, v in STM32_MAP.items()}
    conns.update({'VDD': '+3V3', 'VSS': 'GND', 'VBAT': '+3V3', 'VDDA': 'VDDA', 'VSSA': 'GND',
                  'VREF+': 'VDDA'})
    d.add('U', 'MCU_ST_STM32G4:STM32G474RETx', None, 'STM32G474RBT3', conns, s, mpn='STM32G474RBT3')
    for _ in range(4):
        d.C('+3V3', 'GND', '100n', s)
    d.C('+3V3', 'GND', '4u7', s)
    d.add('FB', 'Device:FerriteBead', FP['FB'], '600R@100MHz', {1: '+3V3', 2: 'VDDA'}, s)
    d.C('VDDA', 'GND', '1u', s)
    d.C('VDDA', 'GND', '100n', s)
    d.add('Y', 'Device:Crystal_GND24', FP['XTAL'], '8MHz', {1: 'HSE_IN', 3: 'HSE_OUT', 2: 'GND', 4: 'GND'}, s)
    d.C('HSE_IN', 'GND', '12p', s)
    d.C('HSE_OUT', 'GND', '12p', s)
    d.R('BOOT0', 'GND', '10k', s)
    d.C('NRST', 'GND', '100n', s)
    d.add('J', 'Connector_Generic:Conn_01x05', FP['H5'], 'SWD',
          {1: '+3V3', 2: 'SWCLK', 3: 'GND', 4: 'SWDIO', 5: 'NRST'}, s)
    d.add('J', 'Connector_Generic:Conn_01x04', FP['H4'], 'UART / Wi-Fi bridge',
          {1: '+3V3', 2: 'GND', 3: 'DBG_TX', 4: 'DBG_RX'}, s)
    d.R('LED_DRV', 'LED_A', '1k', s)
    d.add('D', 'Device:LED', FP['LED'], 'red', {2: 'LED_A', 1: 'GND'}, s)


def mcu_esp32(d):
    s = 'mcu'
    conns = dict(ESP_MAP)
    conns.update({'GND': 'GND', '3V3': '+3V3', 'EN/CHIP_PU': 'ESP_EN'})
    d.add('U', 'Espressif:ESP32-C6-WROOM-1', FP['ESP'], 'ESP32-C6-WROOM-1U-N8', conns, s,
          mpn='ESP32-C6-WROOM-1U-N8')
    d.C('+3V3', 'GND', '10u', s, FP['C1206'])
    d.C('+3V3', 'GND', '100n', s)
    d.R('ESP_EN', '+3V3', '10k', s)
    d.C('ESP_EN', 'GND', '1u', s)
    d.add('SW', 'Switch:SW_Push', FP['SW'], 'RESET', {1: 'ESP_EN', 2: 'GND'}, s)
    d.add('SW', 'Switch:SW_Push', FP['SW'], 'BOOT', {1: 'BOOT_BTN', 2: 'GND'}, s)
    d.R('BOOT_BTN', '+3V3', '10k', s)
    d.R('STRAP8', '+3V3', '10k', s)
    d.R('MCP_INT', '+3V3', '10k', s)
    # USB-C for programming and logging
    d.add('J', 'Connector:USB_C_Receptacle_USB2.0_16P', FP['USBC'], 'USB-C',
          {'VBUS': 'VBUS', 'GND': 'GND', 'SHIELD': 'GND', 'CC1': 'CC1', 'CC2': 'CC2',
           'D+': 'USB_DP_C', 'D-': 'USB_DN_C', 'SBU1': None, 'SBU2': None}, s)
    d.R('CC1', 'GND', '5k1', s)
    d.R('CC2', 'GND', '5k1', s)
    d.add('U', 'Power_Protection:USBLC6-2SC6', None, 'USBLC6-2SC6',
          {1: 'USB_DP_C', 6: 'USB_DP', 3: 'USB_DN_C', 4: 'USB_DN', 2: 'GND', 5: 'VBUS'}, s)
    d.add('D', 'Device:D_Schottky', FP['SMA'], 'SS14', {2: 'VBUS', 1: '+5V'}, s, mpn='SS14')
    # third CAN: MCP2518FD on SPI
    d.add('U', 'Interface_CAN_LIN:MCP2518FD-xQBB', None, 'MCP2518FD-H/QBB',
          {'TXCAN': 'PCAN_TXD', 'RXCAN': 'PCAN_RXD', 'SCK': 'SPI_SCK', 'SDI': 'SPI_MOSI',
           'SDO': 'SPI_MISO', '~{CS}': 'MCP_CS', '~{INT}': 'MCP_INT', 'VDD': '+3V3', 'VSS': 'GND',
           'OSC1': 'MCP_OSC1', 'OSC2': 'MCP_OSC2', 'CLKO/SOF': None, '~{INT1}/GPIO1': None,
           '~{INT0}/GPIO0/XSTBY': None}, s, mpn='MCP2518FD-H/QBB')
    d.C('+3V3', 'GND', '100n', s)
    d.add('Y', 'Device:Crystal_GND24', FP['XTAL'], '40MHz', {1: 'MCP_OSC1', 3: 'MCP_OSC2', 2: 'GND', 4: 'GND'}, s)
    d.C('MCP_OSC1', 'GND', '15p', s)
    d.C('MCP_OSC2', 'GND', '15p', s)
    # I2C: expander, DAC, ADC
    d.R('I2C_SDA', '+3V3', '4k7', s)
    d.R('I2C_SCL', '+3V3', '4k7', s)
    conns = {k: v for k, v in TCA_MAP.items()}
    conns.update({'SCL': 'I2C_SCL', 'SDA': 'I2C_SDA', 'VCC': '+3V3', 'GND': 'GND', 'A0': 'GND',
                  'A1': 'GND', 'A2': 'GND', '~{INT}': None, 'P16': None, 'P17': None})
    d.add('U', 'Interface_Expansion:TCA9535DBR', None, 'TCA9535DBR', conns, s)
    d.C('+3V3', 'GND', '100n', s)
    d.add('U', 'Analog_DAC:MCP4728', None, 'MCP4728-E/UN',
          {'VDD': '+3V3', 'VSS': 'GND', 'SCL': 'I2C_SCL', 'SDA': 'I2C_SDA', '~{LDAC}': 'GND',
           'RDY/~{BSY}': None, 'VOUTA': 'DAC_UDC', 'VOUTB': 'DAC_TMPHS', 'VOUTC': 'DAC_MTEMP',
           'VOUTD': None}, s)
    d.C('+3V3', 'GND', '100n', s)
    conns = {k: v for k, v in ADS_MAP.items()}
    conns.update({'VDD': '+3V3', 'GND': 'GND', 'SCL': 'I2C_SCL', 'SDA': 'I2C_SDA', 'A0': 'GND',
                  'A1': 'GND', 'COM': 'GND', 'REF': 'ADC_REF'})
    d.add('U', 'Analog_ADC:ADS7828', None, 'ADS7828E', conns, s)
    d.C('+3V3', 'GND', '100n', s)
    d.R('+3V3', 'ADC_REF', '10R', s)
    d.C('ADC_REF', 'GND', '1u', s)
    d.R('+3V3', 'LED_A', '1k', s)
    d.add('D', 'Device:LED', FP['LED'], 'red', {2: 'LED_A', 1: 'LED_SINK'}, s)


def mini_headers(d):
    """socket variant: the OI mini mainboard plugs onto two 1x20 headers (its JP1/JP2).
    Apply the forum rail fixes (CAN LDO, Wi-Fi supply caps) on the mini itself."""
    s = 'oi'
    for name, pins in (('JP1', MINI_JP1), ('JP2', MINI_JP2)):
        d.add('J', 'Connector_Generic:Conn_01x20', FP['HDR20'], f'OI mini {name}',
              {i: pins.get(i) for i in range(1, 21)}, s, note=f'OI mini {name} header')


def build(variant):
    d = Design(variant)
    RESOLVER_NET.clear()
    power(d)
    drivers(d)
    can(d)
    mpi(d)
    harness(d)
    (mcu_esp32 if variant == 'esp32' else mcu_stm32)(d)
    mini_headers(d) if variant == 'socket' else oi(d)
    return d


if __name__ == '__main__':
    import sys
    for v in ('socket', 'stm32', 'esp32'):
        d = build(v)
        nets = d.nets()
        single = sorted(n for n, m in nets.items() if len(m) < 2)
        print(v, 'parts', len(d.parts), 'nets', len(nets), 'single-pin nets:', single)
