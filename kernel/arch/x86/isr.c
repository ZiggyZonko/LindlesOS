// Handles interrupt service routines and decides what to do on exceptions ;

#include <stdint.h>
#include "isr.h"

void isr_handler(uint32_t int_no, uint32_t err_code) {
    (void)err_code;
    volatile uint16_t* vga = (volatile uint16_t*)0xB8000;

    const char* msg = "UNKNOWN EXCEPTION";
    if (int_no == 0) msg = "ISR0 DB0";
    else if (int_no == 6) msg = "ISR6 INVALID OPCODE";
    else if (int_no == 13) msg = "ISR13 GPF";

    for (int i = 0; msg[i]; i++)
        vga[i] = (0x4F << 8) | msg[i];
}

