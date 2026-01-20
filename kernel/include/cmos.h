#include <stdint.h>
#include <stddef.h>

#define CMOS_ADDRESS_PORT 0x70
#define CMOS_DATA_PORT    0x71

uint8_t cmos_read(uint8_t reg);
int cmos_is_updating(void);