#ifndef I8259_H
#define I8259_H

#include <stdint.h>

void i8259_remap(uint8_t master_offset, uint8_t slave_offset);
void i8259_send_eoi(uint8_t irq);
void i8259_disable(void);

#endif