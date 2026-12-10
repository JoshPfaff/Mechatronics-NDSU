#include "mylcd.hpp" //The local LCD library; it includes avr/io.h and util/delay.h
#include <avr/interrupt.h> //===================================;
void displaydigit(unsigned char Numeric,unsigned char ddaddress);// local functions;
void ShowBackground(void); //===================================;
unsigned int d, T; //Start of the main ADC Function;
unsigned char chan=0;


int main(void) {
InitLCD(); //Initialize the LCD display;
ShowBackground(); //Display the LCD Background;
DIDR0|=(1<<ADC1D)|(1<<ADC0D);//disable digital PF0&PF1 for ADC0&ADC1
ADMUX = 0x00; //Aref, Right Aligned, Channel 0, Single Ended
ADCSRB = 0x00; //Internal trigger
ADCSRA = (1<<ADPS2)| (1<<ADPS1)| (1<<ADPS0); // ADC Clock at f/128
ADCSRA|= (1<<ADEN)| (1<<ADSC)| (1<<ADIE)|(1<<ADATE); // Enable, start ADC, interrupts
sei(); //enable interrupt system
while (1) {
displaydigit(d,0x06); //display the value d on first line
displaydigit(T,0x46); //display the T value on screen
}
}


ISR(ADC_vect){ 
ADCSRA&=~(1<<ADSC); // Disable conversion
if(chan==0) { d=ADC/2; //Read ADC and compute distance Discuss this
chan=1; //next time read chan 1
ADMUX = 0x01;} //configure for chan 1
else if(chan==1) {
T=ADCW/4-20; //Read ADC and compute temperature Discuss this
chan=0; //next time read chan 0
ADMUX = 0x00;} //configure for chan 0
ADCSRA|=(1<<ADIF)|(1<<ADSC);} // Clear flag and start another conversion


void ShowBackground(void){
unsigned char background1[15]="Dist:      in.";
unsigned char background2[16]="Temp:      degC.";
unsigned char k;
setDDAddress(0x00); //Specify position 0x4D
for(k=0; k<14;k++){
putCharacter(background1[k]);
}
setDDAddress(0x40); //Specify position 0x4D
for(k=0; k<14;k++){
putCharacter(background2[k]);
} }


void displaydigit(unsigned char Numeric, unsigned char ddaddress){
int sgd, dc;
sgd=0;
_delay_ms(100);
setDDAddress(ddaddress);
dc=(Numeric/1000)+0x30;
if ((dc==0x30)&& (sgd==0)) {
putCharacter(0x20); }
else {
putCharacter(dc);
sgd=1; }
dc=((Numeric%1000)/100)+0x30;
if ((dc==0x30)&& (sgd==0)){
putCharacter(0x20);
}
else {
putCharacter(dc);
sgd=1;
}
dc=((Numeric%100)/10)+0x30;
if ((dc==0x30)&& (sgd==0)){
putCharacter(0x20); }
else {
putCharacter(dc);
sgd=1;
}
dc=(Numeric%10)+0x30;
putCharacter(dc);
}