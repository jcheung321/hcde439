// libraries
#include <LiquidCrystal.h>
#include <Wire.h>
#include <RTClib.h>

// initialize clock
RTC_DS1307 rtc;
uint32_t startUnixTime;

// set pin numbers
// tilt
const int switchPin = 12;
const int ledPin = 5; // green LED

// lcd
const int rs = 6;
const int enable = 7;
const int d4 = 8;
const int d5 = 9;
const int d6 = 10;
const int d7 = 11;

// tilt switch default 0
int switchVal = 0;

// "meds taken" banner vals
unsigned long banner = 0;
bool showBanner = false;

// set up lcd
LiquidCrystal lcd(rs, enable, d4, d5, d6, d7);

void setup() {
  // set pin modes
  pinMode(switchPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);

  // rtc pins

  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  // Print a message to the LCD.
  lcd.print("Calibrating...");

  // set up clock?
  Serial.begin(115200);
  Serial.println("Initialize RTC module");
  
  Wire.begin();
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }
  startUnixTime = rtc.now().unixtime();
  // set the cursor to column 0, line 0
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Meds last taken:");
  lcd.setCursor(0, 1);
}

void loop() {
  lcd.setCursor(0, 0);
  lcd.print("Meds last taken:");

  switchVal = digitalRead(switchPin);

  // display clock via lcd
  // elapsed time = current timestamp minus start time
  uint32_t elapsed = rtc.now().unixtime() - startUnixTime;

  // Convert total elapsed seconds into hours, minutes, seconds
  uint8_t hours = (elapsed % 86400) / 3600;
  uint8_t minutes = (elapsed % 3600) / 60;
  uint8_t seconds = elapsed % 60;

  // tilted
  if (switchVal == LOW) {
    digitalWrite(ledPin, HIGH); // turn green LED on
    startUnixTime = rtc.now().unixtime(); // reset clock
    showBanner = true; // turn on "meds taken"
    banner = millis(); // start clock on "meds taken"
  } else {
    // Print formatted elapsed time to lcd
    lcd.setCursor(0, 1);
    digitalWrite(ledPin, LOW); // turn green LED off
    if (hours < 10) lcd.print('0');
    lcd.print(hours); lcd.print(':');
    if (minutes < 10) lcd.print('0');
    lcd.print(minutes); lcd.print(':');
    if (seconds < 10) lcd.print('0');
    lcd.print(seconds);
  }

  // show banner 3s
  if (showBanner) {
    lcd.setCursor(0, 1); // second row
    lcd.print("Meds taken!"); // write "meds taken"
    if (millis() - banner >= 1000) { // keep it on for 1s
      showBanner = false; // turn off
      lcd.clear();
    }
  }

  delay(200);
}
