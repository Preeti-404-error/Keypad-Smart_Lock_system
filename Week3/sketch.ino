#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo doorServo;

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

const int SERVO_PIN = 10;
const int BUZZER = 11;
const int GREEN_LED = 12;
const int RED_LED = 13;
const int EEPROM_ADDR = 0;
const int PIN_LENGTH = 4;

String inputPIN = "";
String storedPIN = "1234";
int wrongAttempts = 0;
bool isLockedOut = false;
unsigned long lockoutStart = 0;
unsigned long unlockTime = 0;
bool doorOpen = false;
bool changingPIN = false;
bool enteringOldPIN = false;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  doorServo.attach(SERVO_PIN);
  doorServo.write(0);
  pinMode(BUZZER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  String eepromPIN = "";
  for (int i = 0; i < PIN_LENGTH; i++) {
    char c = EEPROM.read(EEPROM_ADDR + i);
    if (c >= '0' && c <= '9') {
      eepromPIN += c;
    }
  }
  if (eepromPIN.length() == PIN_LENGTH) {
    storedPIN = eepromPIN;
  } else {
    savePINToEEPROM(storedPIN);
  }
  digitalWrite(RED_LED, HIGH);
  showWelcome();
}

void loop() {
  if (isLockedOut) {
    unsigned long rem = 30;
    rem = rem - (millis() - lockoutStart) / 1000;
    lcd.setCursor(0, 0);
    lcd.print("LOCKED! Wait:  ");
    lcd.setCursor(0, 1);
    lcd.print("Time: ");
    lcd.print(rem);
    lcd.print(" sec   ");
    if (millis() - lockoutStart >= 30000) {
      isLockedOut = false;
      wrongAttempts = 0;
      showWelcome();
    }
    return;
  }
  if (doorOpen) {
    if (millis() - unlockTime > 5000) {
      lockDoor();
    }
  }
  char key = keypad.getKey();
  if (key) {
    beep(50);
    if (key == 'D') {
      storedPIN = "1234";
      savePINToEEPROM(storedPIN);
      lcd.clear();
      lcd.print("PIN Reset to");
      lcd.setCursor(0, 1);
      lcd.print("1234");
      delay(1500);
      showWelcome();
      return;
    }
    if (key == 'A') {
      if (!changingPIN) {
        changingPIN = true;
        enteringOldPIN = true;
        inputPIN = "";
        lcd.clear();
        lcd.print("Enter OLD PIN:");
      }
      return;
    }
    if (key == '#') {
      checkPIN();
      return;
    }
    if (key == '*') {
      inputPIN = "";
      lcd.setCursor(0, 1);
      lcd.print("                ");
      return;
    }
    if (key >= '0' && key <= '9') {
      if (inputPIN.length() < PIN_LENGTH) {
        inputPIN += key;
        lcd.setCursor(inputPIN.length() - 1, 1);
        lcd.print("*");
      }
    }
  }
}

void checkPIN() {
  if (inputPIN.length() != PIN_LENGTH) {
    lcd.clear();
    lcd.print("Enter 4 digits!");
    delay(1000);
    showWelcome();
    inputPIN = "";
    return;
  }
  if
