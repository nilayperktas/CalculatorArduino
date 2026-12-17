# Arduino Smart Calculator | Embedded Systems

A menu-driven calculator built for the Microprocessors and Microcontrollers course. An Arduino Uno R3-compatible board reads a 4 × 4 keypad and displays prompts and results on a 16 × 2 character LCD. The calculator supports arithmetic, scientific functions, number-base conversion, and persistent calculation history.

**Project type:** Academic team prototype · **Status:** Working hardware demonstration

**Tools:** Arduino Uno R3-compatible board, Arduino IDE, LiquidCrystal, Keypad, EEPROM

## Project highlights

- Matrix keypad input and 16 × 2 LCD output via a 4-bit parallel interface.
- Basic and scientific calculator modes, binary/decimal/hexadecimal conversion, and persistent history.
- Circuit assembly, functional testing, and hardware documentation.

## Hardware

| Component | Specification |
| --- | --- |
| Microcontroller board | SANEC Arduino-compatible Uno R3 |
| Display | Alkatronik 1602A blue 16 × 2 character LCD, wired in 4-bit parallel mode |
| Keypad | 4 × 4 matrix keypad |
| Contrast control | SANEC 10 kΩ potentiometer with a 15 mm shaft |
| Resistor | 220 Ω |
| Prototyping board | Solderless breadboard |
| Jumper wires | SANEC male-to-male jumper wires |
| Pin headers | SANEC 1 × 40 male header strip |
| USB connection | USB data cable |

### Signal pins

| Signal | Uno pin |
| --- | --- |
| LCD RS, E | D12, D11 |
| LCD D4, D5, D6, D7 | D5, D4, D3, D2 |
| Keypad R1, R2, R3, R4 | D10, D9, D8, D7 |
| Keypad C1, C2, C3, C4 | D6, A0, A1, A2 |

The sketch uses this keypad layout.

```text
1  2  3  +
4  5  6  -
7  8  9  *
C  0  =  /
```

## Software and setup

The project source is [SmartCalculator.ino](SmartCalculator/SmartCalculator.ino).

| Dependency | Purpose |
| --- | --- |
| Arduino AVR Boards | Board support for the Uno R3, available through Boards Manager |
| [LiquidCrystal](https://github.com/arduino-libraries/LiquidCrystal) | Drives the LCD. Install the Arduino library through Library Manager if needed. |
| [Keypad](https://github.com/Chris--A/Keypad) | Reads the matrix keypad and detects key holds. Install **Keypad by Mark Stanley and Alexander Brevig** through Library Manager. |
| EEPROM | Stores calculation history on the Uno. Included with Arduino AVR Boards. |
| `math.h`, `stdlib.h`, `string.h`, `stdio.h` | Standard C headers provided by the toolchain |

1. Download or clone the repository. Open `SmartCalculator/SmartCalculator.ino` in the Arduino IDE.
2. Install the board package and required libraries listed above.
3. Connect the wired Uno with a USB data cable. Select **Arduino Uno** and the board's serial port.
4. Select **Verify** to compile, then **Upload** to flash the sketch.

## Modes and controls

The calculator starts in **Basic** mode. Hold `C` for about 1.5 seconds from any screen to open the main menu, then press the menu key for the mode you want. A short press of `C` clears the current input or returns to a menu, depending on the screen.

| Menu key | Mode | Operations |
| --- | --- | --- |
| `1` | Basic | Enter the first number, press `+`, `-`, `*`, or `/`, enter the second number, then tap `=`. A leading `-` enters a negative number. |
| `2` | Science | Select `1` square root, `2` power, `3` factorial, `4` percentage (divides by 100), or `5` absolute value. Tap `=` after entering the argument. For powers, tap `=` after the base, enter the exponent, and tap `=` again. Factorial accepts integers from 0 to 12. |
| `3` | Prog | Select `1` DEC, `2` BIN, or `3` HEX as the input base, then enter an unsigned value up to 65,535 in decimal. Tap `=` to convert to the next base. On the result screen, tap `=` or `+` to advance or `-` to go back through DEC, BIN, and HEX. |
| `4` | History | View up to five successful Basic and Science results saved in EEPROM, newest first. Tap `+` or `=` to move to older entries and `-` to move back toward newer entries. History remains available after a restart. |

In **Basic** and **Science**, hold `0` to enter a decimal point. Hold `=` at the start of an operand to insert `ANS`, the last successful numeric result. A leading minus sign can also precede `ANS`.

For **HEX input** in Prog mode, tap `+`, `-`, `*`, and `/` to enter `A`, `B`, `C`, and `D`, respectively. Hold `0` for `E` or hold `=` for `F`.

## Example outputs

| Mode and input | Expected LCD output |
| --- | --- |
| Basic: `55 - 88` | `= -33` |
| Basic: `0 / 0` | `Divide by zero` |
| Science: square root of `9` | `= 3` |
| Prog: convert DEC `255` | BIN `11111111`, then HEX `FF` |

## Project documentation

- [Arduino sketch](SmartCalculator/SmartCalculator.ino)
- [Hardware design](hardware/Smart_Calculator_Hardware_Design.pdf)
- `Smart_Calculator_Report.pdf` — academic report
