#ifndef F_CPU
#define F_CPU 16000000UL
#endif
#include <util/delay.h>
#include <stdio.h>
#include "mylcd.hpp"
#include "mymcp3201SPI.hpp"

static void printText(const char *text)
{
  while (*text)
  {
    putCharacter(*text++);
  }
}

int main(void)
{
  InitSPI_MCP3201();
  InitLCD();
  setDDAddress(0x00);
  printText("TMP36 Temp (C)");

  while (1)
  {
    uint16_t raw = readMCP3201Data();

    // 5 V reference, 4096 ADC steps, TMP36 = 500 mV + 10 mV/deg C.
    // Rounding to the nearest mV gives tenths of a degree directly.
    int tenths = (int)((raw * 5000UL + 2048) / 4096) - 500;
    int magnitude = tenths < 0 ? -tenths : tenths;
    char line[17];
    snprintf(line, sizeof(line), "%c%d.%d C    ",
             tenths < 0 ? '-' : ' ', magnitude / 10, magnitude % 10);
    setDDAddress(0x40);
    printText(line);
    _delay_ms(250);
  }
}
