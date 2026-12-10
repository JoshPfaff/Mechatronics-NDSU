#ifndef MYLCD_H
#define MYLCD_H
void sendCommand(unsigned char command);
void InitLCD(void);
void setDDAddress(unsigned char DDAddress);
void putCharacter(unsigned char CGAddress);
#endif // MYLCD H