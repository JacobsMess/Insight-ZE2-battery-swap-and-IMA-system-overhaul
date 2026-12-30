# The SavvyCAN server is the CAN logger's own code, built for three buses
set(logger "../../../../tools/insight-can-logger/main")
idf_component_register(
    SRCS "main.c" "link.c" "${logger}/gvret.c" "${logger}/net.c"
    INCLUDE_DIRS "." "${logger}"
    PRIV_REQUIRES driver esp_driver_uart esp_wifi esp_netif esp_event esp_timer nvs_flash lwip)
target_compile_definitions(${COMPONENT_LIB} PRIVATE GVRET_NUM_BUSES=3 WIFI_SSID="InsightVCU")
