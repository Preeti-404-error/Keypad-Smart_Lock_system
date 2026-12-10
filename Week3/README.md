# Week 3 - Smart Lock with Security Features

## Project Overview
This project is an upgraded version of the Smart Lock system built using Arduino Uno in Wokwi Simulator.
In Week 2, we made a basic door lock with keypad and LCD. In Week 3, we added advanced security features like lockout system, PIN change option, EEPROM storage, buzzer alerts and auto-lock.

This system is useful for home security, office doors, hostel rooms and smart lockers where only authorized persons should get access.

## Demo Video / Simulation
- Wokwi Simulator is used for testing
- Press Play in Wokwi to start simulation
- Enter PIN using 4x4 Keypad and see result on LCD

## Features

### 1. Correct PIN Unlock
- Default PIN is `1234`
- Enter `1234` + `#` to unlock the door
- Servo motor rotates to 90 degrees
- Green LED turns ON
- LCD shows "Access Granted" and "Door Open 5 sec"
- Buzzer gives long beep

### 2. Lockout System - Anti Brute Force
- If user enters wrong PIN 3 times continuously
- System gets locked for 30 seconds
- LCD shows "Too Many Wrong!" and "Locked 30 sec"
- LCD shows live countdown timer
- During lockout, keypad does not accept any input
- After 30 seconds, system automatically unlocks and shows welcome screen
- Buzzer gives triple beep on lockout

### 3. Change PIN Feature
- Press `A` key to change PIN
- First enter OLD PIN for verification
- If OLD PIN is correct, system asks for NEW PIN
- Enter NEW PIN + `#`
- New PIN is saved in EEPROM
- LCD shows "PIN Changed!" and "Saved in EEPROM"
- If OLD PIN is wrong, it shows "Wrong OLD PIN!" and goes back

### 4. EEPROM Storage - Permanent Memory
- PIN is stored in EEPROM at address 0
- Even after Arduino is powered OFF or Reset is pressed, PIN remains saved
- On startup, system reads PIN from EEPROM
- If no valid PIN is found in EEPROM, default PIN `1234` is saved

### 5. Auto-Lock Feature
- After door is unlocked, it stays open for 5 seconds
- After 5 seconds, door automatically locks
- Servo goes back to 0 degrees
- Green LED OFF, Red LED ON
- LCD shows welcome screen again

### 6. Master Reset Feature
- Press `D` key at any time to reset PIN
- PIN resets back to default `1234`
- New PIN is saved in EEPROM
- LCD shows "PIN Reset to 1234"

### 7. Buzzer Alerts using tone()
- Short beep (50ms) on every key press
- Long beep (200ms) on access granted
- Double beep on wrong PIN
- Triple beep on lockout
- Note: In Wokwi, digitalWrite does not work for buzzer, so tone() function is used

### 8. LED Indicators
- Green LED = Door Open / Access Granted
- Red LED = Door Locked / Access Denied
- LEDs help to know door status from far

### 9. Clear Input
- Press `*` key to clear entered PIN
- Useful if wrong digit is pressed by mistake

## Components Used

- Arduino Uno - Main microcontroller
- 4x4 Membrane Keypad - For PIN entry
- 16x2 LCD with I2C Module (Address 0x27) - For displaying messages
- Servo Motor SG90 - Acts as door lock
- Buzzer - For sound alerts
- Green LED - Door open indicator
- Red LED - Door locked indicator
- 2x 220 Ohm Resistors - For LEDs
- Jumper Wires and Breadboard

## Connections / Wiring

| Component | Arduino Pin |
| :--- | :--- |
| Keypad Row 1 | 9 |
| Keypad Row 2 | 8 |
| Keypad Row 3 | 7 |
| Keypad Row 4 | 6 |
| Keypad Col 1 | 5 |
| Keypad Col 2 | 4 |
| Keypad Col 3 | 3 |
| Keypad Col 4 | 2 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| LCD VCC | 5V |
| LCD GND | GND |
| Servo Signal | 10 |
| Servo VCC | 5V |
| Servo GND | GND |
| Buzzer + | 11 |
| Buzzer - | GND |
| Green LED | 12 |
| Red LED | 13 |

## How to Use

1. Open Wokwi project
2. Press Play button to start simulation
3. LCD will show "Enter PIN:" and "A=Change D=Reset"
4. Enter PIN: `1234`
5. Press `#` to confirm
6. If PIN is correct - Door Opens for 5 seconds
7. If PIN is wrong - LCD shows "Wrong PIN!" and Attempts count
8. After 3 wrong attempts - System locks for 30 seconds
9. To Change PIN - Press `A`, Enter Old PIN, Enter New PIN, Press `#`
10. To Reset PIN - Press `D`, PIN becomes `1234` again
11. To Clear input - Press `*`

## Keypad Functions Table

| Key | Function |
| :--- | :--- |
| 0-9 | Enter PIN digits |
| # | Confirm / Enter PIN |
| * | Clear input |
| A | Change PIN mode |
| D | Reset PIN to 1234 |
| B, C | Not used |

## Code Explanation

- `Keypad.h` - For reading keypad input
- `LiquidCrystal_I2C.h` - For I2C LCD display
- `Servo.h` - For controlling servo motor
- `EEPROM.h` - For saving PIN permanently
- `savePINToEEPROM()` - Saves PIN in EEPROM
- `checkPIN()` - Checks entered PIN with stored PIN
- `unlockDoor()` - Opens door, Servo 90 deg, Green LED ON
- `lockDoor()` - Closes door, Servo 0 deg, Red LED ON
- `showWelcome()` - Shows welcome screen on LCD
- `beep()` - Single beep using tone()
- `wrongBeep()` - Double beep for wrong PIN
- `millis()` - Used for lockout timer and auto-lock without blocking code
- `tone()` - Used for buzzer sound

## What I Learned

- How EEPROM works for permanent storage on Arduino Uno
- Difference between EEPROM and normal variables - Variables erase on reset, EEPROM does not
- How to use `millis()` for non-blocking lockout timer instead of `delay()`
- How to use `tone()` for buzzer in Wokwi because digitalWrite does not produce sound
- How to implement lockout system to prevent brute force attacks
- How to implement PIN change with old PIN verification for security
- Debugging real errors:
    - `EEPROM.commit()` error - This function is only for ESP32, not for Arduino Uno, so it should be removed
    - Forward declaration error - Functions with String parameter need to be declared at top in Wokwi
    - `pin was not declared` error - Solved by adding function declarations at top
- How to write professional README and document project on GitHub

## Testing Results

- Correct PIN 1234 tested - Door opened, Servo rotated 90 degrees, Green LED ON, LCD showed Access Granted
- Wrong PIN tested - LCD showed Wrong PIN, Attempts 1/3, 2/3
- 3 Wrong PINs tested - System locked for 30 seconds, Countdown shown on LCD, Keypad blocked
- After 30 seconds tested - System auto-unlocked and showed welcome screen
- PIN Change tested - Changed PIN from 1234 to 5678, new PIN worked
- EEPROM tested - After Reset / Power OFF, new PIN still worked, old PIN did not work
- Master Reset tested - Pressed D, PIN reset to 1234, 1234 worked again
- Auto-Lock tested - Door auto-locked after 5 seconds
- Buzzer tested - Key press beep, wrong PIN double beep, lockout triple beep all worked

## Future Improvements

- Add RFID / Fingerprint for extra security
- Add Admin PIN and User PIN separately
- Add OTP verification using GSM module
- Add LCD backlight timeout to save power
- Add real door with DC motor instead of servo
- Add IoT control using ESP32 and mobile app

## Files in this Folder

- `sketch.ino` - Main Arduino code for Smart Lock
- `diagram.json` - Wokwi wiring diagram file
- `README.md` - Project documentation file

## Author

Preeti - Microsoft Student Ambassador | ECE Student
Smart Lock Project - Week 3 - Altrion Program
