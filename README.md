# Arduino Calculator

This Arduino Uno prototype accepts numbers and operators from a 4 × 4 keypad. A 16 × 2 character LCD displays the expression and its result or an error message.

## Hardware

- Arduino Uno and USB data cable
- 4 × 4 keypad
- 16 × 2 character LCD without an I²C module
- Potentiometer and 220 Ω resistor
- Breadboard and jumper wires

## Project files and dependencies

| Contents | Suggested path |
| --- | --- |
| Arduino source code | `ArduinoCalculator/ArduinoCalculator.ino` |
| Circuit schematic and Arduino pin assignments | `hardware/` |
| Project report | `Arduino_Calculator_Report.docx` |
| Demonstration video | `demo.mp4` |
| Setup and operating instructions | `README.md` |

- Arduino IDE. [Enter the version used.]
- Arduino AVR Boards package. [Enter the version used.]
- [Use the final sketch’s `#include` statements to list the required libraries, versions, and installation steps. Update the suggested paths to match the files in the repository.]

## Setup and operation

1. Connect the keypad, LCD, and supporting components according to the schematic and pin assignments in `hardware/`.
2. Connect the Arduino Uno to the computer with a USB data cable. Open `ArduinoCalculator/ArduinoCalculator.ino` in the Arduino IDE.
3. Install the required libraries. Select **Arduino Uno** as the board and select the serial port for the connected board. Verify the sketch and upload it to the Arduino.
4. Enter the first number, the operator, and the second number on the keypad. [Identify the key used to display the result and the clear key, if available.]

## Demonstration examples

- Enter `55 − 88`. The second row of the LCD shows `−33`.
- Enter `0 ÷ 0`. The second row of the LCD shows `Error`.

