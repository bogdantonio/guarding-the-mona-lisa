#include <Arduino.h>
#include <WiFi.h>
#include <WiFiAP.h>
#include <WiFiClient.h>
#include "esp_utils.h"

const char *SSID = "esp32-emergency-server";
const char *PASS = "esp32-emergency-pass";
const int HTTP_PORT_NO = 80;

void lightItUp(int rpin, int red, 
                int gpin, int green, 
                int bpin, int blue){
  analogWrite(rpin, red);
  analogWrite(gpin, green);
  analogWrite(bpin, blue);  
}

void printWelcomePage(WiFiClient client){
  client.println(HTTP_HEADER);
  client.println(HTML_WELCOME);
  client.println();
}

void printStolenPage(WiFiClient client){
  client.println(HTTP_HEADER);
  client.println(HTML_STOLEN);
  client.println();
}

void printHotPage(WiFiClient client){
  client.println(HTTP_HEADER);
  client.println(HTML_HOT);
  client.println();
}

void printHumidPage(WiFiClient client){
  client.println(HTTP_HEADER);
  client.println(HTML_HUMID);
  client.println();
}