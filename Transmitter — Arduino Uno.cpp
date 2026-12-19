/*
 * TRANSMITTER - Arduino Uno
 * Pin 9  -> LiFi LED
 * Pin 10 -> ESP8266 RX (voltage divider)
 * Pin 11 -> ESP8266 TX
 */
#include <SoftwareSerial.h>
SoftwareSerial espSerial(11, 10); // RX=11, TX=10

#define LIFI_TX 9
const unsigned long BIT_DURATION = 5000;
String currentMode = "LIFI";

void setup() {
  Serial.begin(115200);
  espSerial.begin(9600);
  pinMode(LIFI_TX, OUTPUT);
  digitalWrite(LIFI_TX, LOW);
  Serial.println("Transmitter Ready.");
  Serial.println("Type a message and press Enter.");
}

void loop() {
  // Check mode switch from ESP8266
  if (espSerial.available()) {
    String feedback = espSerial.readStringUntil('\n');
    feedback.trim();
    if (feedback == "MODE_WIFI") {
      currentMode = "WIFI";
      Serial.println(">>> LiFi FAILED! Switched to WiFi.");
    } else if (feedback == "MODE_LIFI") {
      currentMode = "LIFI";
      Serial.println(">>> LiFi restored! Switched back to LiFi.");
    }
  }

  // Read message from Serial Monitor
  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();
    if (msg.length() > 0) {
      if (currentMode == "LIFI") {
        Serial.println("Sending via LiFi...");
        sendLiFi(msg);
        // Also tell ESP8266 to standby with this message in case NACK comes
        espSerial.println(msg);
      } else {
        Serial.println("Sending via WiFi...");
        espSerial.println(msg);
      }
    }
  }
}

void sendLiFi(String msg) {
  sendByte(0xAA); // START FRAME
  delay(25);
  for (int i = 0; i < msg.length(); i++) {
    char c = msg[i];
    digitalWrite(LIFI_TX, HIGH);
    delayMicroseconds(BIT_DURATION);
    for (int b = 7; b >= 0; b--) {
      bool bit = (c >> b) & 1;
      digitalWrite(LIFI_TX, bit ? HIGH : LOW);
      delayMicroseconds(BIT_DURATION);
    }
    digitalWrite(LIFI_TX, LOW);
    delayMicroseconds(BIT_DURATION);
    delay(25);
  }
  sendByte(0x55); // END FRAME
  delay(25);
}

void sendByte(byte val) {
  digitalWrite(LIFI_TX, HIGH);
  delayMicroseconds(BIT_DURATION);
  for (int b = 7; b >= 0; b--) {
    bool bit = (val >> b) & 1;
    digitalWrite(LIFI_TX, bit ? HIGH : LOW);
    delayMicroseconds(BIT_DURATION);
  }
  digitalWrite(LIFI_TX, LOW);
  delayMicroseconds(BIT_DURATION);
}