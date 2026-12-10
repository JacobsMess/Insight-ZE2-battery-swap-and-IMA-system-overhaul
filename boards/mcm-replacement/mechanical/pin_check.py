"""Connector pin-spacing check strip: the front band of mcm_outline.py only (pins, screws, side edges).

Same geometry source as the full plate, so whatever this strip proves carries straight over.
    python3 pin_check.py          # writes pin_check.{step,3mf,FCStd}
"""
from pathlib import Path

import cadquery as cq

import mcm_outline as m

DEPTH = m.ROW_Y[2] + 3.0         # front edge to just past the bottom row
T = 0.9


def strip():
    yv = lambda y: DEPTH - y
    body = cq.Workplane('XY').box(m.W, DEPTH, T, centered=False)
    for _, x0, y0, x1, y1 in m.CUTS:          # keep any edge cut-out that reaches into the band
        if y0 < DEPTH:
            y1 = min(y1, DEPTH + 1)
            body = body.cut(cq.Workplane('XY').box(x1 - x0, y1 - y0, T + 2, centered=False)
                            .translate((x0, yv(y1), -1)))
    body = body.edges('|Z').fillet(m.CORNER_R)
    holes = [(x, y, m.SCREW_D) for _, x, y in m.SCREWS] + [(x, y, m.PIN_D) for x, y in m.pins()]
    for x, y, d in holes:
        body = body.cut(cq.Workplane('XY').circle(d / 2).extrude(T + 2).translate((x, yv(y), -1)))
    return body


if __name__ == '__main__':
    out = Path(__file__).with_name('pin_check')
    model = strip()
    shape = model.val()
    cq.exporters.export(model, str(out.with_suffix('.step')))
    cq.exporters.export(model, str(out.with_suffix('.3mf')), tolerance=0.01, angularTolerance=0.1)
    m.write_fcstd(shape, out.with_suffix('.FCStd'), 'MCM pin check')
    bb = shape.BoundingBox()
    print(f'{len(m.pins())} pins, {bb.xlen:.1f} x {bb.ylen:.1f} x {bb.zlen:.1f} mm, '
          f'volume {shape.Volume():.0f} mm3, valid {shape.isValid()}')
