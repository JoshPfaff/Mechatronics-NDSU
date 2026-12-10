#include"mylcd.hpp"
int main(void) {
unsigned char k;
unsigned char Data[]= "Mechatronics is fun for all......";
InitLCD();
while(1) {
setDDAddress(0x00); //Specify position 0x00 -Line 1
for(k=0;k<16;k++) {
putCharacter(Data[k]);
}
setDDAddress(0x40); //Specify position 0x40 - Line 2
for(k=16;k<32;k++) {
putCharacter(Data[k]);
}
} /* loop forever */
}