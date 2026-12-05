"""LCSC part numbers for JLC assembly, keyed by (value, footprint name).

Basic parts where one exists (no extended-part fee). Extended picks are
JLC's own BOM-tool matches (Dec 2026) or checked against jlcpcb.com part
pages. Anything assembled must appear here; export_quote.py fails otherwise.
"""

LCSC = {
    # capacitors (voltage ratings checked against the nets they sit on)
    ('100n', 'C_0603_1608Metric'): 'C14663',           # 50V X7R, basic
    ('100n 50V', 'C_0603_1608Metric'): 'C14663',
    ('10n', 'C_0603_1608Metric'): 'C57112',            # 50V X7R, basic
    ('10n 50V', 'C_0603_1608Metric'): 'C57112',
    ('1n', 'C_0603_1608Metric'): 'C1588',
    ('4n7', 'C_0603_1608Metric'): 'C53987',
    ('47p', 'C_0603_1608Metric'): 'C1671',             # C0G
    ('15p', 'C_0603_1608Metric'): 'C1644',             # C0G
    ('12p', 'C_0603_1608Metric'): 'C38523',            # C0G
    ('1u', 'C_0603_1608Metric'): 'C15849',             # 50V X5R
    ('4u7', 'C_0603_1608Metric'): 'C19666',            # 16V, on +3V3 only
    ('10u', 'C_1206_3216Metric'): 'C13585',            # 50V X5R, basic
    ('10u 50V', 'C_1206_3216Metric'): 'C13585',
    ('4u7 50V', 'C_1206_3216Metric'): 'C29823',        # 50V X7R, basic
    ('22u', 'C_1206_3216Metric'): 'C12891',            # 25V, on +3V3
    ('22u 16V', 'C_1210_3225Metric'): 'C52306',        # 25V X5R
    ('47u 35V', 'CP_Elec_6.3x7.7'): 'C5266061',        # Lelon VZH470M1VTR-0607L
    # resistors (0603 1%, all basic)
    ('0R', 'R_0603_1608Metric'): 'C21189',
    ('10R', 'R_0603_1608Metric'): 'C22859',
    ('60R4', 'R_0603_1608Metric'): 'C2933247',
    ('100R', 'R_0603_1608Metric'): 'C22775',
    ('1k', 'R_0603_1608Metric'): 'C21190',
    ('1k2', 'R_0603_1608Metric'): 'C22765',
    ('4k7', 'R_0603_1608Metric'): 'C23162',
    ('5k1', 'R_0603_1608Metric'): 'C23186',
    ('10k', 'R_0603_1608Metric'): 'C25804',
    ('10k2', 'R_0603_1608Metric'): 'C2933125',
    ('13k7', 'R_0603_1608Metric'): 'C22793',
    ('20k', 'R_0603_1608Metric'): 'C4184',
    ('22k', 'R_0603_1608Metric'): 'C31850',
    ('47k', 'R_0603_1608Metric'): 'C25819',
    ('53k6', 'R_0603_1608Metric'): 'C2930115',
    ('100k', 'R_0603_1608Metric'): 'C25803',
    ('243k', 'R_0603_1608Metric'): 'C7467321',
    # magnetics, protection, crystals
    ('22u', 'L_Bourns_SRR1260'): 'C3224283',           # Bourns SRR1260-220M, the footprint's own part
    ('600R@100MHz', 'L_0805_2012Metric'): 'C1017',     # Sunlord GZ2012D601TF, basic
    ('PTC 3A hold', 'Fuse_2920_7451Metric'): 'C42441132',  # KUU KLSMD300/33, 33V 3A hold
    ('8MHz', 'Crystal_SMD_3225-4Pin_3.2x2.5mm'): 'C518154',   # 10pF CL
    ('40MHz', 'Crystal_SMD_3225-4Pin_3.2x2.5mm'): 'C337201',  # TXC 7M40000129, 12pF CL
    # diodes
    ('B540C', 'D_SMC'): 'C6807783',
    ('SMBJ24A', 'D_SMB'): 'C5178956',
    ('B360A', 'D_SMA'): 'C55778056',
    ('SS14', 'D_SMA'): 'C2480',
    ('1N4148W', 'D_SOD-123'): 'C81598',
    ('BAT54C', 'SOT-23'): 'C22466350',
    ('BAT54S', 'SOT-23'): 'C7420333',
    ('BAT54WS', 'D_SOD-323'): 'C7502694',
    ('NUP2105L', 'SOT-23'): 'C284104',
    ('green', 'LED_0603_1608Metric'): 'C2986030',
    ('USBLC6-2SC6', 'SOT-23-6'): 'C7519',
    # transistors
    ('2N7002', 'SOT-23'): 'C8545',
    ('MMBT3904', 'SOT-23'): 'C7420353',
    ('BSS84', 'SOT-23'): 'C7420340',
    # ICs
    ('TPS54360DDA', 'TI_SO-PowerPAD-8_ThermalVias'): 'C44377',   # TPS54360DDAR (reel; the tube C465733 is out)
    ('AMS1117-3.3', 'SOT-223-3_TabPin2'): 'C6186',
    ('BTS5090-1EJA', 'Infineon_PG-DSO-8-43'): 'C534811',
    ('TJA1051T/3', 'SOIC-8_3.9x4.9mm_P1.27mm'): 'C38695',   # genuine NXP
    ('74HCT244', 'SOIC-20W_7.5x12.8mm_P1.27mm'): 'C5978',
    ('STM32G474RBT3', 'LQFP-64_10x10mm_P0.5mm'): 'C1235414',  # 128 KB flash, -40..125 C; RET6 C521608 is pre-order only
    ('ESP32-C6-WROOM-1U-N8', 'ESP32-C6-WROOM-1U'): 'C18212191',
    ('MCP2518FD-H/QBB', 'DFN-14-1EP_3x4.5mm_P0.65mm_EP1.65x4.25mm'): 'C621396',
    ('TCA9535DBR', 'SSOP-24_5.3x8.2mm_P0.65mm'): 'C2652322',
    ('MCP4728-E/UN', 'MSOP-10_3x3mm_P0.5mm'): 'C108207',
    ('ADS7828E', 'TSSOP-16_4.4x5mm_P0.65mm'): 'C701649',
    ('USB-C', 'USB_C_Receptacle_HRO_TYPE-C-31-M-12'): 'C165948',
    # integrated OpenInverter mini mainboard (sheet 'oi')
    ('22n', 'C_0603_1608Metric'): 'C21122',
    ('10u 25V', 'C_0603_1608Metric'): 'C96446',          # some sit on the 12 V input: 25 V part throughout
    ('100u 10V', 'CP_EIA-3528-21_Kemet-B'): 'C7196',      # tantalum on the 5 V rail, 2x derated
    ('510R', 'R_0603_1608Metric'): 'C23193',
    ('51k', 'R_0603_1608Metric'): 'C23196',
    ('220R', 'R_0603_1608Metric'): 'C22962',
    ('3k3', 'R_0603_1608Metric'): 'C22978',
    ('6k8', 'R_0603_1608Metric'): 'C23212',
    ('4R7', 'R_0603_1608Metric'): 'C23164',
    ('4x470R', 'R_Array_Convex_4x0603'): 'C25510',
    ('4x4k7', 'R_Array_Convex_4x0603'): 'C1980',
    ('4x1k2', 'R_Array_Convex_4x0603'): 'C30295',
    ('4x10k', 'R_Array_Convex_4x0603'): 'C29718',
    ('1N5819WS', 'D_SOD-323'): 'C191023',
    ('4u7', 'L_Taiyo-Yuden_NR-40xx'): 'C340369',          # YJYCOIN YNR4018-4R7M, 1.2 A
    ('100u', 'L_0805_2012Metric'): 'C223179',             # Taiyo Yuden CB2012T101M, VDDA filter
    ('10u', 'L_0805_2012Metric'): 'C162582',              # Murata LQM21FN100M80L, 100 mA (CAN transceiver feed)
    ('XC6206P332MR', 'SOT-23'): 'C5446',
    ('LM2901', 'SOIC-14_3.9x8.7mm_P1.27mm'): 'C7932',
    ('74LVC1G10', 'SOT-363_SC-70-6'): 'C485078',   # TI SN74LVC1G10DCKR; A/B swapped vs NXP GW, harmless on a NAND
    ('STM32F103RCT6', 'LQFP-64_10x10mm_P0.5mm'): 'C8323',
    ('TDA2822', 'SOIC-8_3.9x4.9mm_P1.27mm'): 'C668663',
    ('SN65HVD230', 'SOIC-8_3.9x4.9mm_P1.27mm'): 'C12084',
    ('RT8259GE', 'SOT-23-6'): 'C16819',
}

# Fitted by hand, not by JLC: 2.54 mm headers and the ESP32 BOOT/RESET buttons
# (TL3342 has no LCSC stock; the C6's native USB resets into the bootloader).
HAND_FIT_FP = ('PinHeader_1x', 'SW_SPST_TL3342')
