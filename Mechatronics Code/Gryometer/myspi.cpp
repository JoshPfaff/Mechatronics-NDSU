#include "myspi.hpp"
#include <avr/io.h>

void InitSPI(void) {
    PORTB |= (1 << PB0) | (1 << PB1);  // Hardware SS high and SCK idle high
    DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2);
    DDRB &= ~(1 << PB3);               // MISO is an input
    SPSR = 0;
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << CPOL) | (1 << CPHA) | (1 << SPR1);
    // Mode 3, MSB first, 250 kHz at F_CPU = 16 MHz.
}

uint8_t transferSPI(uint8_t value) {
    SPDR = value;
    while (!(SPSR & (1 << SPIF))) {}
    return SPDR;
}
