// GUI control port: TCP 2323 plus the USB serial console (protocol in ctrl.h).
#pragma once
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

// Before capture starts: serial output lock, crystal storage.
void ctrl_net_init(void);

// After Wi-Fi is up: start the control task.
void ctrl_net_start(QueueHandle_t ctrl_q);

// Stored setting ("mode", "osc"), or dflt.
uint32_t ctrl_setting(const char *key, uint32_t dflt);
