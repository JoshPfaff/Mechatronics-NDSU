#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>

#define GREEN      (1 << PB0)  // D53
#define AMBER      (1 << PB1)  // D52
#define RED        (1 << PB2)  // D51
#define PED_GREEN  (1 << PB3)  // D50
#define LED_MASK   (GREEN | AMBER | RED | PED_GREEN)

static volatile uint8_t pedestrianRequest = 0;

static void setLights(uint8_t lights) {
    PORTB = (PORTB & ~LED_MASK) | lights;
}

static void showLight(uint8_t light, uint16_t durationMs) {
    if (pedestrianRequest) {
        return;
    }

    setLights(light);

    while (durationMs > 0 && !pedestrianRequest) {
        _delay_ms(1);
        durationMs--;
    }
}

static void blink(void) {
    for (uint8_t k = 0; k < 20; k++) {
        setLights(RED | PED_GREEN);
        _delay_ms(50);

        setLights(RED);
        _delay_ms(50);
    }
}

ISR(INT0_vect) {
    pedestrianRequest = 1;
}

int main(void) {
    cli();

    PORTB &= ~LED_MASK;     // Start with all four LEDs off
    DDRB  |= LED_MASK;      // PB0 through PB3 are outputs

    DDRD  &= ~(1 << PD0);   // D21 is the button input
    PORTD |=  (1 << PD0);   // Enable internal pull-up

    EICRA = (EICRA & ~(1 << ISC00)) | (1 << ISC01);  // Falling edge
    EIFR  = (1 << INTF0);  // Clear pending interrupt
    EIMSK |= (1 << INT0);  // Enable INT0

    sei();

    while (1) {
        showLight(GREEN, 4000);
        showLight(AMBER, 1000);
        showLight(RED,   2000);

        if (pedestrianRequest) {
            blink();
            pedestrianRequest = 0;
        }
    }
}
