idf_component_register(
    SRCS "main.c" "can_capture.c" "mcp2515.c" "mcp2515_timing.c" "gvret.c" "net.c" "diag.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES driver esp_wifi esp_netif esp_event esp_timer nvs_flash lwip)
