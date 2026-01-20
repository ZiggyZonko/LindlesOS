// Defining structures and functions for the Interrupt Descriptor Table (IDT)

#include <stdint.h>
#ifndef IDT_H
#define IDT_H

#pragma once

//8 Bytes of idt_entry config.
struct idt_entry {
    uint16_t offset_low; // 2 bytes
    uint16_t selector; // 2 bytes
    uint8_t  zero; // 1 byte 
    uint8_t type_attr; // 1 byte
    uint16_t offset_high; // 2 bytes
} __attribute__((packed));

//Pointer structure for the idt. ~ 6 bytes.
struct idt_ptr {
    uint16_t limit; // 2 bytes
    uint32_t base; // 4 bytes
} __attribute__((packed));

void idt_init(void);
void idt_set_gate(uint8_t n, uint32_t handler);

#endif