#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <RTClib.h>

LiquidCrystal_I2C lcd(0x3F, 16, 2);
RTC_DS3231 rtc;

const int greenPin  = 2;
const int yellowPin = 3;
const int redPin    = 4;
const int buzzerPin = 6;
const int buttonPin = 7;

const int targetHour   = 10;
const int targetMinute = 50;

const int yellowWindowMinutes = 30;

int dosesTakenToday = 0;
bool doseConfirmedToday = false;
int lastDay = -1;

void printLine(int row, const char* text) {
  lcd.setCursor(0, row);
  lcd.print("                ");
  lcd.setCursor(0, row);
  lcd.print(text);
}

void printTwoDigits(int num) {
  if (num < 10) lcd.print("0");
  lcd.print(num);
}

void setAlarmOutput(bool active) {
  digitalWrite(buzzerPin, active ? HIGH : LOW);
}

void setup(