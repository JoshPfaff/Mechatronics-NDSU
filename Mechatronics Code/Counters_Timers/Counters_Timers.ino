// #define F CPU 16000000UL
// #include <avr/io.h>
#include <util/delay.h>
int main (void){
DDRB=(1<<PB5); //OC4C pin on PH5
TCCR1A|=(1<<COM1A1)|(0<<COM1A0); //Positive PWM(Clear Pin on Match, set BOTTOM)
TCCR1A|=(0<<WGM11)|(1<<WGM10); // 10-bit Fast PWM on Timer
TCCR1B|=(0<<WGM13)|(0<<WGM12);
TCCR1B|=(0<<CS12)|(1<<CS11)|(1<<CS10); //Internal Clock Prescale by 64
OCR1A=0x0000; //two bytes 0x00 initial Duty cycle
while(1){
++OCR1A; //Increment the duty cycle
_delay_ms(10);
} }

// 8 bit
// #define F_CPU 16000000UL
// #include <avr/io.h>
// #include <util/delay.h>
// #include <stdint.h>

// int main(void) {
//     uint8_t duty = 0;

//     DDRB |= (1 << PB5);                   // OC1A output on Mega pin 11
//     TCCR1A = (1 << COM1A1) | (1 << WGM10);
//     TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);  // Prescaler 64

//     while (1) {
//         OCR1A = duty;
//         _delay_ms(10);
//         duty++;                           // Wraps from 255 back to 0
//     }
// }

// 9 bit
// #define F_CPU 16000000UL
// #include <avr/io.h>
// #include <util/delay.h>
// #include <stdint.h>

// int main(void) {
//     uint16_t duty = 0;

//     DDRB |= (1 << PB5);                   // OC1A output on Mega pin 11
//     TCCR1A = (1 << COM1A1) | (1 << WGM11);
//     TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);  // Prescaler 64

//     while (1) {
//         OCR1A = duty;
//         _delay_ms(10);

//         if (duty == 511) {
//             duty = 0;
//         } else {
//             duty++;
//         }
//     }
// }