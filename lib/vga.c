#include "stdint.h"
#include "vga.h"

volatile uint16_t* vga = (uint16_t*)0xB8000;
uint8_t vga_row = 0;
uint8_t vga_col = 0;

/* ---------------- VGA helpers ---------------- */

void vga_putc(char c, uint8_t color) {
    if (c == '\b') {
        if (vga_col > 0) {
            vga_col--;
            vga[vga_row * 80 + vga_col] = (color << 8) | ' ';
        }
        return;
    }

    if (c == '\n') {
        vga_col = 0;
        vga_row++;
        return;
    }

    vga[vga_row * 80 + vga_col] = (color << 8) | c;
    vga_col++;

    if (vga_col >= 80) {
        vga_col = 0;
        vga_row++;
    }
}

void vga_print(const char* s, uint8_t colour) {
    while (*s) {
        vga_putc(*s++, colour);
    }
}

void vga_print_2d(uint8_t n, uint8_t colour) {
    vga_putc('0' + (n / 10), colour);
    vga_putc('0' + (n % 10), colour);
}

void vga_clear(uint8_t color) {
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 80; x++) {
            vga[y * 80 + x] = (color << 8) | ' ';
        }
    }

    vga_row = 0;
    vga_col = 0;
}

/* --------------------------------------------- */