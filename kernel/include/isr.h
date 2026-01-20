// Defining structures and functions for Interrupt Service Routines (ISRs)

#ifndef ISR_H
#define ISR_H

#include <stdint.h>

/* C-level ISR handler */
void isr_handler(uint32_t int_no, uint32_t err_code);

/* Assembly ISR */
extern void isr0(void);
extern void isr6(void);
extern void isr13(void);

#endif
