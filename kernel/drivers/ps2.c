#include "ps2.h"
#include "io.h"

#define PS2_DATA    0x60
#define PS2_STATUS  0x64
#define PS2_CMD     0x64

static void ps2_wait_read(void) {
    while (!(inb(PS2_STATUS) & 1));
}

static void ps2_wait_write(void) {
    while (inb(PS2_STATUS) & 2);
}

uint8_t ps2_read_data(void) {
    ps2_wait_read();
    return inb(PS2_DATA);
}

void ps2_write_mouse(uint8_t data) {
    ps2_wait_write();
    outb(PS2_CMD, 0xD4);
    ps2_wait_write();
    outb(PS2_DATA, data);
}

void ps2_init(void) {
    /* Enable auxiliary device */
    ps2_wait_write();
    outb(PS2_CMD, 0xA8);

    /* Enable mouse IRQ in controller config */
    ps2_wait_write();
    outb(PS2_CMD, 0x20);
    ps2_wait_read();
    uint8_t status = inb(PS2_DATA);
    status |= 0x02; // enable mouse IRQ
    ps2_wait_write();
    outb(PS2_CMD, 0x60);
    ps2_wait_write();
    outb(PS2_DATA, status);
}