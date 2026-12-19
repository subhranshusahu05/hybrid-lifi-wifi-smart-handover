/*
 * TRANSMITTER - ESP8266
 * Receives message from Arduino via Serial
 * Sends via WiFi UDP
 * Receives ACK/NACK from RX ESP8266
 * Tells Arduino to switch mode
 */
#include <ESP8266WiFi.h>
#include <WiFiUDP.h>

const char* ssid       = "PMEC";
const char* password   = "123456789";
IPAddress receiverIP(10, 127, 110, 29); // <- RX ESP8266 IP
unsigned int port = 4210;

WiFiUDP Udp;

String lastMsg       = "";
String currentMode   = "LIFI";
bool   waitingForAck = false;
unsigned long ackTimeout = 0;

void setup() {
  Serial.begin(9600); // SoftwareSerial from Arduino
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Udp.begin(port);
  Serial.println("WIFI_READY");
}

void loop() {
  // Read message from Arduino
  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();
    if (msg.length() > 0) {
      lastMsg = msg;

      if (currentMode == "WIFI") {
        // Send directly via WiFi
        Udp.beginPacket(receiverIP, port);
        Udp.print(msg);
        Udp.endPacket();
      }
      // If LIFI mode, just store lastMsg
      // Will send via WiFi only if NACK received
      waitingForAck = true;
      ackTimeout = millis();
    }
  }

  // Check ACK/NACK from RX ESP8266
  int packetSize = Udp.parsePacket();
  if (packetSize) {
    char buf[32];
    int len = Udp.read(buf, 31);
    if (len > 0) buf[len] = '\0';
    String response = String(buf);
    response.trim();

    if (response == "ACK") {
      waitingForAck = false;
      if (currentMode != "LIFI") {
        currentMode = "LIFI";
        Serial.println("MODE_LIFI"); // tell Arduino
      }

    } else if (response == "NACK") {
      waitingForAck = false;
      if (currentMode != "WIFI") {
        currentMode = "WIFI";
        Serial.println("MODE_WIFI"); // tell Arduino
      }
      // Resend last message via WiFi
      if (lastMsg.length() > 0) {
        Udp.beginPacket(receiverIP, port);
        Udp.print(lastMsg);
        Udp.endPacket();
      }
    }
  }

  // Timeout: if no ACK/NACK in 5 seconds -> assume LiFi failed
  if (waitingForAck && millis() - ackTimeout > 5000) {
    waitingForAck = false;
    if (currentMode != "WIFI") {
      currentMode = "WIFI";
      Serial.println("MODE_WIFI");
    }
    // Resend via WiFi
    if (lastMsg.length() > 0) {
      Udp.beginPacket(receiverIP, port);
      Udp.print(lastMsg);
      Udp.endPacket();
    }
  }
}