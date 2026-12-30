# CAN driver from the logger, Captur code from the VCU
set(repo "../../../..")
set(logger "${repo}/tools/insight-can-logger/main")
idf_component_register(
    SRCS "main.c" "../../src/pack_can.c" "../../src/translator.c" "${repo}/firmware/vcu/src/captur.c"
         "${logger}/mcp2515.c" "${logger}/mcp2515_timing.c"
    INCLUDE_DIRS "${logger}" "../../src" "${repo}/firmware/vcu/src"
    PRIV_REQUIRES driver esp_timer)
