# Week 2 - Lock State Machine - Preeti Kabadagi

## Project Link
Wokwi: https://wokwi.com/projects/482940594408203265

## PIN
Default PIN: 1234

## States
1. LOCKED - Lock band hai, LCD pe "LOCKED - Enter PIN"
2. ENTERING - PIN type ho raha hai, LCD pe **** dikhta hai
3. UNLOCKED - Sahi PIN pe Servo 90 degree ghumta hai, LCD pe "ACCESS GRANTED"
4. LOCKOUT - 3 baar galat PIN dalne pe 10 sec ke liye lock

## Features
- PIN Masking with ****
- Auto-lock after 10 seconds
- Lockout after 3 wrong attempts
- Buzzer feedback on every key press

## Parts Used
- Arduino Uno
- 4x4 Keypad
- 16x2 LCD I2C (0x27)
- SG90 Servo
- Buzzer

## Wiring
- Keypad R1-R4 to D9,D8,D7,D6 | C1-C4 to D5,D4,D3,D2
- LCD SDA to A4, SCL to A5, VCC to 5V, GND to GND
- Servo PWM to D10, V+ to 5V, GND to GND
- Buzzer + to D12, - to GND

## Waveform
![Waveform](waveform.png)

## Video Demo
https://youtu.be/iiXv318lWeI
