#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include "RTClib.h"

#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);
RTC_DS3231 rtc;

// Function to print numbers in 2-digit format
void printTwoDigits(int number) {
  if (number < 10) {
    Serial.print("0");
  }
  Serial.print(number);
}

void setup() {
  Serial.begin(9600);

  // SPI + RFID setup
  SPI.begin();
  mfrc522.PCD_Init();

  // RTC setup
  if (!rtc.begin()) {
    Serial.println("RTC not found!");
    while (1);
  }

  Serial.println("System Ready. Scan card...");
}

void loop() {

  // Check for new RFID card
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  DateTime now = rtc.now();

  Serial.println("---------------");

  // Print UID
  Serial.print("UID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  // Print Date
  Serial.print("Date: ");
  printTwoDigits(now.day());
  Serial.print("/");
  printTwoDigits(now.month());
  Serial.print("/");
  Serial.println(now.year());

  // Print Time
  Serial.print("Time: ");
  printTwoDigits(now.hour());
  Serial.print(":");
  printTwoDigits(now.minute());
  Serial.print(":");
  printTwoDigits(now.second());
  Serial.println();

  Serial.println("---------------");

  delay(2000); // Avoid multiple scans
}