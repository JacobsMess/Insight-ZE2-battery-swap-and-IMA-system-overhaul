// Reference runner for the overrides, used by tools/insight-live/tests to check the simulator's Python copy.
// argv: on soc_on in_lo in_hi out_lo out_hi lim_on max min req_on gain
// stdin lines: <from_mcm 0|1> <id hex> <data hex> <now_us>    stdout: <data hex> <changed 0|1>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rewrite.h"

int main(int argc, char **argv)
{
    if (argc != 12) {
        fprintf(stderr, "usage: rewrite_cli on soc_on in_lo in_hi out_lo out_hi lim_on max min req_on gain\n");
        return 2;
    }
    rewrite_cfg_t c = {
        .on = atoi(argv[1]), .soc_on = atoi(argv[2]), .soc_in_lo = (uint16_t)atoi(argv[3]),
        .soc_in_hi = (uint16_t)atoi(argv[4]), .soc_out_lo = (uint16_t)atoi(argv[5]),
        .soc_out_hi = (uint16_t)atoi(argv[6]), .lim_on = atoi(argv[7]), .lim_max = (int16_t)atoi(argv[8]),
        .lim_min = (int16_t)atoi(argv[9]), .req_on = atoi(argv[10]), .req_gain = (uint16_t)atoi(argv[11]),
    };
    rewrite_state_t st = {0};
    int from_mcm;
    unsigned id;
    char hex[17];
    unsigned long now;
    while (scanf("%d %x %16s %lu", &from_mcm, &id, hex, &now) == 4) {
        can_frame_t f = {.id = id, .len = (uint8_t)(strlen(hex) / 2)};
        for (int i = 0; i < f.len; i++) {
            unsigned b;
            sscanf(hex + 2 * i, "%2x", &b);
            f.data[i] = (uint8_t)b;
        }
        int changed = rewrite_frame(&c, &st, &f, from_mcm, (uint32_t)now);
        for (int i = 0; i < f.len; i++) {
            printf("%02X", f.data[i]);
        }
        printf(" %d\n", changed);
    }
    return 0;
}
