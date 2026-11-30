// Wi-Fi access point and the GVRET TCP server SavvyCAN connects to.
#pragma once
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

void net_start(QueueHandle_t frames);
bool net_client_connected(void);
