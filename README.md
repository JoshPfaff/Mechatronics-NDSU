# Mechatronics-NDSU

Coursework, lab documentation, firmware, and PCB design work for the NDSU mechatronics curriculum. The repository includes homework and laboratory submissions as well as AVR/Arduino examples covering sensors, actuators, timers, serial communication, LCD displays, and motor control.

## Repository Layout

- [`Mechatronics Class Assignments-Labs/`](Mechatronics%20Class%20Assignments-Labs) - Homework PDFs, lab instructions, reports, circuit images, recorded demonstrations, lecture media, and OneNote course material.
- [`Mechatronics Code/`](Mechatronics%20Code) - AVR and Arduino firmware examples, sensor code, custom LCD/SPI support files, and PCB manufacturing outputs.

## Firmware Topics

The examples in `Mechatronics Code/` cover:

- Counter, timer, PWM, input capture, and watchdog timer operation
- External interrupts and interrupt service routines
- LCD output through local `mylcd` support files
- Keypad, gyroscope, GPS, serial, and ADC interfaces
- SPI communication with the MCP3201 ADC
- MaxBotix sonar measurements
- DC, brushless DC, and BLDC motor control
- Lab 7 and Lab 8 programming exercises

## PCB Files

The Homework 6 PCB submission contains a KiCad project, bill of materials, drill files, Gerber files, and PCB screenshots. The editable KiCad project is located at:

`Mechatronics Code/Homework #6 PCB/HW6_ME476/Josh_Pfaff/Josh_Pfaff.kicad_pro`

## Arduino/AVR Environment

Most sketches target an Arduino Mega or compatible AVR board and use a mix of Arduino APIs and direct AVR register access. The code uses headers such as `avr/io.h`, `avr/interrupt.h`, `util/delay.h`, and `avr/wdt.h`.

Common setup tasks include:

1. Install the Arduino IDE or a compatible Arduino AVR toolchain.
2. Select an Arduino Mega-compatible board and the correct serial port.
3. Open a sketch from `Mechatronics Code/<topic>/`.
4. Install any required board, sensor, or motor libraries for the selected sketch.
5. Verify the sketch's pin assignments and attached hardware before uploading.

Some folders contain sketches that depend on neighboring header and source files, so open or add the complete topic folder to the Arduino project environment.

## Course Material

The `Mechatronics Class Assignments-Labs/` directory is organized by homework and lab number. PDFs, reports, images, and videos document submissions and completed demonstrations. The lab sequence includes transformer and rectifier work, pneumatic or valve circuits, motor control, and sensor integration.

## Notes

- This is an educational archive; many projects are hardware-specific and may require course-provided components or wiring.
- File and folder names generally follow the class assignment or exercise name.
- Use the PDFs and reports in the assignments folder as reference for intended circuit setup and behavior.
