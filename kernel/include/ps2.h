#pragma once
#include <stdint.h>

void ps2_init(void);
void ps2_write_mouse(uint8_t data);
uint8_t ps2_read_data(void);