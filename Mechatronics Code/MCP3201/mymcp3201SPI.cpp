#include "mymcp3201SPI.hpp"
#include "myspi.hpp"
#include <avr/io.h>

void InitSPI_MCP3201(void) {
    PORTA |= (1 << PA7);  // ADC chip select idles high.
    DDRA |= (1 << PA7);
    PORTB |= (1 << PB0) | (1 << PB1);  // Hardware SS high, SCK idle high.
    DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2);
    DDRB &= ~(1 << PB3);  // MISO receives the ADC output.
    SPSR = 0;
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << CPOL) | (1 << CPHA) | (1 << SPR1);
    // SPI mode 3, MSB first, 16 MHz / 64 = 250 kHz.
}

uint16_t readMCP3201Data(void) {
    PORTA &= ~(1 << PA7);
    uint16_t high = readSPI();
    uint8_t low = readSPI();
    PORTA |= (1 << PA7);
    return (((high << 8) | low) >> 1) & 0x0FFF;
}
