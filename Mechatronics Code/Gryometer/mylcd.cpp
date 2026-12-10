#ifndef F_CPU
#define F_CPU 16000000UL
#endif
#include <avr/io.h>
#include <util/delay.h>
#include "mylcd.hpp"

// Lab LCD: PL7..PL4 = D7..D4, PL3 = RS, PL2 = E.
static void writeNibble(uint8_t data, bool character) {
    PORTL = (PORTL & 0x03) | (data & 0xF0) | (character ? (1 << PL3) : 0);
    _delay_us(1);
    PORTL |= (1 << PL2);
    _delay_us(1);
    PORTL &= ~(1 << PL2);
    _delay_us(1);
}

static void writeByte(uint8_t data, bool character) {
    writeNibble(data, character);
    writeNibble(data << 4, character);
    _delay_us(50);
}

void InitLCD(void) {
    DDRL |= 0xFC;
    PORTL &= 0x03;
    _delay_ms(50);
    writeNibble(0x30, false);
    _delay_ms(5);
    writeNibble(0x30, false);
    _delay_us(150);
    writeNibble(0x30, false);
    _delay_us(150);
    writeNibble(0x20, false);  // Switch to four-bit mode.
    _delay_us(50);
    writeByte(0x28, false);    // Two display lines.
    writeByte(0x08, false);    // Turn display off during setup.
    writeByte(0x01, false);    // Clear display.
    _delay_ms(2);
    writeByte(0x06, false);    // Increment cursor after each character.
    writeByte(0x0C, false);    // Display on, cursor off.
}

void setDDAddress(uint8_t address) {
    writeByte(0x80 | address, false);
}

void putCharacter(uint8_t character) {
    writeByte(character, true);
}
