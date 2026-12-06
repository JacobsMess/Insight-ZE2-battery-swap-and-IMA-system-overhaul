// Honda Insight ZE2 MCM PCB: outline / hole / connector-pin check plate (draft from photos, +/-3 mm).
// Print flat, component side up (labels readable). Flip it to check against the solder side / pins.
// Coordinates: x from the left edge along the connector (front) edge, y from the front edge into the board,
// as seen from the component side with the connector at the top. Y() maps them into OpenSCAD's y-up frame. All mm.
// Correct the numbers below from calipers and re-render; every feature is labelled on the plate.

T      = 1.6;      // plate thickness (same as a PCB)
ENGR   = 0.6;      // label engraving depth
W      = 153;      // along the connector edge
L      = 150;      // front to back

// --- outline cut-outs: [x0, y0, x1, y1] rectangles removed from the board -------------------------
CUTS = [
  [W - 1, 0,      W,     5    ],  // N1 top-right, 5 x 1
  [W - 6, 70,     W,     116  ],  // N2 right side, 46 x 6
  [W - 6, L - 8,  W,     L    ],  // N3 back-right corner, 8 x 6
  [0,     L - 8,  6,     L    ],  // N4 back-left corner, 8 x 6
  [0,     35.8,   1,     77.8 ],  // N5 left upper, 42 x 1
  [0,     92.5,   1,     127.5],  // N6 left lower, 35 x 1
];
CUT_NAMES = ["N1", "N2", "N3", "N4", "N5", "N6"];

// --- mounting holes: [name, x, y] --------------------------------------------------------------------
HOLE_D = 3.3;
HOLES = [
  ["H1", 3.3,   27.5 ],   // left, front
  ["H2", 3.6,   84.6 ],   // left, between the two 1 mm recesses
  ["H3", 3.6,   136.7],   // left, back tab
  ["H4", 149.4, 24   ],   // right, front
  ["H5", 149.4, 66   ],   // right, just above N2
  ["H6", 149.4, 132  ],   // right, back tab
  ["H7", 74,    146.2],   // back edge, middle
];

// --- connector: screws from the solder side, and pins ---------------------------------------------
SCREW_D = 3.5;
SCREWS = [["S1", 19.1, 5.9], ["S2", 85.4, 5.9], ["S3", 131.0, 5.9]];

PITCH  = 2.54;
PIN_X0 = 2.08;                      // x of grid column 0
PIN_D  = 1.6;                       // clearance over ~0.64 mm square pins
ROW_Y  = [10.7, 10.7 + PITCH, 10.7 + 2 * PITCH];   // row 1 seen in the photo; rows 2-3 assumed
// grid columns with a pin in row 1 (from the underside photo); gaps are empty positions
COLS = [4, 5, 6, 8, 9, 11, 12, 13, 14, 15, 17, 18, 19, 21, 22, 23, 24, 25, 28, 29, 30, 31, 32, 34, 35, 45, 46, 47, 49, 50, 52, 53, 54, 55, 56];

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
  for (h = HOLES)  label(h[0], h[1] + (h[1] < W / 2 ? 7 : -7), h[2]);
  for (s = SCREWS) label(s[0], s[1] + 5.5, s[2]);
  for (i = [0 : len(CUTS) - 1]) let(c = CUTS[i])
    label(CUT_NAMES[i], (c[0] < W / 2 ? c[2] + 5 : c[0] - 5), (c[1] + c[3]) / 2);
  for (c = [0 : 5 : 55]) label(str(c), PIN_X0 + c * PITCH, ROW_Y[2] + 4, 1.8);
  label("CONNECTOR EDGE  /  COMPONENT SIDE UP", W / 2, 27, 3.5);
  label("MCM outline check v2 (from photos)", W / 2, 75, 4);
  // 50 mm scale bar for checking print scaling
  translate([W / 2 - 25, Y(85), T - ENGR]) cube([50, 1, ENGR + 0.01]);
  for (t = [0 : 10 : 50]) translate([W / 2 - 25 + t - 0.3, Y(85) - 2, T - ENGR]) cube([0.6, 3, ENGR + 0.01]);
  label("50 mm", W / 2, 90, 2.5);
}
