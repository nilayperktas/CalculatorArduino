# Arduino Calculator

A breadboard calculator built for the Microprocessors and Microcontrollers course. A 4 × 4 keypad accepts numbers and operators, an Uno R3-compatible board performs the calculation, and a 16 × 2 character LCD displays the expression and its result on separate rows.

## Hardware

| Component | Specification |
| --- | --- |
| Microcontroller board | SANEC Arduino-compatible Uno R3 |
| Display | Alkatronik 1602A blue 16 × 2 character LCD, without an I²C backpack |
| Keypad | 4 × 4 matrix keypad |
| Contrast control | SANEC 10 kΩ potentiometer with a 15 mm shaft |
| Resistor | 220 Ω |
| Prototyping board | Solderless breadboard |
| Jumper wires | SANEC male-to-male jumper wires |
| Pin headers | SANEC 1 × 40 male header strip |
| USB connection | USB data cable |

## Software and setup

The calculator runs a C++ sketch on an Arduino Uno-compatible board. The Arduino IDE and the **Arduino AVR Boards** package provide the tools to build and upload the sketch.

The source sketch and wiring diagram are pending. Once they are available, use the diagram to connect the keypad and LCD, then open the `.ino` file in the Arduino IDE. Install any libraries required by the sketch, select **Arduino Uno** and the port for the connected board, and use **Verify** followed by **Upload**.

## Demonstration

Enter the first number, select an operator, and enter the second number. When the calculation is submitted, the LCD shows the expression on the first row and the result or error message on the second row.

| Input | Observed LCD output |
| --- | --- |
| `55 − 88` | `−33` |
| `0 ÷ 0` | `Error` |

