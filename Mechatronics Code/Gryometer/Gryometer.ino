#include <Arduino.h>
#include <avr/io.h>
#include <stdio.h>
#include "mylcd.hpp"

static void lcdLine(uint8_t address, const char *text) {
    setDDAddress(address);

    // Fill the row so characters from the previous reading are erased.
    for (uint8_t i = 0; i < 16; i++) {
        putCharacter(*text ? *text++ : ' ');
    }
}

static void initGyroSPI() {
    // PA6 = gyro/accelerometer select. PA5 = magnetometer select.
    PORTA |= (1 << PA6) | (1 << PA5);
    DDRA  |= (1 << PA6) | (1 << PA5);

    // Mega hardware SPI: PB0 = SS, PB1 = SCK, PB2 = MOSI, PB3 = MISO.
    PORTB |= (1 << PB0) | (1 << PB1);
    DDRB  |= (1 << PB0) | (1 << PB1) | (1 << PB2);
    DDRB  &= ~(1 << PB3);

    // Master, mode 3, MSB first, 250 kHz with a 16 MHz CPU.
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << CPOL)
         | (1 << CPHA) | (1 << SPR1);
    SPSR = 0;
}

static uint8_t spiTransfer(uint8_t value) {
    SPDR = value;
    while (!(SPSR & (1 << SPIF))) {}
    return SPDR;
}

static uint8_t readGyroRegister(uint8_t address) {
    PORTA &= ~(1 << PA6);
    spiTransfer(0x80 | address);
    uint8_t value = spiTransfer(0x00);
    PORTA |= (1 << PA6);
    return value;
}

static void writeGyroRegister(uint8_t address, uint8_t value) {
    PORTA &= ~(1 << PA6);
    spiTransfer(address);
    spiTransfer(value);
    PORTA |= (1 << PA6);
}

static int16_t readGyroZ() {
    PORTA &= ~(1 << PA6);
    spiTransfer(0x80 | 0x1C);        // Start at OUT_Z_L_G
    uint8_t low  = spiTransfer(0x00);
    uint8_t high = spiTransfer(0x00); // Auto-increment to OUT_Z_H_G
    PORTA |= (1 << PA6);

    return (int16_t)(((uint16_t)high << 8) | low);
}

void setup() {
    InitLCD();
    initGyroSPI();
    delay(100);

    char line[17];
    while (true) {
        uint8_t id = readGyroRegister(0x0F);  // WHO_AM_I
        snprintf(line, sizeof(line), "Gyro ID: %02X", (unsigned)id);
        lcdLine(0x00, line);

        if (id == 0x68) break;

        lcdLine(0x40, "Check SPI / CSAG");
        delay(1000);
    }

    writeGyroRegister(0x22, 0x44);  // CTRL_REG8: block update + auto-increment
    writeGyroRegister(0x10, 0x68);  // CTRL_REG1_G: 119 Hz, +/-500 dps
    lcdLine(0x40, "Waiting for gyro");
}

void loop() {
    if (readGyroRegister(0x27) & 0x02) {  // New gyro data ready
        int16_t raw = readGyroZ();

        // At +/-500 dps, sensitivity is 0.0175 dps per count.
        // Convert to hundredths of a degree per second for the LCD.
        long hundredths = ((long)raw * 7) / 4;
        long magnitude = labs(hundredths);

        char line[17];
        snprintf(line, sizeof(line), "Z:%c%ld.%02ld dps",
                 hundredths < 0 ? '-' : '+',
                 magnitude / 100, magnitude % 100);
        lcdLine(0x40, line);
    }

    delay(100);
}