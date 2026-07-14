# Arduino Math & Reaction Game

This is my Arduino mini project: a reaction game that starts with a random math quiz. After solving the quiz, the player chooses a difficulty level and presses the button that matches the illuminated LED before time runs out.

The game keeps the highest score in EEPROM, so the score is still available after the Arduino is restarted.

## Features

- Random addition, subtraction, multiplication, and division questions
- 4×4 keypad for answering the quiz and selecting a level
- Three LED and push-button targets
- Three difficulty levels
- Nine-second time-attack mode
- Faster rounds as the score increases
- Score penalty for pressing the wrong button
- Anti-cheat check for buttons held down before a round
- High score saved in EEPROM
- 16×2 I2C LCD messages and buzzer feedback

## Components

- Arduino-compatible board
- 16×2 LCD with I2C module (`0x27`)
- 4×4 matrix keypad
- 3 LEDs
- 3 current-limiting resistors for the LEDs
- 3 push buttons
- Buzzer or buzzer module
- Breadboard and jumper wires

## Pin Connections

### Keypad

| Keypad connection | Arduino pin |
| --- | --- |
| Row 1 | 9 |
| Row 2 | 8 |
| Row 3 | 7 |
| Row 4 | 6 |
| Column 1 | 5 |
| Column 2 | 4 |
| Column 3 | 3 |
| Column 4 | 2 |

### Game controls

| Component | Arduino pin |
| --- | --- |
| Buzzer | 10 |
| LED 1 | 11 |
| LED 2 | 12 |
| LED 3 | 13 |
| Button 1 | A0 |
| Button 2 | A1 |
| Button 3 | A2 |
| Random seed (unconnected analog pin) | A3 |

The buttons use Arduino's internal pull-up resistors (`INPUT_PULLUP`). Connect one side of each button to its assigned pin and the other side to GND. Each LED should be connected through a current-limiting resistor.

Connect the LCD's SDA and SCL pins to the I2C pins for the Arduino board being used. These pins differ between board models.

## Required Libraries

- [Keypad](https://docs.arduino.cc/libraries/keypad/)
- [LiquidCrystal I2C](https://www.arduino.cc/reference/en/libraries/liquidcrystal-i2c/)
- `Wire` (included with the Arduino IDE)
- `EEPROM` (included with the Arduino IDE)

The external libraries can be installed from **Tools → Manage Libraries** in the Arduino IDE.

## How to Upload

1. Clone or download this repository.
2. Open `Miniproject.ino` in the Arduino IDE.
3. Install the required libraries.
4. Select the correct board and port.
5. Check the wiring, then upload the sketch.

## How to Play

1. Solve the math question shown on the LCD.
2. Enter the answer with the keypad.
3. Press `#` to submit the answer, or `*` to clear it.
4. After a correct answer, press `1`, `2`, or `3` to choose the difficulty.
5. When an LED turns on, press its matching button as quickly as possible.
6. Score as many points as possible within nine seconds.
7. After the game ends, press any keypad key to restart with a new quiz.

### Menu controls

| Key | Action |
| --- | --- |
| `1`–`3` | Select difficulty level |
| `D` | Display the high score |
| `*` | Clear the saved high score |

## Scoring

- Correct button: **+1 point**
- Wrong button: **−1 point**, with a minimum score of zero
- Missed light: no score change

The response time becomes shorter as the score increases, down to a minimum of 350 milliseconds.
