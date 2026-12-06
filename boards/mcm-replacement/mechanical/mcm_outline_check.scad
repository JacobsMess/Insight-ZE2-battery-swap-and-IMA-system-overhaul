// Honda Insight ZE2 MCM PCB: outline / hole / connector-pin check plate.
// Holes and connector screws from J's measured sketch (2026-12-06); pins and cut-out ends from photos (+/-2 mm).
// Print flat, component side up (labels readable). Flip it to check against the solder side / pins.
// Coordinates: x from the left edge along the connector (front) edge, y from the front edge into the board,
// as seen from the component side with the connector at the top. Y() maps them into OpenSCAD's y-up frame. All mm.
// Correct the numbers below from calipers and re-render; every feature is labelled on the plate.

T      = 1.6;      // plate thickness (same as a PCB)
ENGR   = 0.6;      // label engraving depth
W      = 153;      // along the connector edge
L      = 150;      // front to back

// --- outline cut-outs: [x0, y0, x1, y1] rectangles removed from the board -------------------------
// Ends scaled off the sketch (2026-12-06) between the dimensioned holes. The sketch puts the 5 x 1 step at the
// front-left corner. N2 sits between the H5 and H6 tabs, which are 44.5 apart, so it comes out ~32 long, not the
// 46 first measured: one of the two is off.
CUTS = [
  [0,     0,      1,     5    ],  // N1 front-left step, 5 x 1
  [W - 6, 83,     W,     115  ],  // N2 right side notch, 6 deep: from the H5 tab to the H6 tab (sketch)
  [W - 6, L - 8,  W,     L    ],  // N3 back-right corner, 8 x 6
  [0,     L - 8,  6,     L    ],  // N4 back-left corner, 8 x 6
  [0,     35.5,   1,     77.5 ],  // N5 left, 42 x 1, between H1 and H2 (sketch)
  [0,     91,     1,     126  ],  // N6 left, 35 x 1, between H2 and H3 (sketch)
];
CUT_NAMES = ["N1", "N2", "N3", "N4", "N5", "N6"];

// --- mounting holes: [name, x, y], from the measured sketch (2026-12-06), all 4 mm from their edge ------
HOLE_D = 4.0;
HOLES = [
  ["H1", 4,     27.5 ],   // left: 27.5 from the connector edge
  ["H2", 4,     83.5 ],   // left: +56
  ["H3", 4,     133.5],   // left: +50 (sketch figure partly overwritten: 50 or 53)
  ["H4", W - 4, 15   ],   // right: 150 - 26.5 - 44.5 - 64
  ["H5", W - 4, 79   ],   // right: +64
  ["H6", W - 4, 123.5],   // right: +44.5, 26.5 from the back edge
  ["H7", 65,    L - 4],   // back edge: 65 from the left edge
];

// --- connector: screws from the solder side, and pins ---------------------------------------------
SCREW_D = 3.5;
SCREWS = [["S1", 24, 6], ["S2", 69, 6], ["S3", 134, 6]];   // sketch: 24 / 45 / 65 from the left, 6 in

PITCH  = 2.54;
PIN_X0 = 1.06;                      // x of grid column 0
PIN_D  = 1.6;                       // clearance over ~0.64 mm square pins
ROW_Y  = [10.7, 10.7 + PITCH, 10.7 + 2 * PITCH];   // row 1 seen in the photo; rows 2-3 assumed
// grid columns with a pin in row 1 (from the underside photo); gaps are empty positions
COLS = [3,4,5,6,7,9,10,12,13,14, 24,25,27,28,29,30,31, 34,35,36,37,38,40,41,42,
        44,45,46,47,48,50,51,53,54,55];

function Y(y) = L - y;

module label(s, x, y, size = 2.5)
  translate([x, Y(y), T - ENGR]) linear_extrude(ENGR + 0.01)
    text(s, size = size, font = "Liberation Sans:style=Bold", halign = "center", valign = "center");

difference() {
  cube([W, L, T]);
  for (c = CUTS) translate([c[0], Y(c[3]), -1]) cube([c[2] - c[0], c[3] - c[1], T + 2]);
  for (h = HOLES)  translate([h[1], Y(h[2]), -1]) cylinder(d = HOLE_D,  h = T + 2, $fn = 40);
  for (s = SCREWS) translate([s[1], Y(s[2]), -1]) cylinder(d = SCREW_D, h = T + 2, $fn = 40);
  for (r = [0 : len(ROW_Y) - 1], c = COLS)
    translate([PIN_X0 + c * PITCH, Y(ROW_Y[r]), -1]) cylinder(d = PIN_D, h = T + 2, $fn = 16);

  // labels: holes, screws, cut-outs, pin columns every 5, orientation
  for (h = HOLES)  label(h[0], h[1] + (h[2] < 20 ? 0 : h[1] < W / 2 ? 7 : -7), h[2] + (h[2] < 20 ? 6 : 0));
  for (s = SCREWS) label(s[0], s[1] + 5.5, s[2]);
  for (i = [0 : len(CUTS) - 1]) let(c = CUTS[i])
    label(CUT_NAMES[i], (c[0] < W / 2 ? c[2] + 5 : c[0] - 5), (c[1] + c[3]) / 2);
  for (c = [0 : 5 : 55]) label(str(c), PIN_X0 + c * PITCH, ROW_Y[2] + 4, 1.8);
  label("CONNECTOR EDGE  /  COMPONENT SIDE UP", W / 2, 27, 3.5);
  label("MCM outline check v3 (sketch + photos)", W / 2, 75, 4);
  // 50 mm scale bar for checking print scaling
  translate([W / 2 - 25, Y(85), T - ENGR]) cube([50, 1, ENGR + 0.01]);
  for (t = [0 : 10 : 50]) translate([W / 2 - 25 + t - 0.3, Y(85) - 2, T - ENGR]) cube([0.6, 3, ENGR + 0.01]);
  label("50 mm", W / 2, 90, 2.5);
}
