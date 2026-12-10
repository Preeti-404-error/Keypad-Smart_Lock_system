# Week 3 - Smart Lock with Security Features

## Live Demo - Wokwi Link
**Try it live here:** https://wokwi.com/projects/483030350254696449

Click the link -> Press Play -> Enter PIN `1234` + `#` -> Door Opens!

## Project Overview
Upgraded Smart Lock system with advanced security features using Arduino Uno, 4x4 Keypad, I2C LCD, Servo Motor, Buzzer and LEDs in Wokwi.

## Features
- **Correct PIN Unlock:** Default PIN `1234` + `#` to unlock door
- **Lockout System:** 3 wrong PIN attempts = System locked for 30 seconds with countdown on LCD
- **Change PIN:** Press `A` -> Enter Old PIN -> Enter New PIN
- **EEPROM Storage:** PIN saved in EEPROM, remains saved even after power off / reset
- **Auto-Lock:** Door automatically locks after 5 seconds
- **Master Reset:** Press `D` to reset PIN back to `1234`
- **Buzzer Alerts:**
    - Short beep on key press
    - Long beep on access granted
    - Double beep on wrong PIN
    - Triple beep on lockout
- **LED Indicators:**
    - Green LED = Door Open / Access Granted
    - Red LED = Door Locked

## Components Used
- Arduino Uno
- 4x4 Membrane Keypad
- 16x2 LCD (I2C - 0x27)
- Servo Motor (Door)
- Buzzer
- Green LED + Red LED
- 2x 220 Ohm Resistors

## Connections

| Component | Arduino Pin |
| :--- | :--- |
| Keypad Rows | 9, 8, 7, 6 |
| Keypad Cols | 5, 4, 3, 2 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| Servo | 10 |
| Buzzer | 11 |
| Green LED | 12 |
| Red LED | 13 |

## How to Use
1. Open Wokwi link: https://wokwi.com/projects/483030350254696449
2. Press Play
3. Enter PIN: `1234` + `#` -> Door Opens
4. Wrong PIN 3 times -> Locked for 30 sec
5. Press `A` to Change PIN
6. Press `D` to Reset PIN to `1234`
7. Press `*` to Clear input

## What I Learned
- How EEPROM works for permanent storage on Arduino Uno
- How to use `millis()` for non-blocking lockout timer
- How to use `tone()` for buzzer in Wokwi (digitalWrite does not work)
- Debugging errors like `EEPROM.commit()` not working on Uno and forward declaration issue

## Files
- `sketch.ino` - Main Arduino code
- `diagram.json` - Wokwi wiring diagram
- `README.md` - Project documentation

## Testing
- Correct PIN 1234 tested - Door opened, Servo 90 degrees, Green LED ON
- 3 Wrong PINs tested - System locked 30 seconds
- PIN Change tested - New PIN saved in EEPROM and worked after reset
- Master Reset tested - PIN reset to 1234
## Screenshots

### Wrong PIN
![Wrong PIN](Wrong%20PIN.png)

### Right PIN - Door Open
![Right PIN](Right%20PIN.png)

### Locked for 30 sec
![Locked 30 sec](Locked%2030%20sec.png)

## Waveform
![Waveform](waveform.png)

## Author
Preeti Kabadagi
