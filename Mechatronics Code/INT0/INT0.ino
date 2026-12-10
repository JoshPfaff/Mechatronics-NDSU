#define F_CPU 16000000UL //Define this before you use <util/delay.h> library!
#include <util/delay.h>
#include <avr/io.h>
#include <avr/interrupt.h> //A library for defining ISRs and accessing the vector table
static void blink(void); //A function prototype for blinking
int main(void) {
PORTA = 0x0F;
DDRA=0x03; //For Blinking LED on PH0 and PH1
DDRD=0x00; //Interrupt pin as input (not necessary since by default it is input)
PORTD=0x0F;
cli(); //Disable the interrupt system
EIMSK=0xFE; //clear INTF0
EICRA= 0x03; //Rising edges
EIFR=0x01; //Clear the flag bit in the EIFR
EIMSK=0x01; //Set INTF0
sei(); //Enable the interrupt system
while (1){ //Do nothing, just wait for the interrupt to happen
}
}
ISR(INT0_vect) { //The ISR does not need a function prototype in the header.
blink();
EIFR=0x01; //Clear the flag bit in the EIFR 
}
static void blink(void) {
unsigned char k;
for(k=0; k<4;k++) {
PORTA=0x03; //b00000011 (bits 0 and 1)
_delay_ms(500);
PORTA=0x00;
_delay_ms(500); } }