#include "mouse.h"
#include "ps2.h"
#include "vga.h"
#include "io.h"

void mouse_init(void) {
    /* Enable mouse streaming */
    ps2_write_mouse(0xF4);

    /* Read ACK (0xFA) */
    ps2_read_data();
}

void mouse_irq(void) {
    /* MUST read data or IRQs will stop */
    uint8_t data = ps2_read_data();
    (void)data;

    vga_putc('M', 0x0C);
}
