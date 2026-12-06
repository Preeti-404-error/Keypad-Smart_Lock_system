#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo lockServo;
const int buzzerPin = 12;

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
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String correctPIN = "1234";
String enteredPIN = "";

void beep(int times) {
  for (int i = 0; i < times; i++) {
    tone(buzzerPin, 1000, 200);
    delay(300);
    noTone(buzzerPin);
    delay(150);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Enter PIN:");
  lockServo.attach(10);
  lockServo.write(0);
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    Serial.print("Key Pressed: ");
    Serial.println(key);
    if (key == '*') {
      enteredPIN = "";
      lockServo.write(0);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Enter PIN:");
      lcd.setCursor(0, 1);
      lcd.print("LOCKED");
    }
    else if (key == '#') {
      if (enteredPIN == correctPIN) {
        lockServo.write(90);
        beep(1);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("UNLOCKED");
        lcd.setCursor(0, 1);
        lcd.print("Welcome!");
      } else {
        lockServo.write(0);
        beep(3);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("WRONG PIN!");
        lcd.setCursor(0, 1);
        lcd.print("Try Again");
        delay(1500);
        enteredPIN = "";
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Enter PIN:");
      }
    }
    else if (key >= '0' && key <= '9') {
      if (enteredPIN.length() < 4) {
        enteredPIN += key;
        lcd.setCursor(0, 1);
        lcd.print("PIN: ");
        for (int i = 0; i < enteredPIN.length(); i++) {
          lcd.print("*");
        }
        lcd.print("    ");
      }
    }
  }
}
