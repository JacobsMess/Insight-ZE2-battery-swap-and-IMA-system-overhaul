"""Write the project library: the one-piece 108-pin MCM header (symbol and footprint) from the frozen
measurements, the 4 mm mounting hole, and symbols KiCad 7 lacks (74LVC1G74, TPS3431).

Header pin numbers come from the solder-side photos of the donor MCM (README, "Header pin numbers"):
each socket counts from the row farthest from the board edge, left to right seen from the solder side."""
import csv
from pathlib import Path

HERE = Path(__file__).resolve().parent
LIB = HERE / 'lib'
GEOM = HERE.parents[1] / 'mcm-replacement' / 'mechanical' / 'mcm_geometry.csv'
DRILL, PAD = 1.3, 1.9    # generous: hole positions were print-checked to about 0.2 mm

# ESP32-DevKitC V4, left row from the antenna end. Only this row is wired, so the board fits either row spacing
ESP_NAMES = {7: 'L7_IO32', 8: 'L8_IO33', 14: 'L14_GND', 19: 'L19_5V'}

ROWS = list(csv.DictReader(open(GEOM)))


def header_pins():
    """{'A1': (x, y), ...} in board coordinates (component side, connector edge at y = 0)."""
    out = {}
    for conn in 'ABCE':
        mine = [r for r in ROWS if r['kind'] == 'pin' and r['name'] == conn]
        mine.sort(key=lambda r: (-int(r['row']), int(r['index'])))
        for n, r in enumerate(mine, 1):
            out[f'{conn}{n}'] = (float(r['x']), float(r['y']))
    return out


def features(kind):
    return [r for r in ROWS if r['kind'] == kind]


F = '(effects (font (size 1.27 1.27)))'
FH = '(effects (font (size 1.27 1.27)) hide)'


def symbol(name, ref, fp, left, right, top=(), bottom=(), w=10.16):
    n = max(len(left), len(right))
    h = (n + 1) * 1.27
    s = [f'  (symbol "{name}" (in_bom yes) (on_board yes)',
         f'    (property "Reference" "{ref}" (at 0 {h + 5:.2f} 0) {F})',
         f'    (property "Value" "{name}" (at 0 {-h - 5:.2f} 0) {F})',
         f'    (property "Footprint" "{fp}" (at 0 0 0) {FH})', f'    (property "Datasheet" "~" (at 0 0 0) {FH})',
         f'    (symbol "{name}_0_1" (rectangle (start {-w} {h:.2f}) (end {w} {-h:.2f}) '
         '(stroke (width 0.254) (type default)) (fill (type background))))', f'    (symbol "{name}_1_1"']

    def pin(kind, x, y, a, nm, num):
        s.append(f'      (pin {kind} line (at {x:.2f} {y:.2f} {a}) (length 2.54) (name "{nm}" {F}) (number "{num}" {F}))')
    for side, x, a in ((left, -w - 2.54, 0), (right, w + 2.54, 180)):
        for i, p in enumerate(side):
            if p:
                pin(p[2], x, round((n - 1) / 2 * 2.54, 2) - 2.54 * i, a, p[0], p[1])
    for side, y, a in ((top, h + 2.54, 270), (bottom, -h - 2.54, 90)):
        for i, p in enumerate(side):
            pin(p[2], (i - (len(side) - 1) / 2) * 5.08, y, a, p[0], p[1])
    return '\n'.join(s + ['    )', '  )'])


def main():
    pins = header_pins()
    assert len(pins) == 108
    names = list(pins)
    sym = ['(kicad_symbol_lib (version 20220914) (generator kicad_symbol_editor)',
           symbol('MCM_HEADER_108', 'J', 'VCU:Honda_MCM_Header_108', [(p, p, 'passive') for p in names[:54]],
                  [(p, p, 'passive') for p in names[54:]]),
           symbol('74LVC1G74', 'U', 'Package_SO:VSSOP-8_2.3x2mm_P0.5mm',
                  [('CP', 1, 'input'), ('D', 2, 'input'), ('~{CLR}', 6, 'input'), ('~{PRE}', 7, 'input')],
                  [('Q', 5, 'output'), ('~{Q}', 3, 'output')], [('VCC', 8, 'power_in')], [('GND', 4, 'power_in')]),
           symbol('TPS3431', 'U', 'Package_SON:VSON-8-1EP_3x3mm_P0.65mm_EP1.65x2.4mm',
                  [('CWD', 2, 'passive'), ('EN', 3, 'input'), ('SET1', 5, 'input'), ('WDI', 6, 'input')],
                  [('~{WDO}', 7, 'open_collector'), ('ENOUT', 8, 'open_collector')], [('VDD', 1, 'power_in')],
                  [('GND', 4, 'power_in'), ('EP', 9, 'power_in')]),
           symbol('ESP32_DEVKITC_SOCKET', 'J', 'VCU:ESP32_DevKitC_Socket',
                  [(ESP_NAMES.get(n, f'L{n}'), n, 'passive') for n in range(1, 20)],
                  [(f'R{n - 19}' if n < 39 else f'S{n - 38}', n, 'passive') for n in range(20, 58)]), ')']
    LIB.mkdir(exist_ok=True)
    (LIB / 'VCU.kicad_sym').write_text('\n'.join(sym) + '\n')

    pretty = LIB / 'VCU.pretty'
    pretty.mkdir(exist_ok=True)
    fp = ['(footprint "Honda_MCM_Header_108" (version 20221018) (generator pcbnew) (layer "F.Cu")',
          '  (descr "One-piece MCM header (sockets E, C, B, A) from a donor MCM; origin = board corner at the connector edge")',
          '  (attr through_hole exclude_from_pos_files)',
          '  (fp_text reference "REF**" (at 76 24) (layer "F.SilkS") (effects (font (size 1 1) (thickness 0.15))))',
          '  (fp_text value "MCM header" (at 76 9.5) (layer "F.Fab") (effects (font (size 1 1) (thickness 0.15))))']
    for conn in 'ABCE':
        xs = [x for p, (x, y) in pins.items() if p[0] == conn]
        fp.append(f'  (fp_text user "{conn}" (at {sum(xs) / len(xs) - 6:.1f} 9) (layer "F.SilkS") (effects (font (size 2 2) (thickness 0.3))))')
        x, y = pins[conn + '1']
        fp.append(f'  (fp_text user "1" (at {x + 2:.2f} {y}) (layer "F.SilkS") (effects (font (size 1 1) (thickness 0.15))))')
    x0, x1 = min(x for x, y in pins.values()) - 2, max(x for x, y in pins.values()) + 3.5
    fp.append(f'  (fp_rect (start {x0} 0.5) (end {x1} 22) (stroke (width 0.05) (type solid)) (fill none) (layer "F.CrtYd"))')
    for p, (x, y) in pins.items():
        shape = 'rect' if p[1:] == '1' else 'circle'
        fp.append(f'  (pad "{p}" thru_hole {shape} (at {x} {y}) (size {PAD} {PAD}) (drill {DRILL}) (layers "*.Cu" "*.Mask"))')
    for r in features('screw'):
        fp.append(f'  (pad "" np_thru_hole circle (at {r["x"]} {r["y"]}) (size 4 4) (drill 4) (layers "*.Cu" "*.Mask"))')
    (pretty / 'Honda_MCM_Header_108.kicad_mod').write_text('\n'.join(fp) + '\n)\n')
    fp = ['(footprint "ESP32_DevKitC_Socket" (version 20221018) (generator pcbnew) (layer "F.Cu")',
          '  (descr "Female headers for a 38-pin ESP32-DevKitC V4. The right-hand row has holes at 22.86 and 25.4 mm: fit the one that matches")',
          '  (attr through_hole exclude_from_pos_files)',
          '  (fp_text reference "REF**" (at 11.4 20) (layer "F.SilkS") (effects (font (size 1 1) (thickness 0.15))))',
          '  (fp_text value "ESP32-DevKitC V4" (at 11.4 23) (layer "F.Fab") (effects (font (size 1 1) (thickness 0.15))))',
          '  (fp_text user "ESP32-DevKitC V4" (at 11.4 26) (layer "F.SilkS") (effects (font (size 1.2 1.2) (thickness 0.2))))',
          '  (fp_text user "ANTENNA" (at 11.4 2.5) (layer "F.SilkS") (effects (font (size 1.2 1.2) (thickness 0.2))))',
          '  (fp_text user "USB" (at 11.4 45) (layer "F.SilkS") (effects (font (size 1.2 1.2) (thickness 0.2))))',
          *(f'  (fp_rect (start {a} {b}) (end {c} {d}) (stroke (width 0.05) (type solid)) (fill none) (layer "F.CrtYd"))'
            for a, b, c, d in ((-1.3, -1.3, 1.3, 47), (21.5, -1.3, 26.8, 47)))]     # low parts may sit between the rows
    for row, x in enumerate((0, 22.86, 25.4)):
        for n in range(19):
            fp.append(f'  (pad "{row * 19 + n + 1}" thru_hole {"rect" if row == n == 0 else "circle"} (at {x} {n * 2.54:.2f}) '
                      '(size 1.7 1.7) (drill 1) (layers "*.Cu" "*.Mask"))')
    (pretty / 'ESP32_DevKitC_Socket.kicad_mod').write_text('\n'.join(fp) + '\n)\n')
    (pretty / 'MountingHole_4mm.kicad_mod').write_text(
        '(footprint "MountingHole_4mm" (version 20221018) (generator pcbnew) (layer "F.Cu")\n'
        '  (attr exclude_from_pos_files exclude_from_bom)\n'
        '  (fp_text reference "REF**" (at 0 -3) (layer "F.Fab") (effects (font (size 1 1) (thickness 0.15))))\n'
        '  (fp_text value "MountingHole_4mm" (at 0 3) (layer "F.Fab") (effects (font (size 1 1) (thickness 0.15))))\n'
        '  (fp_circle (center 0 0) (end 2.4 0) (stroke (width 0.05) (type solid)) (fill none) (layer "F.CrtYd"))\n'
        '  (pad "" np_thru_hole circle (at 0 0) (size 4 4) (drill 4) (layers "*.Cu" "*.Mask"))\n)\n')


if __name__ == '__main__':
    main()
