#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>
#include <stdint.h>
#include <util/atomic.h>
#include <util/delay.h>

static void displaycount(void);
static volatile uint16_t count = 0;  // Total elapsed seconds

int main(void) {
    DDRL = 0xFF;  // Segment outputs
    DDRC = 0x1F;  // Digit and colon select outputs

    cli();
    wdt_reset();
    MCUSR &= ~(1 << WDRF);
    WDTCSR = (1 << WDCE) | (1 << WDE);                // Allow watchdog changes
    WDTCSR = (1 << WDIE) | (1 << WDP2) | (1 << WDP1); // Interrupt about once per second
    sei();

    while (1) {
        displaycount();
    }
}

ISR(WDT_vect) {
    count++;
    if (count >= 6000) {
        count = 0;  // 99:59 rolls over to 00:00
    }
}

static void displaycount(void) {
    static const uint8_t Digit[10] = {
        0x3F, 0x06, 0x5B, 0x4F, 0x66,
        0x6D, 0x7D, 0x07, 0x7F, 0x6F
    };
    static const uint8_t Cathode[5] = {
        0x1E, 0x1D, 0x1B, 0x17, 0x0F
    };

    // Use the same count for all four digits during this refresh.
    uint16_t total;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        total = count;
    }

    uint8_t minutes = total / 60;
    uint8_t seconds = total % 60;

    PORTC = 0x00;  // Disable all digits before changing segments
    PORTL = ~Digit[minutes / 10];
    PORTC = ~Cathode[0];  // Minutes tens
    _delay_ms(2);

    PORTC = 0x00;
    PORTL = ~Digit[minutes % 10];
    PORTC = ~Cathode[1];  // Minutes ones
    _delay_ms(2);

    PORTC = 0x00;
    PORTL = (uint8_t)~0x03;
    PORTC = ~Cathode[4];  // Colon
    _delay_ms(2);

    PORTC = 0x00;
    PORTL = ~Digit[seconds / 10];
    PORTC = ~Cathode[2];  // Seconds tens
    _delay_ms(2);

    PORTC = 0x00;
    PORTL = ~Digit[seconds % 10];
    PORTC = ~Cathode[3];  // Seconds ones
    _delay_ms(2);
}