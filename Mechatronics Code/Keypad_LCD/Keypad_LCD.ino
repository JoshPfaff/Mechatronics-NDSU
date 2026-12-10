#include"mylcd.hpp"
unsigned char Rows[4]={0x07,0x0B,0x0D,0x0E}; //K3, K2,K1,K0 -OUTPUTS
unsigned char Columns[4]={0x70,0xB0,0xD0,0xE0}; //K7, K6,K5,K4 -INPUTS
const unsigned char key[4][4] ={ //keypad switch values.}
{0x31,0x32,0x33, 0x41}, //Corresponds ASCII codes of { ’1’,’2’,’3’,’A’,
{0x34,0x35,0x36,0x42}, // ’4’,’5’,’6’,’B’,
{0x37,0x38,0x39,0x43}, // ’7’,’8’,’9’,’C’,
{0x2A,0x30,0x23,0x44 }}; // ’*’,’0’,’#’,’D’}};
unsigned char keypressed, column,row;
int main(void){
InitLCD();
DDRK =0x0F; //Port K keypad rows (LSB OUT) columns (MSB IN)
PORTK =0xFF; //Set the default output of PORT K as HIGH
while(1) {
for(row =0;row<4;row++) {
PORTK = Rows[row]|0xF0; //Set one row LOW
keypressed= PINK & 0xF0; //Read columns
for(column=0;column<4;column++) {
if (keypressed==Columns[column]) { //Read what column is pressed
setDDAddress(0x00);
putCharacter(key[3-column][3-row]); //Disp. pressed key at 00
}
}
}}}