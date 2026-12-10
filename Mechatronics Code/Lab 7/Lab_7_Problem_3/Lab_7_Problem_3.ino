#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

// // (d)-i
// static const uint16_t HALF_PERIOD = 500;

// // (d)-ii
// static const uint16_t HALF_PERIOD = 100;

// // (d)-iii
// static const uint16_t HALF_PERIOD = 50;

// (d)-iv
static const uint16_t HALF_PERIOD = 25;

static void waitForStep(void) {
    _delay_ms(HALF_PERIOD); // Change to _delay_us in (d)-iii
}

int main(void) {
    DDRB = 0xF0;  // Set PB4 through PB7 as outputs

    while (1) {
        // Writing to PORTB then sets the voltage level on each output pin.
        // 01010000
        PORTB = 0x50;  // IN1 and IN3 high
        waitForStep();

        // 01100000
        PORTB = 0x60;  // IN2 and IN3 high
        waitForStep();

        // 10100000
        PORTB = 0xA0;  // IN2 and IN4 high
        waitForStep();

        // 10010000
        PORTB = 0x90;  // IN1 and IN4 high
        waitForStep();
    }
}