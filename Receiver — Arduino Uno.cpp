/*
 * RECEIVER - Arduino Uno
 * A0     -> BPW34 photodiode
 * Pin 10 -> ESP8266 RX (voltage divider)
 * Pin 11 -> ESP8266 TX
 */
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

SoftwareSerial espSerial(11, 10);
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define LIFI_RX    A0
#define BIT_PERIOD 5000
#define HALF_BIT   1800
#define THRESHOLD  400

String lifiBuffer = "";
unsigned long lastLiFiActivity = 0;
bool expectingLiFi = false;

void setup() {
  Serial.begin(115200);
  espSerial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("SAFE COMM SYS");
  lcd.setCursor(0, 1);
  lcd.print("SCANNING...");
  delay(2000);
  lcd.clear();
  lcd.print("SYSTEM READY");
}

void loop() {
  // Check LiFi
  if (analogRead(LIFI_RX) > THRESHOLD) {
    receiveLiFiChar();
  }

  // Check WiFi message from ESP8266
  if (espSerial.available()) {
    String msg = espSerial.readStringUntil('\n');
    msg.trim();
    if (msg.length() > 0) {
      displayMessage(msg, "WiFi");
    }
  }

  // LiFi timeout -> send NACK only if transmission started but didn't finish
  if (expectingLiFi && millis() - lastLiFiActivity > 5000) {
    expectingLiFi = false;
    if (lifiBuffer.length() > 0) {
      // Partial data received = LiFi failed mid-transmission
      lifiBuffer = "";
      espSerial.println("NACK");
      Serial.println("LiFi FAILED mid-msg! NACK sent.");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("LiFi LOST!");
      lcd.setCursor(0, 1);
      lcd.print("Using WiFi...");
    }
  }
}

void receiveLiFiChar() {
  delayMicroseconds(HALF_BIT + BIT_PERIOD);

  byte data = 0;
  for (int i = 7; i >= 0; i--) {
    int val = (analogRead(LIFI_RX) + analogRead(LIFI_RX) + analogRead(LIFI_RX)) / 3;
    if (val > THRESHOLD) data |= (1 << i);
    delayMicroseconds(BIT_PERIOD);
  }
  delayMicroseconds(BIT_PERIOD);

  lastLiFiActivity = millis();

  if (data == 0xAA) {
    // START FRAME
    lifiBuffer = "";
    expectingLiFi = true;
    return;
  }

  if (data == 0x55) {
    // END FRAME - full message received
    if (lifiBuffer.length() > 0) {
      displayMessage(lifiBuffer, "LiFi");
      lifiBuffer = "";
      expectingLiFi = false;
      espSerial.println("ACK");
      Serial.println("LiFi OK! ACK sent.");
    }
    return;
  }

  if (data >= 32 && data <= 126) {
    lifiBuffer += (char)data;
    Serial.print((char)data);
    if (lifiBuffer.length() >= 64) lifiBuffer = "";
  }
}

void displayMessage(String msg, String channel) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(channel + ":" + msg.substring(0, 14));
  lcd.setCursor(0, 1);
  if (msg.length() > 14)
    lcd.print(msg.substring(14, 30));
  Serial.print("RECEIVED via ");
  Serial.print(channel);
  Serial.print(": ");
  Serial.println(msg);
}