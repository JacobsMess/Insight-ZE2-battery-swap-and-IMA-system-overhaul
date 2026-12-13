// Reference runner for the overrides, used by tools/insight-live's tests to check the Python copy byte for byte.
// argv: on soc_on in_lo out_lo knee slew lim_on max min req_on gain evc_on target cap soc_floor
// stdin lines: <from_mcm 0|1> <id hex> <data hex> <now_us> <brake_released 0|1> <host_us> <evc_target>
// stdout: <data hex> <changed 0|1> <evc_state> <evc_why>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rewrite.h"

int main(int argc, char **argv)
{
    if (argc != 16) {
        fprintf(stderr, "usage: rewrite_cli on soc_on in_lo out_lo knee slew lim_on max min req_on gain "
                        "evc_on target cap soc_floor\n");
        return 2;
    }
    rewrite_cfg_t c = {
        .on = atoi(argv[1]), .soc_on = atoi(argv[2]), .soc_in_lo = (uint16_t)atoi(argv[3]),
        .soc_out_lo = (uint16_t)atoi(argv[4]), .soc_knee = (uint16_t)atoi(argv[5]),
        .soc_slew = (uint16_t)atoi(argv[6]), .lim_on = atoi(argv[7]), .lim_max = (int16_t)atoi(argv[8]),
        .lim_min = (int16_t)atoi(argv[9]), .req_on = atoi(argv[10]), .req_gain = (uint16_t)atoi(argv[11]),
        .evc_on = atoi(argv[12]), .evc_target = (int16_t)atoi(argv[13]), .evc_cap = (int16_t)atoi(argv[14]),
        .evc_soc_floor = (uint16_t)atoi(argv[15]),
    };
    rewrite_state_t st = {0};
    int from_mcm, brake_ok, target;
    unsigned id;
    char hex[17];
    unsigned long now, host;
    while (scanf("%d %x %16s %lu %d %lu %d", &from_mcm, &id, hex, &now, &brake_ok, &host, &target) == 7) {
        can_frame_t f = {.id = id, .len = (uint8_t)(strlen(hex) / 2)};
        for (int i = 0; i < f.len; i++) {
            unsigned b;
            sscanf(hex + 2 * i, "%2x", &b);
            f.data[i] = (uint8_t)b;
        }
        c.host_us = (uint32_t)host;
        c.evc_target = (int16_t)target;
        st.brake_released = brake_ok;
        int changed = rewrite_frame(&c, &st, &f, from_mcm, (uint32_t)now);
        for (int i = 0; i < f.len; i++) {
            printf("%02X", f.data[i]);
        }
        printf(" %d %d %d\n", changed, st.evc_state, st.evc_why);
    }
    return 0;
}
