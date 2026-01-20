// CMOS (Complementary Metal-Oxide Semiconductor) in PC architecture refers to a small battery-backed memory area on the motherboard that stores system configuration and real-time clock data.

#include <cmos.h>
#include <io.h>
#include <stdint.h>

uint8_t cmos_read(uint8_t reg) {
    outb(0x70, reg | 0x80); // disable NMI
    return inb(0x71);
}

int cmos_is_updating(void) {
    return cmos_read(0x0A) & 0x80;
}