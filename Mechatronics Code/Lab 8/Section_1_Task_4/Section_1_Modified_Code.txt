// This code generates fast PWM on PB5 and PE3 at a frequency of approximately
// 2kHz. It uses a measurement from the sonar sensor to set the PWM duty,  
// therefore by increasing or decreasing distance measured by the sonar, it 
// affects the speed of the PM DC Motor on TB5 and of the BLDC motor at PE3 
// ME476/676 - NDSU
//===================================================================
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
unsigned short duty = 0;
int main(void) {
    //=======================
    //Set Timer 1 Channel A
    //=======================
    DDRB = (1 << PB5);                      //OC1A pin on PB5
    TCCR1A = (1 << WGM11) | (1 << WGM10);   //Set 10-bit Fast PWM on Timer 1 (TOP=1023)
    TCCR1B = (1 << WGM12);
    TCCR1A |= (1 << COM1A1);                //Positive PWM (Clear Pin on Match, Set pin BOTTOM)
    TCCR1B |= (1 << CS11);                  //Prescale Internal Clock for approx f_pwm=2kHz
    OCR1A = 0x00;
    //=======================
    //Set Timer 3 Channel A
    //=======================
    DDRE = (1 << PE3);              //OC3A pin on PE3
    TCCR3A = (1 << WGM31) | (1 << WGM30);         //10-bit Fast PWM on Timer 3 (TOP=1023)
    TCCR3B = (1 << WGM32);           // Fast PWM on Timer 3
    TCCR3A |= (1 << COM3A1);         //Positive PWM (Clear Pin on Match, Set pin BOTTOM)
    TCCR3B |= (1 << CS31);           //Prescale Internal Clock for approx f_pwm=2kHz
    OCR3A = 0x00;
    //=======================
    // Set single ended Analog Channel 0
    //=======================
    DIDR0 = (1 << ADC0D);                                    //disable digital input on PF0 for ADC0;
    ADMUX = 0x00;                                            //Aref, Right Aligned, Channel 0, Single Ended
    ADCSRB = 0x00;                                           //Internal trigger
    ADCSRA = (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);     // Set ADC Clock at f/128
    ADCSRA |= (1 << ADEN) | (1 << ADSC) | (1 << ADIE)|(1<<ADATE);    // Enable ADC conversion with interrupts
    sei();                                                   //enable the interrupt system
    while (1) {
        OCR1A = duty;  //set the current duty
        OCR3A = duty;
        _delay_ms(50);
    }
}
//=======================
// The ADC ISR defines the PWM Duty
//=======================
ISR(ADC_vect) {
    if (ADCW > 0x0078) {   //reads ADC and uses the ADC value to PWM duty
        duty = 8 * 0x0078; // limits distance to 60 inches
    }
    else {
        duty = 8 * ADCW;
    }
    ADCSRA |= (1 << ADIF); //Clear the ADC interrupt flag !!!
}
