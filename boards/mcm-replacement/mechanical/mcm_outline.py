"""Honda Insight ZE2 MCM PCB: outline / hole / connector-pin check plate.

Single source for the stock MCM board geometry (also what the replacement board outline will be built from).
Coordinates: x from the left edge along the connector (front) edge, y from the connector edge into the board,
seen from the component side with the connector at the top. All mm.

Sources: J's calipers and sketch (2026-12-06) for the outline, holes, screws and connector positions; the
solder-side photos for which pin positions are filled in each row. v7 (2026-12-09): J's test-print corrections,
measured from the solder side with the front pin row (row 1) as the reference: width 151.8, row 1 at 12.1 from
the front edge, row 3 3.9 behind row 2, screws 4.2 in front of row 1, holes re-measured.
v8: row 1 to rear 137.9 (12.1 + 137.9 = 150), hole rows 144.5 apart in x (3.5 + 144.5 + 3.9 = 151.9, 0.1 over the
151.8 width: edge offsets kept), H7 81.9 from H6 in x, connector screws from the H4-H6 edge.
v17 (2026-12-10): J's test print fits the stock board perfectly. Geometry frozen; mcm_geometry.csv is the
hand-off to the PCB outline.

    python3 mcm_outline.py        # writes mcm_outline_check.{step,FCStd,3mf,stl,svg} and mcm_geometry.csv
"""
import zipfile
from pathlib import Path

import cadquery as cq
from OCP.BRepTools import BRepTools

W, L = 151.8, 150.0              # board
# v11 fast print: a 0.9 mm (3 x 0.3 mm layers) open frame, no engraving. FAST = False gives the
# full 1.6 mm plate with labels and the 50 mm scale bar.
FAST = True
T = 0.9 if FAST else 1.6
FRAME = 10.0                     # v12: frame round the edge; carries every hole and cut-out (deepest 7 mm)
BAND = 24.0                      # v12: band along the connector edge, just past the pins and screws; middle open
ENGRAVE = 0.6                   # label depth (two 0.3 mm layers)
FONT = '/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf'

# outline cut-outs: name, x0, y0, x1, y1
DEEPER = 1.0   # v7: J asked for every edge cut-out 1 mm deeper (into the board from the side edge)
CUTS = [
    ('N1', 0,              0,      1 + DEEPER,  5),       # front-left step, 5 x 1 (+1)
    ('N2', W - 6 - DEEPER, 75.5,   W,  121.5),            # right side, 46 x 6 (+1)
    ('N3', W - 6 - DEEPER, L - 8,  W,  L),                # back-right corner, 8 x 6 (+1 across)
    ('N4', 0,              L - 8,  6 + DEEPER,  L),       # back-left corner, 8 x 6 (+1 across)
    ('N5', 0,              35.5,   1 + DEEPER,  77.5),    # left, 42 x 1 (+1), between H1 and H2
    ('N6', 0,              91,     1 + DEEPER,  126),     # left, 35 x 1 (+1), between H2 and H3
]

# connector pin rows (row 1 nearest the connector edge); everything else is referenced to row 1
ROW1 = 12.1
ROW_Y = (ROW1, ROW1 + 3.8 - 0.2, ROW1 + 3.8 + 3.9 + 0.3)   # v17: row 2 up 0.2 (pin strip), row 3 kept

# mounting holes, 4 mm. y = row 1 + J's row-1-to-hole distance; x from J's edge offsets
HOLE_D = 4.0
CORNER_R = 0.8   # v10: corner radius on the outline and cut-outs
HOLES = [
    # v13 (J, solder-side view; down = away from the connector, left = toward the H4-H6 edge):
    # H2/H3 down 0.5; H4/H5/H6 down 0.5 and left 0.5; H7 down 0.5 and left 0.1
    ('H1', 3.5, ROW1 + 16.7), ('H2', 3.5, ROW1 + 72.4 + 0.5), ('H3', 3.5, ROW1 + 122.2 + 0.5),
    ('H4', W - 3.4, ROW1 + 14.0 + 0.5), ('H5', W - 3.4, ROW1 + 58.4 + 0.5),
    ('H6', W - 3.4, ROW1 + 121.3 + 1.0 + 0.5),
    ('H7', W - 3.9 - 81.9 + 0.1, ROW1 + 133.9 + 0.5),     # 81.9 from H6 in x; y 146.0 (3.9 from the rear edge: 146.1)
]

# connector screws from the solder side
SCREW_D = 4.0
# x from the H4-H6 edge. v9 (J, solder-side view): S1/S3 up 1, left 0.5; S2 up 1, left 1.
# 'Up' = toward the connector edge (-y). 'Left' from the solder side = toward the H4-H6 edge (+x here).
# v10: all 0.3 further up (toward the connector edge); S3 0.8 right (away from the H4-H6 edge).
SY = ROW1 - 4.2 - 1.0 - 0.3
# v13: S1 0.2 right, S3 1 left
SCREWS = [('S1', W - 128.6 + 0.5 - 0.2, SY), ('S2', W - 84.6 + 1.0, SY), ('S3', W - 19.2 + 0.5 - 0.8 + 1.0, SY)]

# connector pins: 2.5 mm pitch, three rows; row 1 nearest the connector edge
PITCH = 2.5
PIN_D = 1.6 * 1.2               # v10: the original 1.6 mm + 20 % (v9's +2 mm merged the holes)
W3 = 18.8 / 6 / PITCH           # wide spacing of the 7-pin row-3 run on A and E, in pitches
ROW3_AE = [0.12, 1.35] + [10.96 - i * W3 for i in range(6, -1, -1)]
FULL12 = list(range(12))
# name, caliper distance from the right edge to the group's nearest row-2 pin, row-2 span in pitches,
# then filled positions (in pitches from the group's leftmost row-2 pin) for rows 1, 2, 3.
# (v16: row-3 positions now come from ROW3_GAPS below; the row-3 lists here only set the label pin count.)
GROUPS = [
    ('E', 113,  11, [0, 1, 2, 3, 4, 6, 7, 9, 10, 11], FULL12,         ROW3_AE),
    ('C', 70.5, 7,  [0, 1, 3, 4, 5, 6, 7],            list(range(8)), [0, 1, 2, 3, 4, 6, 7]),
    ('B', 44,   8,  [0, 1, 2, 3, 4, 6, 7, 8],         list(range(9)), [0, 1.13, 3.27, 4.45, 5.74, 6.92, 8.02]),
    ('A', 10.7, 11, [0, 1, 2, 3, 4, 6, 7, 9, 10, 11], FULL12,         ROW3_AE),
]


# v16: J's solder-side readings, 2026-12-10. Bottom row (row 3) of each connector, from its first pin
# (leftmost seen from the solder side = highest x here), which lines up with the first pin of rows 1 and 2.
# GAPS are J's outside-to-outside readings between neighbouring pins; PIN_W turns them into centre-to-centre.
# Chained pair readings add up to more than his single first-to-last span (ROW3_SPAN, also outside-to-outside),
# so each row's gaps are scaled to that span; this lands C on the 2.5 mm grid of rows 1 and 2.
PIN_W = 0.4
ROW3_GAPS = {
    'A': [3.7] * 6 + [5.8, 3.7],
    'E': [3.7] * 6 + [6.0, 3.7],
    'B': [3.2, 3.7, 3.7, 3.7, 5.7, 3.2],
    'C': [3.3, 5.5] + [3.0] * 4,
}
ROW3_SPAN = {'A': 27.2, 'E': 27.2, 'B': 19.7, 'C': 17.9}
# v17: J's pin-strip fit check, per row-3 pin from the first, mm toward the solder-side left (= +x here).
ROW3_NUDGE = {
    'A': [0.2] * 7 + [-0.2] * 2,
    'E': [0.2] * 7 + [-0.2] * 2,
    'B': [0.2, 0, 0, 0, 0, -0.3, -0.3],
    'C': [0.2, 0.2, 0, 0, 0, 0, 0],
}


def row3_offsets(name):
    """Centre-to-centre distance of each row-3 pin from the first pin, in mm."""
    cc = [g - PIN_W for g in ROW3_GAPS[name]]
    k = (ROW3_SPAN[name] - PIN_W) / sum(cc)
    out, d = [0.0], 0.0
    for g in cc:
        d += g * k
        out.append(d)
    return out


def pin_table():
    """(connector, row, index, x, y) of every pin. Index counts from the first-pin column (highest x here,
    leftmost from the solder side), 1-based. Positional only: not the Honda pin numbers."""
    out = []
    for name, from_right, span, *rows in GROUPS:
        x0 = W - from_right - span * PITCH
        first = x0 + max(rows[1]) * PITCH
        for r, cols in enumerate(rows[:2]):
            xs = sorted((x0 + c * PITCH for c in cols), reverse=True)
            out += [(name, r + 1, i + 1, x, ROW_Y[r]) for i, x in enumerate(xs)]
        out += [(name, 3, i + 1, first - d + n, ROW_Y[2])
                for i, (d, n) in enumerate(zip(row3_offsets(name), ROW3_NUDGE[name], strict=True))]
    return out


def pins():
    """(x, y) of every connector pin."""
    return [(x, y) for *_, x, y in pin_table()]


def write_geometry(path):
    """Frozen v17 geometry for the PCB: component-side view, connector edge at y = 0, mm."""
    rows = ['kind,name,row,index,x,y,d_or_x1,y1']
    rows.append(f'board,outline,,,0,0,{W},{L}')
    rows += [f'cut,{n},,,{x0},{y0},{x1},{y1}' for n, x0, y0, x1, y1 in CUTS]
    rows += [f'hole,{n},,,{x:.3f},{y:.3f},{HOLE_D},' for n, x, y in HOLES]
    rows += [f'screw,{n},,,{x:.3f},{y:.3f},{SCREW_D},' for n, x, y in SCREWS]
    rows += [f'pin,{c},{r},{i},{x:.3f},{y:.3f},{PIN_D},' for c, r, i, x, y in pin_table()]
    path.write_text('\n'.join(rows) + '\n')


def plate():
    yv = lambda y: L - y   # into CadQuery's y-up frame, so the model reads correctly from above
    body = cq.Workplane('XY').box(W, L, T, centered=False)
    for _, x0, y0, x1, y1 in CUTS:
        body = body.cut(cq.Workplane('XY').box(x1 - x0, y1 - y0, T + 2, centered=False)
                        .translate((x0, yv(y1), -1)))
    body = body.edges('|Z').fillet(CORNER_R)   # v10: every outline and cut-out corner rounded
    holes = [(x, yv(y), d) for d, pts in ((HOLE_D, HOLES), (SCREW_D, SCREWS)) for _, x, y in pts]
    holes += [(x, yv(y), PIN_D) for x, y in pins()]
    for x, y, d in holes:
        body = body.cut(cq.Workplane('XY').circle(d / 2).extrude(T + 2).translate((x, y, -1)))
    if FAST:
        for y0, y1 in ((BAND, L - FRAME),):
            win = (cq.Workplane('XY').box(W - 2 * FRAME, y1 - y0, T + 2, centered=False)
                   .edges('|Z').fillet(3).translate((FRAME, yv(y1), -1)))
            body = body.cut(win)
        return body

    labels = [(n, x + (7 if x < W / 2 else -7) if y > 20 else x, y if y > 20 else y + 6, 2.5) for n, x, y in HOLES]
    labels += [(n, x + 5.5, y, 2.5) for n, x, y in SCREWS]
    labels += [(n, x1 + 5 if x0 < W / 2 else x0 - 5, (y0 + y1) / 2, 2.5) for n, x0, y0, x1, y1 in CUTS]
    labels += [(f'{n} {len(r1) + len(r2) + len(r3)}', W - fr - s * PITCH / 2, ROW_Y[2] + 4.5, 2.5)
               for n, fr, s, r1, r2, r3 in GROUPS]
    labels += [('CONNECTOR EDGE / COMPONENT SIDE UP', W / 2, 30, 3.5),
               ('MCM outline check v17', W / 2, 75, 4.5), ('50 mm', W / 2, 90, 2.5)]
    for s, x, y, size in labels:
        txt = (cq.Workplane('XY').workplane(offset=T - ENGRAVE)
               .text(s, size, ENGRAVE + 0.01, fontPath=FONT, halign='center', valign='center', combine=False)
               .translate((x, yv(y), 0)))
        body = body.cut(txt)
    # 50 mm scale bar with 10 mm ticks, to check the print scale
    bar = cq.Workplane('XY').box(50, 1, ENGRAVE + 0.01, centered=False).translate((W / 2 - 25, yv(85), T - ENGRAVE))
    for t in range(0, 51, 10):
        bar = bar.union(cq.Workplane('XY').box(0.6, 3, ENGRAVE + 0.01, centered=False)
                        .translate((W / 2 - 25 + t - 0.3, yv(85) - 2, T - ENGRAVE)))
    return body.cut(bar)


def write_fcstd(shape, path, label):
    """Minimal FreeCAD document: one Part::Feature holding the B-rep."""
    brep = path.with_suffix('.brp')
    BRepTools.Write_s(shape.wrapped, str(brep))
    doc = f"""<?xml version='1.0' encoding='utf-8'?>
<Document SchemaVersion="4" ProgramVersion="1.0" FileVersion="1">
    <Properties Count="1">
        <Property name="Label" type="App::PropertyString"><String value="{label}"/></Property>
    </Properties>
    <Objects Count="1" Dependencies="1">
        <Object type="Part::Feature" name="Plate" id="1" />
    </Objects>
    <ObjectData Count="1">
        <Object name="Plate">
            <Properties Count="2">
                <Property name="Label" type="App::PropertyString"><String value="{label}"/></Property>
                <Property name="Shape" type="Part::PropertyPartShape"><Part file="PartShape.brp"/></Property>
            </Properties>
        </Object>
    </ObjectData>
</Document>
"""
    with zipfile.ZipFile(path, 'w', zipfile.ZIP_DEFLATED) as z:
        z.writestr('Document.xml', doc)
        z.write(brep, 'PartShape.brp')
    brep.unlink()


if __name__ == '__main__':
    out = Path(__file__).with_name('mcm_outline_check')
    n_pins = len(pins())
    assert n_pins == 108, n_pins   # A 31 + B 24 + C 22 + E 31, as in the connector tables
    model = plate()
    shape = model.val()
    cq.exporters.export(model, str(out.with_suffix('.step')))
    cq.exporters.export(model, str(out.with_suffix('.stl')), tolerance=0.01, angularTolerance=0.1)
    cq.exporters.export(model, str(out.with_suffix('.3mf')), tolerance=0.01, angularTolerance=0.1)
    cq.exporters.export(model, str(out.with_suffix('.svg')),
                        opt={'projectionDir': (0, 0, 1), 'showHidden': False, 'width': 900, 'height': 900})
    write_fcstd(shape, out.with_suffix('.FCStd'), 'MCM outline check')
    write_geometry(Path(__file__).with_name('mcm_geometry.csv'))
    print(f'{n_pins} pins, volume {shape.Volume():.0f} mm3, valid {shape.isValid()}')
