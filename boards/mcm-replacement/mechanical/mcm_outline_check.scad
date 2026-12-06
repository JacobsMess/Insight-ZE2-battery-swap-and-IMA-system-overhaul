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
// front-left corner. N2 is J's caliper figure: 46 long, starting 75.5 from the connector edge.
CUTS = [
  [0,     0,      1,     5    ],  // N1 front-left step, 5 x 1
  [W - 6, 75.5,   W,     121.5],  // N2 right side notch, 46 x 6 (calipers)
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
  ["H4", W - 4, 27.5 ],   // right: 27.5 from the connector edge (calipers)
  ["H5", W - 4, 72   ],   // right: H4 + 44.5 (sketch), just short of N2
  ["H6", W - 4, 136  ],   // right: H5 + 64 (calipers)
  ["H7", 65,    L - 4],   // back edge: 65 from the left edge
];

// --- connector: screws from the solder side, and pins ---------------------------------------------
SCREW_D = 3.5;
SCREWS = [["S1", 24, 6], ["S2", 69, 6], ["S3", 134, 6]];   // sketch: 24 / 45 / 65 from the left, 6 in

// Pins: row patterns from the solder-side photos (2026-12-06); group positions and pitch from calipers:
// row 2 of A spans 27.5 (11 P), row-2 ends nearest the right edge (component side) at 10.7 / 44 / 70.5 / 113
// for A / B / C / E, and A's 7-pin row-3 run spans 18.8. Order right to left A, B, C, E (31, 24, 22, 31 pins,
// matching the connector tables). Positions in units of P from each group's leftmost row-2 pin.
PITCH  = 2.5;
PIN_D  = 1.6;                       // clearance over ~0.64 mm square pins
ROW_Y  = [10.7, 14.5, 18.2];        // row 1 nearest the connector edge
W3 = 18.8 / 6 / PITCH;              // wide row-3 spacing, in P
ROW3_AE = concat([0.12, 1.35], [for (i = [6 : -1 : 0]) 10.96 - i * W3]);
FULL12  = [0:11];
// [name, x of leftmost row-2 pin, row1, row2, row3]  (x = W - caliper figure - row-2 span)
GROUPS = [
  ["E 31", W - 113  - 11 * PITCH, [0,1,2,3,4,6,7,9,10,11], FULL12, ROW3_AE],
  ["C 22", W - 70.5 - 7  * PITCH, [0,1,3,4,5,6,7],         [0:7],  [0,1,2,3,4,6,7]],
  ["B 24", W - 44   - 8  * PITCH, [0,1,2,3,4,6,7,8],       [0:8],  [0, 1.13, 3.27, 4.45, 5.74, 6.92, 8.02]],
  ["A 31", W - 10.7 - 11 * PITCH, [0,1,2,3,4,6,7,9,10,11], FULL12, ROW3_AE],
];

function Y(y) = L - y;

module label(s, x, y, size = 2.5)
  translate([x, Y(y), T - ENGR]) linear_extrude(ENGR + 0.01)
    text(s, size = size, font = "Liberation Sans:style=Bold", halign = "center", valign = "center");

difference() {
  cube([W, L, T]);
  for (c = CUTS) translate([c[0], Y(c[3]), -1]) cube([c[2] - c[0], c[3] - c[1], T + 2]);
  for (h = HOLES)  translate([h[1], Y(h[2]), -1]) cylinder(d = HOLE_D,  h = T + 2, $fn = 40);
  for (s = SCREWS) translate([s[1], Y(s[2]), -1]) cylinder(d = SCREW_D, h = T + 2, $fn = 40);
  for (g = GROUPS, r = [0 : 2], c = g[2 + r])
    translate([g[1] + c * PITCH, Y(ROW_Y[r]), -1]) cylinder(d = PIN_D, h = T + 2, $fn = 16);

  // labels: holes, screws, cut-outs, pin columns every 5, orientation
  for (h = HOLES)  label(h[0], h[1] + (h[2] < 20 ? 0 : h[1] < W / 2 ? 7 : -7), h[2] + (h[2] < 20 ? 6 : 0));
  for (s = SCREWS) label(s[0], s[1] + 5.5, s[2]);
  for (i = [0 : len(CUTS) - 1]) let(c = CUTS[i])
    label(CUT_NAMES[i], (c[0] < W / 2 ? c[2] + 5 : c[0] - 5), (c[1] + c[3]) / 2);
  for (g = GROUPS) label(g[0], g[1] + 5 * PITCH, ROW_Y[2] + 4, 2.2);
  label("CONNECTOR EDGE  /  COMPONENT SIDE UP", W / 2, 27, 3.5);
  label("MCM outline check v5 (calipers + photos)", W / 2, 75, 4);
  // 50 mm scale bar for checking print scaling
  translate([W / 2 - 25, Y(85), T - ENGR]) cube([50, 1, ENGR + 0.01]);
  for (t = [0 : 10 : 50]) translate([W / 2 - 25 + t - 0.3, Y(85) - 2, T - ENGR]) cube([0.6, 3, ENGR + 0.01]);
  label("50 mm", W / 2, 90, 2.5);
}
