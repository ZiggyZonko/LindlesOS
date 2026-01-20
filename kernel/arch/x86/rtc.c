#include "rtc.h"
#include "cmos.h"
#include <stdint.h>
#include <stddef.h>

// seperating BCD (Binary-Coded Decimal) to binary conversion into its own function for clarity
static uint8_t bcd_to_bin(uint8_t bcd) {
    return (bcd & 0x0F) + ((bcd >> 4) * 10);
}

void rtc_read(struct rtc_time* t) {
    while(cmos_is_updating());

    uint8_t regB = cmos_read(0x0B);

    // defining which registers to read from CMOS to which data / fields of struct.
    t-> sec = cmos_read(0x00);
    t-> min = cmos_read(0x02);
    t-> hour = cmos_read(0x04);
    t-> day = cmos_read(0x07);
    t-> month = cmos_read(0x08);
    t-> year = cmos_read(0x09);

    // transforming from BCD to binary if necessary
    if(!(regB & 0x04)) {
        t-> sec = bcd_to_bin(t-> sec);
        t-> min = bcd_to_bin(t-> min);
        t-> hour = bcd_to_bin(t-> hour);
        t-> day = bcd_to_bin(t-> day);
        t-> month = bcd_to_bin(t-> month);
        t-> year = bcd_to_bin(t-> year);
    }

    if (!(regB & 0x02) && (t-> hour & 0x80)) { // Checking for 12-hour vs 24-hour format
        t-> hour = ((t-> hour & 0x7F) + 12) % 24;
    }
}