# 🔐 Keypad Smart Lock System

An IoT-based Smart Lock System built on **Arduino + Wokwi** with secure hashed PIN storage, smart lockout, and auto-relock.

🔗 **Live Demo (Wokwi):** https://wokwi.com/projects/483043415023575041
👩‍💻 **Author:** Preeti Kabadagi
🎓 **Electronics & Communication Student, DRAIT**
🎓 **Microsoft Learn Student Ambassador**

---

## 🎥 Demo Video

🎬 **[Click Here to Watch Demo Video](https://github.com/Preeti-404-error/Keypad-Smart_Lock_system/blob/main/Week4_Demo_Preeti.mp4)**

> ▶️ Live Wokwi simulation in the video!
> ✅ **Test Result in Video:** Passed: 24 | Failed: 0

---

## ✨ Features

- 🔑 **6-digit PIN** to unlock the door — Default PIN: `123456`
- 🔐 **Salted Hash PIN Storage** — PIN is never stored directly in EEPROM, only Salt + FNV-1a Hash is stored
- 💾 **EEPROM Permanent Storage** — PIN, attempts and lockout level are saved even after power loss
- ⏱️ **Smart Lockout** — After 3 wrong PINs, lockout time doubles every time: 30s → 60s → 120s → 240s → 480s (max)
- 🔒 **Auto-Relock** — Door locks automatically 5 seconds after unlocking
- ⏳ **Entry Timeout** — If no key is pressed for 10 seconds, entry is cancelled
- 🔄 **PIN Change** — New PIN can be set only after verifying the Old PIN, with confirmation
- 👁️ **Masked Entry** — LCD shows `******` instead of real digits
- 📟 **LCD + Buzzer + LEDs** — Every status on LCD, with Buzzer beep + Red/Green LED
- ⚙️ **Servo Motor** — Lock = 0°, Unlock = 90°
- 🐶 **Watchdog Timer** — Arduino restarts automatically if the code hangs
- 🧪 **Built-in Self-Test** — 24 tests run automatically on startup, PASS/FAIL shown in Serial Monitor

---

## 🧩 Components Used

- Arduino Uno
- Membrane Keypad 4x4
- 16x2 LCD (I2C)
- Servo Motor (SG90)
- Buzzer
- LED Red + LED Green
- Resistors 220Ω x 2

---

## 📁 Files in this Repo
**States:** `LOCKED` -> `ENTERING` -> `UNLOCKED` -> `LOCKOUT` -> `CHG_OLD` -> `CHG_NEW` -> `CHG_CONFIRM`

**PIN Change Flow:**
Press `A` -> Enter Old PIN + `#` -> Enter New PIN + `#` -> Confirm PIN + `#` -> PIN CHANGED ✅

**Security:**
PIN is saved with Salt + Hash. A different Hash is generated every time, so the real PIN cannot be recovered from EEPROM.

---

## ✅ Test Checklist — 10 Scenarios

| # | Test Scenario | Expected Result | Status |
| :--- | :--- | :--- | :--- |
| 1 | Enter correct PIN `123456` + `#` | Door unlocks, Green LED ON, Servo 90° | ✅ Pass |
| 2 | Enter wrong PIN once | "WRONG PIN", 2 tries left | ✅ Pass |
| 3 | Enter wrong PIN 3 times | LOCKOUT 30 sec, Buzzer ON, Keys ignored | ✅ Pass |
| 4 | Enter PIN during lockout | PIN not accepted, countdown shown | ✅ Pass |
| 5 | Enter correct PIN after lockout ends | Door unlocks | ✅ Pass |
| 6 | Change PIN after verifying Old PIN | "PIN CHANGED" shown | ✅ Pass |
| 7 | Unlock with new PIN, try with old PIN | New works, old fails | ✅ Pass |
| 8 | Enter wrong confirm PIN in PIN change | "PINS DIFFER", old PIN remains same | ✅ Pass |
| 9 | Power OFF and ON again | New PIN remembered from EEPROM | ✅ Pass |
| 10 | Enter 5-digit PIN (short PIN) | "NEED 6 DIGITS", attempt not counted | ✅ Pass |

**Total in Self-Test:** Passed: 24 | Failed: 0

---

## 🛠️ Tech Stack

Arduino | C++ | EEPROM | Salted Hash (FNV-1a) | LCD I2C | Keypad | Servo | Watchdog | Wokwi | IoT

---

## 👩‍💻 Author

**Preeti Kabadagi**
- Electronics & Communication Student, DRAIT
- Microsoft Learn Student Ambassador
- GitHub: https://github.com/Preeti-404-error
- LinkedIn: https://www.linkedin.com/in/preetikabadagi2005
- Email: Preetikabadagi013@gmail.com

---

⭐ If you like this project, don't forget to Star it!

© 2026 Preeti Kabadagi

- `sketch.ino` — Main Arduino code (PIN hash, lockout, servo, LCD, self-test)
- `diagram.json` — Wokwi circuit diagram / wiring
- `Week4_Demo_Preeti.mp
