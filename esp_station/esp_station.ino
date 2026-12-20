#include <WiFi.h>
#include <WiFiAP.h>
#include <WiFiClient.h>
#include <Wire.h>
#include <ESP32Servo.h>
#include "esp_utils.h"

#define RED_PIN 18
#define GREEN_PIN 17
#define BLUE_PIN 16

#define SERVO_PIN 15

Servo gateServo;

String reportLine = "";
bool reportFinished = false;

bool policeIncoming = false;
bool onFire = false;
bool wet = false;

WiFiServer HttpServer(HTTP_PORT_NO);

void setup() {
  Serial.begin(115200);

  // serve setup
  if (!WiFi.softAP(SSID, PASS)) {
    Serial.println(SETUP_ERROR);

    while (1)
      ;
  }

  const IPAddress accessPointIP = WiFi.softAPIP();
  const String webServerInfoMessage = SETUP_SERVER_START + accessPointIP.toString()
                                      + SETUP_SERVER_PORT + HTTP_PORT_NO;

  // start the server
  HttpServer.begin();
  Serial.println(webServerInfoMessage);

  // setup I2C communication
  Wire.begin(9);
  Wire.onReceive(receiveEmergency);

  // servo on GPIO SERVO_PIN
  gateServo.attach(SERVO_PIN);
  gateServo.write(0);

  // RGB led output pins
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  ledWork(); // to rest the led
}

void loop() {
  if (reportFinished) {
    reportFinished = false;
    Serial.println("Received report: " + reportLine);

    // enable/disable flags for each type of emergency
    if (reportLine == "STOLEN") {
      gateServo.write(90);  // close the gate
      policeIncoming = true;
      onFire = wet = false;
    } else if (reportLine == "HOT") {
      onFire = true;
      policeIncoming = wet = false;
    } else if (reportLine == "HUMID") {
      wet = true;
      policeIncoming = onFire = false;
    } else policeIncoming = onFire = wet = false;

    // reset the report line
    reportLine = "";
  }
  
  ledWork();

  // server logic
  WiFiClient client = HttpServer.available();
 
  if (client) {
    Serial.println(INFO_NEW_CLIENT);

    while (client.connected()) {
      if (client.available()) {
        String line = client.readStringUntil('\n');

        if (line == "\r") {
          break;
        }
      }
    }

    if (policeIncoming) printStolenPage(client);
    else if (onFire) printHotPage(client);
    else if (wet) printHumidPage(client);
    else printWelcomePage(client);

    // close the connection
    client.stop();
    Serial.println(INFO_DISCONNECT_CLIENT);
    Serial.println();
  }

}

void receiveEmergency(int bytes) {
  while (Wire.available()) {
    char c = (char)Wire.read();
    if (c == '\n') reportFinished = true;
    else if (c != '\r') reportLine += c;
  }
}

void ledWork(){
  if (policeIncoming) {
    lightItUp(RED_PIN, 255, GREEN_PIN, 0, BLUE_PIN, 0);
    delay(300);
    lightItUp(RED_PIN, 0, GREEN_PIN, 0, BLUE_PIN, 255);
    delay(300);
  } else if (onFire) {
    lightItUp(RED_PIN, 255, GREEN_PIN, 0, BLUE_PIN, 0);
    delay(300);
    lightItUp(RED_PIN, 255, GREEN_PIN, 165, BLUE_PIN, 0);
    delay(300);
    lightItUp(RED_PIN, 255, GREEN_PIN, 255, BLUE_PIN, 0);
    delay(300);
    lightItUp(RED_PIN, 255, GREEN_PIN, 165, BLUE_PIN, 0);
    delay(300);
  } else if (wet) {
    lightItUp(RED_PIN, 0, GREEN_PIN, 255, BLUE_PIN, 255);
  } else {
    lightItUp(RED_PIN, 0, GREEN_PIN, 0, BLUE_PIN, 0);
  }
}
