#include "mylcd.hpp"
#include <util/delay.h>

void USARTInit(void);
void USARTTransmit(unsigned char data);
unsigned char USARTRecieve(void);
void ShowBackground(void);

int main(void) {
    unsigned char data[3];

    InitLCD();
    ShowBackground();
    USARTInit();

    DDRA |= (1 << PA7) | (1 << PA6);
    PORTA &= ~(1 << PA7);
    PORTA |= (1 << PA6);

    while (1) {
        PORTA |= (1 << PA7);  // Start the sensor
        _delay_ms(5);

        while (USARTRecieve() != 'R') {
            // Wait for the start of a reading
        }

        for (unsigned char i = 0; i < 3; i++) {
            data[i] = USARTRecieve();
        }

        PORTA &= ~(1 << PA7);  // Stop the sensor

        // Replace leading zeros with spaces
        if (data[0] == '0') {
            data[0] = ' ';
            if (data[1] == '0') {
                data[1] = ' ';
            }
        }

        setDDAddress(0x06);
        putCharacter(data[0]);
        putCharacter(data[1]);
        putCharacter(data[2]);
    }
}

void USARTInit(void) {
    UBRR2 = (F_CPU / (16UL * 9600UL)) - 1;
    UCSR2B = (1 << RXEN2);                    // Enable receiver
    UCSR2C = (1 << UCSZ21) | (1 << UCSZ20);  // 8 data bits, no parity, 1 stop bit
}

void USARTTransmit(unsigned char data) {
    while (!(UCSR2A & (1 << UDRE2))) {
        // Wait for space in the transmit register
    }
    UDR2 = data;
}

unsigned char USARTRecieve(void) {
    while (!(UCSR2A & (1 << RXC2))) {
        // Wait for a received byte
    }
    return UDR2;
}

void ShowBackground(void) {
    const char background[] = "Dist:     in.";

    setDDAddress(0x00);
    for (unsigned char k = 0; background[k] != '\0'; k++) {
        putCharacter(background[k]);
    }
}