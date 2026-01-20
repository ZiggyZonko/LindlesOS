// ==========================
// Interrupt Descriptor Table
// ==========================

#include "idt.h"
#include "i8259.h"
#define IDT_ENTRIES 256
#include "vga.h"

//looking for asm func
extern void isr0(void);
extern void isr6(void);
extern void isr13(void);
extern void irq0(void);
extern void irq1(void);
extern void irq12(void);

static struct idt_entry idt[IDT_ENTRIES]; // defining the actual IDT ~ 256 entries in RAM
static struct idt_ptr idt_reg;

void idt_set_gate(uint8_t n, uint32_t handler) {
    idt[n].offset_low = handler & 0xFFFF; //lower 16 bits of handler address
    idt[n].selector = 0x08; //kernel binary placement
    idt[n].zero = 0;
    idt[n].type_attr = 0x8E; //interrupt gate, present, ring 0
    idt[n].offset_high = (handler >> 16) & 0xFFFF;
}

//func to load the descriptor table ~ loads cpu hidden register called IDTR containing base address + size of idt.
static inline void lidt(struct idt_ptr* idt_reg) {
    __asm__ __volatile__ ("lidt (%0)" : : "r" (idt_reg));
}

void idt_init(void) {
    idt_reg.limit = (sizeof(struct idt_entry) * IDT_ENTRIES) - 1; // 2048 - 1 = 2047 bytes.
    idt_reg.base = (uint32_t)&idt; // program knows where idt starts in mem

    //zero out the IDT
    for (int i = 0; i < IDT_ENTRIES; i++) {
        idt_set_gate(i, 0);
    }

    //set specific ISRs here
    idt_set_gate(0, (uint32_t)isr0);
    idt_set_gate(6, (uint32_t)isr6);
    idt_set_gate(13, (uint32_t)isr13);
    idt_set_gate(32, (uint32_t)irq0); //timer IRQ
    idt_set_gate(33, (uint32_t)irq1); //keyboard IRQ
    idt_set_gate(44, (uint32_t)irq12); //mouse IRQ

    vga_print("IDT Initialized Successfully\n", 0x0F);

    lidt(&idt_reg); //load the IDT
}