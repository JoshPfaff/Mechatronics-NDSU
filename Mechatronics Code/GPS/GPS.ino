#include "mylcd.hpp"

void USARTInit(void);
void USARTTransmit(unsigned char data);
void ShowBackground(void);
unsigned char USARTRecieve(void);

unsigned char GPSdata[1000] = { 0x20 };

int main(void)
{
    unsigned char i;

    InitLCD();
    USARTInit();
    ShowBackground();  //show background message on LCD

    while (1) {
        while (USARTRecieve() != 0x24) {}  //Find a $ sign

        i = 0;
        while (GPSdata[i] != 0x2A) {  // Collect data up to a * sign
            GPSdata[i] = USARTRecieve();
            i++;
        }

        //Check if it is a $GPGLL Sentence
        if ((GPSdata[0] == 0x47) &&
            (GPSdata[1] == 0x50) &&
            (GPSdata[2] == 0x47) &&
            (GPSdata[3] == 0x4C) &&
            (GPSdata[4] == 0x4C)) {
            i = 6;
            setDDAddress(0x04);

            while (GPSdata[i] != 0x2C) {  // Read Latitudes up to a ,
                putCharacter(GPSdata[i]);
                i++;
            }

            putCharacter(GPSdata[i]);  // Write a ,
            i++;
            putCharacter(GPSdata[i]);  // Show the N/S Sign
            i = i + 2;                 // skip the comma after N

            setDDAddress(0x43);
            while ((GPSdata[i] != 0x2C)) {  // Read Longitudes up to a , before a *
                putCharacter(GPSdata[i]);
                i++;
            }

            putCharacter(GPSdata[i]);  // Write a ,
            i++;
            putCharacter(GPSdata[i]);  // Show the E/W Sign
        }
        //Ignore the rest of the sentence,
    }
}

void ShowBackground(void)
{
    unsigned char background1[15] = "LT:            ";  
    unsigned char background2[15] = "LN:            ";         
    unsigned char k;

    setDDAddress(0x00);  //Specify position 0x4D
    for (k = 0; k < 14; k++) {
        putCharacter(background1[k]);
    }

    setDDAddress(0x40);  //Specify position 0x4D
    for (k = 0; k < 14; k++) {
        putCharacter(background2[k]);
    }
}

void USARTInit(void)
{
    UBRR1 = (F_CPU / 16 / (9600)) - 1;
    "; ";  // 9600 Baud

    UCSR1C = (1 << UCSZ11) | (1 << UCSZ10);  // 8-bit, one stop bit, no parity
    UCSR1B = (1 << RXEN1);                   //enable RX without interrupts
}

void USARTTransmit(unsigned char data)
{
    while (!(UCSR1B & (1 << UDRE1))) {};  // wait while register is free
    UDR1 = data;
}

unsigned char USARTRecieve(void)
{
    unsigned char data;  // load data in the register

    while (!(UCSR1A & (1 << RXC1))) {};  //{}; // wait while data is being received
    data = UDR1;
    return data;
}  //read the 8-bit data