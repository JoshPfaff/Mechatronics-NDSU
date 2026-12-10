#include "mylcd.hpp" //The local LCD library; it includes avr/io.h and util/delay.h
#include <avr/interrupt.h> //===================================;
void displaydigit(unsigned char Numeric);// local functions;
void ShowBackground(void); //===================================;
unsigned int OldTim=0, NewTim, DT=1, f=0;
int main(void) {
InitLCD(); //Initialize the LCD display;
ShowBackground(); //Display the LCD Background;
DDRL&=~(1<<PL0); //ICP4 pin on PL0
TCCR4B=(1<<ICES4)|(1<<ICNC4)|(1<<CS42)|(1<<CS40); //Raising, filter, f/1024
TIMSK4=(1<<ICIE4);
    sei();

    while (1) {
        f = 15625 / DT;
        setDDAddress(0x06);  // Return to the same spot on the LCD
        displaydigit(f);     // Overwrite all four character positions
    }
}


ISR(TIMER4_CAPT_vect){
NewTim=ICR4; //Read the Input Capture Timer Register
if (NewTim>OldTim) {
DT=NewTim-OldTim; //Compute period
}
OldTim=NewTim;
TIFR4|=(1<<ICF4); //Clear IC4 flag,
}


void ShowBackground(void){
unsigned char background1[15] = "Freq:      Hz.";
unsigned char k;
setDDAddress(0x00);
for(k=0; k<14;k++){
putCharacter(background1[k]);
} }


void displaydigit(unsigned char Numeric){
int sgd=0, dc;
_delay_ms(100);
dc=(Numeric/1000)+0x30;
if ((dc==0x30)&& (sgd==0)) {
putCharacter(0x20); }
else {
putCharacter(dc);
sgd=1;
}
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
putCharacter(0x20);
}
else {
putCharacter(dc);
sgd=1;
}
dc=(Numeric%10)+0x30;
putCharacter(dc);
}