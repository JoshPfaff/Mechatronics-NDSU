//This code generates fast PWM on PH3 at a frequency of approximately
// 60Hz. It uses a measurement from the potentiometer on ADC1 to set 
// the PWM duty, therefore, by increasing or decreasing the potentiometer 
// setting it results in increasing or decreasing the speed of the sensorless 
// BLDC motor at PH3
// ME476/676 - NDSU
//===================================================================

#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
unsigned short duty = 0;
int main(void) {
    DDRH = (1 << PH3);                   //OC4A pin on PH3
    TCCR4A = (1 << WGM41) | (1 << WGM40);               //Set 10-bit Fast PWM on Timer 4 (TOP=1023)
    TCCR4B = (1 << WGM42);               // Fast PWM on Timer 4
    TCCR4A |= (1<<COM4A1);               //Positive PWM
    TCCR4B |= (1 << CS42);             //Prescale the clock for f_PWM=60Hz
    OCR4A = 0x0078;                      //Train the controller for pulsewidth=2ms
    _delay_ms(3000);
    OCR4A = 0x003C;                       //Train the controller for pulsewidth=1ms
    _delay_ms(3000);

    //=======================
    DIDR0 = (1 << ADC1D);                 //disable digital input on PF1 for ADC1;
    ADMUX = 0x01;                         //Aref, Right Aligned, Channel 1, Single Ended
    ADCSRB = 0x00;                        //Internal trigger
    ADCSRA = (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);   //Set ADC Clock at f/128
    ADCSRA |= (1 << ADEN) | (1 << ADSC) | (1 << ADIE)|(1<<ADATE);    // Enable ADC conversion with interrupts
    sei();                                //enable the interrupt system
    while (1) {
        OCR4A = duty;  //set the current duty
        _delay_ms(50);
    }
}
ISR(ADC_vect) {
    duty = ADCW/17 + 60;  //Scale the ADC reading to represent a maximum of 2ms.
    ADCSRA |= (1 << ADIF); //Clear ADC flag !!!
}  
