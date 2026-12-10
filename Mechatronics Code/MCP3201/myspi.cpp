#include "myspi.hpp"
#include <avr/io.h>

uint8_t readSPI(void) {
    SPDR = 0x00;  // Send a dummy byte to generate eight clock pulses.
    while (!(SPSR & (1 << SPIF))) {}
    return SPDR;
}
