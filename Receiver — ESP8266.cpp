/*
 * RECEIVER - ESP8266
 * Receives WiFi UDP messages -> forwards to Arduino
 * Receives ACK/NACK from Arduino -> forwards to TX ESP8266
 */
#include <ESP8266WiFi.h>
#include <WiFiUDP.h>

const char* ssid     = "PMEC";
const char* password = "123456789";
unsigned int port = 4210;

WiFiUDP Udp;
IPAddress txESP_IP; // auto-captured from first UDP packet

void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Udp.begin(port);
  Serial.println("RX_WIFI_READY");
}

void loop() {
  // Check WiFi UDP messages
  int packetSize = Udp.parsePacket();
  if (packetSize) {
    char buf[128];
    int len = Udp.read(buf, 127);
    if (len > 0) buf[len] = '\0';
    String msg = String(buf);
    msg.trim();

    // Auto-capture TX ESP IP from incoming packet
    txESP_IP = Udp.remoteIP();

    // Forward message to Arduino for LCD display
    if (msg != "ACK" && msg != "NACK") {
      Serial.println(msg); // Arduino reads this and displays on LCD
    }
  }

  // Check ACK/NACK from Arduino -> forward to TX ESP8266
  if (Serial.available()) {
    String feedback = Serial.readStringUntil('\n');
    feedback.trim();
    if (feedback == "ACK" || feedback == "NACK") {
      Udp.beginPacket(txESP_IP, port);
      Udp.print(feedback);
      Udp.endPacket();
    }
  }
}