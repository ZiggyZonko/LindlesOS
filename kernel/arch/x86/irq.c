#include <stdint.h>
#include <stddef.h>
#include "i8259.h"
#include "irq.h"
#include "vga.h"
#include "keyboard.h"
#include "io.h"
#include "mouse.h"

// ---- IRQ Handler ---- -//
void irq_handler(uint32_t int_no, uint32_t err_code) {
    (void)err_code;

    uint8_t irq_no = int_no - 32; // IRQs start from interrupt vector 32
    static volatile uint32_t ticks = 0;

    switch(irq_no) {
        case 0: // Timer IRQ
            ticks++;
            if (ticks % 100 == 0) {
                vga_putc('T', 0x0A);
            }
            break;
        case 1: // Keyboard IRQ
            keyboard_handler();
            break;
        case 12: // Mouse IRQ
            mouse_irq();
            break;
        default:
            break;
    }

    i8259_send_eoi(irq_no);
}