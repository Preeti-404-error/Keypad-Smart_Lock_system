// Week 3 - Smart Lock with Security Features
// Wokwi Live Demo: https://wokwi.com/projects/483030350254696449
// GitHub: Smart Lock Project

#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo door;

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rp[ROWS] = {9, 8, 7, 6};
byte cp[COLS] = {5, 4, 3, 2};
Keypad kp = Keypad(
  makeKeymap(keys),
  rp,
  cp,
  ROWS,
  COLS
);

int SV = 10;
int BZ = 11;
int GL = 12;
int RL = 13;
int EA = 0;
int PL = 4;

String inp = "";
String pin = "1234";
int wrong = 0;
bool lock = false;
unsigned long ls = 0;
unsigned long ut = 0;
bool open = false;
bool chg = false;
bool old = false;

void save(String p);
void welcome();
void beep(int ms);
void wbeep();
void check();
void unlock();
void lockD();

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  door.attach(SV);
  door.write(0);
  pinMode(BZ, OUTPUT);
  pinMode(GL, OUTPUT);
  pinMode(RL, OUTPUT);
  String ep = "";
  for (int i = 0; i < PL; i++) {
    char c = EEPROM.read(EA + i);
    if (c >= '0' && c <= '9') {
      ep += c;
    }
  }
  if (ep.length() == PL) {
    pin = ep;
  } else {
    save(pin);
  }
  digitalWrite(RL, HIGH);
  welcome();
}

void loop() {
  if (lock) {
    unsigned long rem = 30;
    rem = rem - (millis() - ls) / 1000;
    lcd.setCursor(0, 0);
    lcd.print("LOCKED! Wait:  ");
    lcd.setCursor(0, 1);
    lcd.print("Time: ");
    lcd.print(rem);
    lcd.print(" sec   ");
    if (millis() - ls >= 30000) {
      lock = false;
      wrong = 0;
      welcome();
    }
    return;
  }
  if (open) {
    if (millis() - ut > 5000) {
      lockD();
    }
  }
  char k = kp.getKey();
  if (k) {
    beep(50);
    if (k == 'D') {
      pin = "1234";
      save(pin);
      lcd.clear();
      lcd.print("PIN Reset to");
      lcd.setCursor(0, 1);
      lcd.print("1234");
      delay(1500);
      welcome();
      return;
    }
    if (k == 'A') {
      if (!chg) {
        chg = true;
        old = true;
        inp = "";
        lcd.clear();
        lcd.print("Enter OLD PIN:");
      }
      return;
    }
    if (k == '#') {
      check();
      return;
    }
    if (k == '*') {
      inp = "";
      lcd.setCursor(0, 1);
      lcd.print("                ");
      return;
    }
    if (k >= '0' && k <= '9') {
      if (inp.length() < PL) {
        inp += k;
        lcd.setCursor(inp.length() - 1, 1);
        lcd.print("*");
      }
    }
  }
}

void check() {
  if (inp.length() != PL) {
    lcd.clear();
    lcd.print("Enter 4 digits!");
    delay(1000);
    welcome();
    inp = "";
    return;
  }
  if (chg) {
    if (old) {
      if (inp == pin) {
        old = false;
        inp = "";
        lcd.clear();
        lcd.print("Enter NEW PIN:");
      } else {
        lcd.clear();
        lcd.print("Wrong OLD PIN!");
        wbeep();
        delay(1200);
        chg = false;
        welcome();
      }
    } else {
      pin = inp;
      save(pin);
      lcd.clear();
      lcd.print("PIN Changed!");
      lcd.setCursor(0, 1);
      lcd.print("Saved in EEPROM");
      delay(1500);
      chg = false;
      welcome();
    }
    inp = "";
    return;
  }
  if (inp == pin) {
    unlock();
  } else {
    wrong++;
    lcd.clear();
    lcd.print("Wrong PIN!");
    lcd.setCursor(0, 1);
    lcd.print("Attempts: ");
    lcd.print(wrong);
    lcd.print("/3");
    wbeep();
    delay(1200);
    if (wrong >= 3) {
      lock = true;
      ls = millis();
      lcd.clear();
      lcd.print("Too Many Wrong!");
      lcd.setCursor(0, 1);
      lcd.print("Locked 30 sec");
      beep(300);
      delay(200);
      beep(300);
      delay(200);
      beep(300);
    } else {
      welcome();
    }
  }
  inp = "";
}

void unlock() {
  open = true;
  ut = millis();
  wrong = 0;
  door.write(90);
  digitalWrite(GL, HIGH);
  digitalWrite(RL, LOW);
  lcd.clear();
  lcd.print("Access Granted");
  lcd.setCursor(0, 1);
  lcd.print("Door Open 5 sec");
  beep(200);
}

void lockD() {
  open = false;
  door.write(0);
  digitalWrite(GL, LOW);
  digitalWrite(RL, HIGH);
  welcome();
}

void save(String p) {
  for (int i = 0; i < PL; i++) {
    EEPROM.write(EA + i, p[i]);
  }
}

void welcome() {
  lcd.clear();
  lcd.print("Enter PIN:");
  lcd.setCursor(0, 1);
  lcd.print("A=Change D=Reset");
}

void beep(int ms) {
  tone(BZ, 1000);
  delay(ms);
  noTone(BZ);
}

void wbeep() {
  beep(150);
  delay(100);
  beep(150);
}
