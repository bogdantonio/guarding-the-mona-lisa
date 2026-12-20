#include <Wire.h>
#include <DHT.h>

#include "nano_utils.h"

// RGB led pins
#define RED_PIN 14 // A0
#define GREEN_PIN 15 // A1
#define BLUE_PIN 16 // A2

#define WARNING_SENSOR 4 // D4
#define MISSING_SENSOR 5 // D5
#define BUZZER_PIN 7
#define DHT11_PIN 9 // temperature and humidity sensor

DHT dht11(DHT11_PIN, DHT11);

bool warning = false;
bool missing = false;
bool callPolice = false; 
// temperature and humidity flags
bool tooHot = false;
bool tooHumid = false;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  dht11.begin();
  pinMode(BUZZER_PIN, OUTPUT);

  // led pins
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  // IR sensors
  pinMode(WARNING_SENSOR, INPUT);
  pinMode(MISSING_SENSOR, INPUT);
}

void loop() {
  float humi = dht11.readHumidity();
  float tempC = dht11.readTemperature();

  if (isnan(humi) || isnan(tempC)) {
    Serial.println("Failed to read from DHT11 sensor!");
  } else {
    if(humi > 53) tooHumid = true;
    else if (tempC > 20) tooHot = true;
    else{
      tooHumid = false;
      tooHot = false;
    }
  }

  int warningSensorReading = digitalRead(WARNING_SENSOR);
  if(warningSensorReading == HIGH) warning = true;
  else warning = false;
  
  if(warning) lightItUp(RED_PIN, 255, GREEN_PIN, 0, BLUE_PIN, 0);
  else lightItUp(RED_PIN, 0, GREEN_PIN, 0, BLUE_PIN, 0);

  int missingSensorReading = digitalRead(MISSING_SENSOR);
  if(missingSensorReading == LOW) missing = true;
  else missing = false;

  if(missing){ 
    // Serial.println("MISSING");
    digitalWrite(BUZZER_PIN, HIGH);
    // immediately signal police if paiting goes missing
    callPolice = true;
  }
  else{
    // Serial.println("NOT MISSING");
    digitalWrite(BUZZER_PIN, LOW);
  } 

  Wire.beginTransmission(9);
  if(callPolice) Wire.write("STOLEN\n");
  else if (tooHot) Wire.write("HOT\n");
  else if (tooHumid) Wire.write("HUMID\n");
  else Wire.write("SAFE\n");
  Wire.endTransmission();
}

//TODO: timer and nfc logic

