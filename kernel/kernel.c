#include <stdint.h>
#include <stddef.h>
#include "idt.h" 
#include "i8259.h"
#include "io.h"
#include "rtc.h"
#include "vga.h"
#include "keyboard.h"
#include "ps2.h"
#include "mouse.h"

void kernel_main(void) {

    /* ---- Initialize IDT ---- */
    idt_init();

    uint8_t colour = 0x02;

    const char* lines[] = {
        "  _      _           _ _              ____   _____ ",
        " | |    (_)         | | |            / __ \\ / ____|",
        " | |     _ _ __   __| | | ___  ___  | |  | | (___  ",
        " | |    | | '_ \\ / _` | |/ _ \\/ __| | |  | |\\___ \\ ",
        " | |____| | | | | (_| | |  __/\\__ \\ | |__| |____) |",
        " |______|_|_| |_|\\__,_|_|\\___||___/  \\____/|_____/ ",
        "",
        "",
        NULL
    };

    /* ---- Clear screen ---- */
    vga_clear(0x07);

    /* ---- Print ASCII art (SAFE WAY) ---- */
    for (int i = 0; lines[i] != NULL; i++) {
        vga_print(lines[i], colour);
        vga_putc('\n', colour);
    }

    /* ---- PIC + IRQ ---- */
    i8259_remap(0x20, 0x28);

    /* Enable:
       IRQ0 (timer)
       IRQ1 (keyboard)
       IRQ12 (mouse)
    */
    outb(0x21, 0b11111001);
    outb(0xA1, 0b11101111);

    /* ---- Read RTC ---- */
    struct rtc_time t;
    rtc_read(&t);

    /* ---- Print RTC ---- */
    vga_print("GMT Time Read from RTC:\n", 0x0F);

    vga_print("Time: ", 0x0F);
    vga_print_2d(t.hour, 0x0F);
    vga_putc(':', 0x0F);
    vga_print_2d(t.min, 0x0F);
    vga_putc(':', 0x0F);
    vga_print_2d(t.sec, 0x0F);
    vga_putc('\n', 0x0F);

    vga_print("Date: ", 0x0F);
    vga_print_2d(t.day, 0x0F);
    vga_putc('/', 0x0F);
    vga_print_2d(t.month, 0x0F);
    vga_putc('/', 0x0F);
    vga_print("20", 0x0F);
    vga_print_2d(t.year, 0x0F);

    /* Blank line before input */
    vga_putc('\n', 0x0F);
    vga_putc('\n', 0x0F);

    /* ---- Init input devices ---- */
    ps2_init();
    mouse_init();

    /* ---- Enable interrupts ---- */
    __asm__ volatile("sti");

    /* ---- Idle loop ---- */
    for (;;) {
        __asm__ volatile("hlt");
    }
}