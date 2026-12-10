#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "mylcd.hpp"

void sendCommand(unsigned char command) {
  PORTL = 0x00;      //Clear pin RS
  PORTL = 0x04;      //Set pin E
  _delay_ms(5);      //Delay 5ms
  PORTL |= command;  //Send the Command (HIGH bits only)
  _delay_ms(5);      //Delay 5ms
  PORTL &= ~0x04;    //Clear pin E
  _delay_ms(5);      //Delay 5ms
}
void setDDAddress(unsigned char DDAddress) {
  sendCommand((0x80 + DDAddress) & 0xF0);         //HIGH nibble of DDAddress
  sendCommand(((0x80 + DDAddress) & 0x0F) << 4);  //LOW nibble of DDAddress
}
void putCharacter(unsigned char CGAddress) {
  PORTL = 0x08;                        //Set pin RS High
  _delay_ms(5);                        //Delay 5ms
  PORTL |= 0x04;                       //Set pin E HIGH
  PORTL |= (CGAddress & 0xF0);         //Send HIGH nibble
  _delay_ms(5);                        // Delay 5ms
  PORTL &= ~0x04;                      //Clear pin E
  _delay_ms(5);                        // Delay 5ms
  PORTL = 0x0C;                        //Set pin E High and keep RS HIGH
  PORTL |= ((CGAddress & 0x0F) << 4);  //Send LOW nibble
  _delay_ms(5);                        // Delay 5ms
  PORTL &= ~0x0C;                      //Clear pin E and RS
  _delay_ms(5);                        // Delay 5ms
}


void InitLCD(void) {
  DDRL = 0xFC;  //requires only six MSB bits.
  PORTL = 0x00;
  _delay_ms(15);
  sendCommand(0x30);
  sendCommand(0x30);
  sendCommand(0x30);
  sendCommand(0x20);  //4 bit interface,
  sendCommand(0x20);  //001(DL)(N)(F)** = 00101000
  sendCommand(0x80);
  sendCommand(0x01);  //0001(S/C)(R/L)** =00010100
  sendCommand(0x40);
  sendCommand(0x00);  //00001(D)(C)(B) = 00001111// = 00001100//
  sendCommand(0xC0);
  sendCommand(0x00);  //00000001
  sendCommand(0x10);
  sendCommand(0x00);  //000001(ID)(S) = 00000110
  sendCommand(0x60);
}