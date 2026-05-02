#include "RTClib.h"
#include <Streaming.h>
#include <LiquidCrystal_I2C.h>
#include <Chrono.h>
#include <Keypad.h>
#include <EEPROM.h>


#define SOIL_PIN A2
#define RAIN_PIN A3
#define SELONOID_PIN 2
#define MOTOR_PIN_A 3
#define MOTOR_PIN_B 4

Chrono myChrono;

const byte ROWS = 4;
const byte COLS = 4;

char hexaKeys[ROWS][COLS] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};

byte rowPins[ROWS] = { 5, 6, 7, 8 };
byte colPins[COLS] = { 9, 10, 11, 12 };
Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);
char customKey;
int mode;
int soilMin = 50;       //address 10
int minTimeClose = 9;   //address 20
int maxTimeClose = 12;  //address 30
bool isOpen = true;
int delayValve = 60;  //address 40
bool isValveOn = false;
String str = "";
void setup() {
  Serial.begin(9600);
  Serial.setTimeout(100);

  lcd.begin();
  lcd.backlight();
  if (!rtc.begin()) {
    Serial.println("Error in RTC");
    lcd.setCursor(0, 0), lcd << F("======ERROR=====");
    lcd.setCursor(0, 1), lcd << F("    RTC Failed  ");
    while (true) {
    }
  }
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  pinMode(SOIL_PIN, INPUT);
  pinMode(RAIN_PIN, INPUT);
  pinMode(SELONOID_PIN, OUTPUT), digitalWrite(SELONOID_PIN, HIGH);
  pinMode(MOTOR_PIN_A, OUTPUT), digitalWrite(MOTOR_PIN_A, HIGH);
  pinMode(MOTOR_PIN_B, OUTPUT), digitalWrite(MOTOR_PIN_B, HIGH);
  lcd.setCursor(0, 0), lcd << F("      GAIA      ");
  lcd.setCursor(0, 1), lcd << F("     ONLINE     ");

   soilMin = EEPROM.read(10);
   minTimeClose = EEPROM.read(20);
   maxTimeClose = EEPROM.read(30);
   delayValve = EEPROM.read(40);

  delay(2000);
  lcd.clear();
}

void loop() {
  // testRTC();
  // testLCD();
  // Serial<<getSoilReading()<<endl; //test soild reading
  // Serial<<isRaining()<<endl; //test rain sensor
  // testingProccess();
  // keypadTest();
  normalProcess();
}

void normalProcess() {
  DateTime now;
  int soilReading;
  customKey = customKeypad.getKey();
  if (customKey) {
    if (customKey == 'A') {
      mode = 10;
      str = String(soilMin);
      lcd.clear();
    } else if (customKey == 'B') {
      mode = 20;
      str = String(minTimeClose);
      lcd.clear();
    } else if (customKey == 'C') {
      mode = 30;
      str = String(maxTimeClose);
      lcd.clear();
    } else if (customKey == 'D') {
      mode = 40;
      str = String(delayValve);
      lcd.clear();
    }
  }
  switch (mode) {
    case 0:
      now = rtc.now();
      soilReading = getSoilReading();

      lcd.setCursor(0, 0), lcd << F("    ") << now.hour() << F(":") << now.minute() << F(":") << now.second() << F("  ");
      lcd.setCursor(0, 1), lcd << F("MOISTURE: ") << soilReading << F("%  ");
      if (isRaining()) {
        Serial << "RAINING" << endl;
        if (isOpen) {
          closeRoof();
          isOpen = false;
        }

      } else if (now.minute() >= minTimeClose && now.minute() < maxTimeClose) {
        Serial << "TIMED" << endl;

        if (isOpen) {
          closeRoof();
          isOpen = false;
        }
      } else {
        Serial << "None" << endl;

        if (!isOpen) {
          openRoof();
          isOpen = true;
        }
      }

      if (isValveOn) {
        if (myChrono.hasPassed(1000L * delayValve)) {
          if (soilReading < soilMin) {

            myChrono.restart();
          } else {
            valveOff();
            isValveOn = false;
          }
        }
      } else {
        if (soilReading < soilMin) {
          valveOn();
          isValveOn = true;
          myChrono.restart();
        }
      }


      break;

    case 10:
      lcd.setCursor(0, 0), lcd << F("Minimum Moisture");
      lcd.setCursor(0, 1), lcd << str << F("  ");
      if (customKey) {
        if (customKey == '*') {
          str.trim();
          if (str != "") {
            soilMin = str.toInt();
            EEPROM.write(10, soilMin);

            lcd.clear();
            mode = 0;
          }
        } else if (customKey == '#') {
          str = "";
          lcd.clear();
        } else if (customKey != 'A' && customKey != 'B' && customKey != 'C' && customKey != 'D' && customKey != '*' && customKey != '#') {
          str = str + customKey;
        }
      }
      break;

    case 20:
      lcd.setCursor(0, 0), lcd << F("START TIME");
      lcd.setCursor(0, 1), lcd << str << F("  ");
      if (customKey) {
        if (customKey == '*') {
          str.trim();
          if (str != "") {
            minTimeClose = str.toInt();
            EEPROM.write(20, minTimeClose);

            lcd.clear();
            mode = 0;
          }
        } else if (customKey == '#') {
          str = "";
          lcd.clear();
        } else if (customKey != 'A' && customKey != 'B' && customKey != 'C' && customKey != 'D' && customKey != '*' && customKey != '#') {
          str = str + customKey;
        }
      }
      break;

    case 30:
      lcd.setCursor(0, 0), lcd << F("END TIME");
      lcd.setCursor(0, 1), lcd << str << F("  ");
      if (customKey) {
        if (customKey == '*') {
          str.trim();
          if (str != "") {
            maxTimeClose = str.toInt();
            EEPROM.write(30, maxTimeClose);

            lcd.clear();
            mode = 0;
          }
        } else if (customKey == '#') {
          str = "";
          lcd.clear();
        } else if (customKey != 'A' && customKey != 'B' && customKey != 'C' && customKey != 'D' && customKey != '*' && customKey != '#') {
          str = str + customKey;
        }
      }
      break;


    case 40:
      lcd.setCursor(0, 0), lcd << F("Valve Delay");
      lcd.setCursor(0, 1), lcd << str << F("  ");
      if (customKey) {
        if (customKey == '*') {
          str.trim();
          if (str != "") {
            delayValve = str.toInt();
                                      EEPROM.write(40, delayValve);

            lcd.clear();
            mode = 0;
          }
        } else if (customKey == '#') {
          str = "";
          lcd.clear();
        } else if (customKey != 'A' && customKey != 'B' && customKey != 'C' && customKey != 'D' && customKey != '*' && customKey != '#') {
          str = str + customKey;
        }
      }
      break;
  }
}

void testingProccess() {
  if (Serial.available()) {
    String reading = Serial.readString();
    Serial << reading << endl;
    reading.trim();
    if (reading == "0") {
      digitalWrite(MOTOR_PIN_A, HIGH);
      digitalWrite(MOTOR_PIN_B, HIGH);
    } else if (reading == "1") {
      digitalWrite(MOTOR_PIN_A, HIGH);
      digitalWrite(MOTOR_PIN_B, LOW);
    } else if (reading == "2") {
      digitalWrite(MOTOR_PIN_A, LOW);
      digitalWrite(MOTOR_PIN_B, HIGH);
    }
  }
}

void keypadTest() {
  customKey = customKeypad.getKey();
  if (customKey) {
    Serial << customKey << endl;
  }
}

void stopRoof() {
  digitalWrite(MOTOR_PIN_A, HIGH);
  digitalWrite(MOTOR_PIN_B, HIGH);
}

void closeRoof() {
  digitalWrite(MOTOR_PIN_A, HIGH);
  digitalWrite(MOTOR_PIN_B, LOW);
  delay(5500);
  digitalWrite(MOTOR_PIN_A, HIGH);
  digitalWrite(MOTOR_PIN_B, HIGH);
}

void openRoof() {
  digitalWrite(MOTOR_PIN_A, LOW);
  digitalWrite(MOTOR_PIN_B, HIGH);
  delay(4300);
  digitalWrite(MOTOR_PIN_A, HIGH);
  digitalWrite(MOTOR_PIN_B, HIGH);
}
void valveOn() {
  digitalWrite(SELONOID_PIN, LOW);
}
void valveOff() {
  digitalWrite(SELONOID_PIN, HIGH);
}
bool isRaining() {
  return !digitalRead(RAIN_PIN);
}
int getSoilReading() {
  // 300 == 100% soil
  // 1024 == 0%
  int soilReadingRaw = analogRead(SOIL_PIN);
  int soildReading = map(soilReadingRaw, 300, 1024, 100, 0);
  return constrain(soildReading, 0, 100);
}
void testLCD() {
  lcd.setCursor(0, 0), lcd << F("   HELLO WORLD  ");
  lcd.setCursor(0, 1), lcd << F("     START !    ");
}

void testRTC() {
  DateTime now = rtc.now();
  Serial << now.year() << "/" << now.month() << "/" << now.day() << " " << now.hour() << ":" << now.minute() << ":" << now.second() << endl;
}
