# Keypad-Based Door Lock System

## 🔐 Project Overview
A smart door lock system using Arduino UNO, 4x4 Keypad, 16x2 LCD (I2C), Servo Motor and Buzzer.

User enters a 4-digit PIN on keypad. If PIN is correct, servo unlocks the door. If wrong, buzzer alerts.

## ▶️ Live Simulation (Wokwi)
👉 [Click here to run in Wokwi](https://wokwi.com/projects/482640737921414145)

## 🛠️ Components Used
- Arduino UNO
- 4x4 Membrane Keypad
- 16x2 LCD Display with I2C Module
- Servo Motor (SG90)
- Buzzer
- Jumper Wires

## 🔌 Pin Connections

| Component | Arduino Pin |
| --- | --- |
| Keypad Rows | 9, 8, 7, 6 |
| Keypad Columns | 5, 4, 3, 2 |
| LCD SDA | A4 / SDA |
| LCD SCL | A5 / SCL |
| Servo Signal | 11 |
| Buzzer | 10 |
## 🔑 Default PIN 
'''
1234
'''
## ⌨️ Controls
- Enter 4-digit PIN + Press `#` to Unlock
- Press `*` to Lock Again

## 📁 Project Structure
'''
Keypad-Based-Door-Lock-System/
├── week1/
│   ├── sketch.ino
│   └── diagram.json
└── README.md
'''

## 👩‍💻 Author

Preeti-404-error
