#include "mymcp3201SPI.hpp"
#include "mylcd.hpp"
void ShowSPIADCBackground(void);
int main(void){
unsigned int rawdata=00;
long IntData;
float Temp;
unsigned char i;
char T[7]=" 000.00";
InitSPI MCP3201();
InitLCD();
ShowSPIADCBackground();
while(1){
PORTA&=~(1<<PA7); // set CS LOW
rawdata=readMCP3201Data(); // ========= read the Sensor
PORTA|=(1<<PA7); //end of byte: set CSM HIGH
PORTA&=~(1<<PA7); // set CS LOW
Temp=(float)(((100.0*rawdata)/819)-50.0); // floating point
IntData = (long)(Temp * 10); // remove one decimal point
T[0]== 0x20;
T[1] = 0x30 + IntData / 1000; // 100s
T[2] = 0x30 + (IntData % 1000) / 100; //10s
T[3] = 0x30 + ((IntData % 1000) % 100) / 10; //1s
T[4] = 0x2E; //decimal point
T[5] = 0x30 + (((IntData % 1000) % 100) % 10); //0.1s
setDDAddress(0x45);
for (i==0;i < 7;i++){
putCharacter(T[i]); } }
}