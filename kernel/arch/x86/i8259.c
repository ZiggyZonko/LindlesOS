#include <stdint.h>
#include "i8259.h"
#include "io.h"
#include "picaddress.h"

void i8259_remap(uint8_t master_offset, uint8_t slave_offset) {
    uint8_t master_mask = inb(PIC1_DATA); // define master vectors offset
    uint8_t slave_mask  = inb(PIC2_DATA); // define slave vectors offset

    outb(PIC1, 0x11); // starts the initialization sequence (in cascade mode) ~ ICW 1
    outb(PIC2, 0x11);

    outb(PIC1_DATA, master_offset); // set vector offset for master PIC ~ ICW 2
    outb(PIC2_DATA, slave_offset); // set vector offset for slave PIC

    outb(PIC1_DATA, 0x04); // tell Master PIC that there is a slave PIC at IRQ2 (0000 0100)
    outb(PIC2_DATA, 0x02); // tell Slave PIC its cascade identity (0000 0010)

    outb(PIC1_DATA, 0x01); // set both PICs to 8086/88 (MCS-80/85) mode
    outb(PIC2_DATA, 0x01); // same for slave PIC

    outb(PIC1_DATA, 0); // restore saved masks
    outb(PIC2_DATA, 0);
}

void i8259_send_eoi(uint8_t irq) {
    if (irq >= 8)
        outb(PIC2_COMMAND, PIC1); // Slave PIC EOI

    outb(PIC1_COMMAND, PIC1);     // Master PIC EOI
}

void i8259_disable(void) {
    outb(PIC1_DATA, 0xff);
    outb(PIC2_DATA, 0xff);
}