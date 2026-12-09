#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myServo;
const int SERVO_PIN = 10;
const int BUZZER_PIN = 12;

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

enum State { LOCKED, ENTERING, UNLOCKED, LOCKOUT };
State currentState = LOCKED;

String correctPIN = "1234";
String enteredPIN = "";
int wrongAttempts = 0;
unsigned long unlockTime = 0;
unsigned long lockoutTime = 0;

void showLocked();
void lockDoor();
void checkPIN();
void beep(int ms);

void setup() {
  myServo.attach(SERVO_PIN);
  myServo.write(0);
  pinMode(BUZZER_PIN, OUTPUT);
  lcd.init();
  lcd.backlight();
  showLocked();
}

void loop() {
  char key = keypad.getKey();

  if (currentState == LOCKOUT) {
    if (millis() - lockoutTime > 10000) {
      wrongAttempts = 0;
      currentState = LOCKED;
      showLocked();
    }
    return;
  }

  if (currentState == UNLOCKED) {
    if (millis() - unlockTime > 10000) {
      lockDoor();
    }
    return;
  }

  if (key) {
    if (currentState == LOCKED) {
      currentState = ENTERING;
      enteredPIN = "";
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Enter PIN:");
    }

    if (currentState == ENTERING) {
      if (key >= '0' && key <= '9') {
        if (enteredPIN.length() < 4) {
          enteredPIN += key;
          lcd.setCursor(0, 1);
          for (int i = 0; i < enteredPIN.length(); i++) {
            lcd.print("*");
          }
          beep(100);
        }
        if (enteredPIN.length() == 4) {
          checkPIN();
        }
      }
      else if (key == '*' || key == '#') {
        enteredPIN = "";
        lcd.setCursor(0, 1);
        lcd.print("                ");
      }
    }
  }
}

void checkPIN() {
  if (enteredPIN == correctPIN) {
    currentState = UNLOCKED;
    wrongAttempts = 0;
    myServo.write(90);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ACCESS GRANTED");
    lcd.setCursor(0, 1);
    lcd.print("Door Open!");
    beep(300);
    delay(200);
    beep(300);
    unlockTime = millis();
  } else {
    wrongAttempts++;
    beep(500);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WRONG PIN!");
    lcd.setCursor(0, 1);
    lcd.print("Attempt: ");
    lcd.print(wrongAttempts);
    lcd.print("/3");
    delay(1500);
    if (wrongAttempts >= 3) {
      currentState = LOCKOUT;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("LOCKOUT!");
      lcd.setCursor(0, 1);
      lcd.print("Wait 10 sec");
      beep(1000);
      lockoutTime = millis();
    } else {
      currentState = LOCKED;
      enteredPIN = "";
      showLocked();
    }
  }
}

void lockDoor() {
  myServo.write(0);
  currentState = LOCKED;
  enteredPIN = "";
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Auto-Locked");
  delay(1000);
  showLocked();
}

void showLocked() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LOCKED");
  lcd.setCursor(0, 1);
  lcd.print("Enter PIN:");
}

void beep(int ms) {
  tone(BUZZER_PIN, 1000, ms);
  delay(ms);
  noTone(BUZZER_PIN);
}
