#define F CPU 16000000UL // Always define this first if your code involves timing.
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>
#include <util/delay.h>
static void displaycount(void);
int count = 0;
int main(void){
DDRL = 0xFF; //PORTL as output for 7-segment anodes
DDRC = 0x1F; //PORTC lower 7-Seg cathodes
cli(); //disable global interrupts
wdt_reset(); //disable watchdog reset.
MCUSR&=0x17; // clear WDRF in MCUSR
WDTCSR |= 0x18; // set WDCE and WDE bits
WDTCSR = 0x43; //clear WDE set a scaler for the desired frequency and enable WDIE
sei(); //Enable global interrupts before entering the endless loop that responds to the ISR
while (1) {
displaycount(); // Display count continuously waiting for the interrupt for updating
}
}
ISR(WDT_vect) {
count++;
if (count>9999) count=0;
WDTCSR |=0x80; //clear the flag bit WDIF in the WDTSCR register
}
static void displaycount(void) {
unsigned char Digit[10] = { 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F };
unsigned char Cathode[5] = { 0x1E, 0x1D, 0x1B, 0x17, 0x0F };
unsigned char dig1, dig2, dig3, dig4;
dig1 = count / 1000;
PORTL = ~Digit[dig1]; // Write the first digit
PORTC = ~Cathode[0]; // Enable the Cathode
_delay_ms(2);
dig2 = (count % 1000)/100;
PORTL = ~Digit[dig2]; // Write the second digit
PORTC = ~Cathode[1]; // Enable the Cathode
_delay_ms(2);

PORTL = ~0x03; // Write the colon
PORTC = ~0x0F; // Enable the Cathode
_delay_ms(2);

dig3 = (count%100) / 10;
PORTL = ~Digit[dig3]; // Write the third digit
PORTC = ~Cathode[2]; // Enable the Cathode
_delay_ms(2);
dig4= count % 10;
PORTL = ~Digit[dig4]; // Write the fourth digit
PORTC = ~Cathode[3]; // Enable the Cathode
_delay_ms(2);
}