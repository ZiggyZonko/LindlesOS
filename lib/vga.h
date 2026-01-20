#pragma once
#include <stdint.h>

extern volatile uint16_t* vga;
extern uint8_t vga_row;
extern uint8_t vga_col;

void vga_putc(char c, uint8_t color);
void vga_print(const char* str, uint8_t color);
void vga_print_2d(uint8_t value, uint8_t color);
void vga_clear(uint8_t color);