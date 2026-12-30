// CAN frames for the Wi-Fi module in GVRET form, with a checksum added for the link. Text log lines share the link: they start outside a
// frame and never contain 0xF1, the byte every frame starts with.
#pragma once
#include "can.h"

#define GVRET_MAX 20
int gvret_frame(const can_t *f, uint8_t *out);   // returns the length
