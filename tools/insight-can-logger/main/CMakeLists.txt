idf_component_register(
    SRCS "main.c" "can_capture.c" "mcp2515.c" "mcp2515_timing.c" "gvret.c" "net.c" "diag.c" "ctrl.c" "ctrl_net.c" "rewrite.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES driver esp_driver_uart vfs esp_wifi esp_netif esp_event esp_timer nvs_flash lwip)

# Bench loop test build: idf.py -DBENCH=1 -B build-bench build (transmits: bench only, never on the car)
if(BENCH)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE BENCH_LOOP_TEST=1)
endif()
