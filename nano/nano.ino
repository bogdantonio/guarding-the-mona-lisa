#include <Wire.h>
#include <DHT.h>
#include <PN532.h>
#include <PN532_I2C.h>
#include <NfcAdapter.h>
#include <TimerOne.h>
#include "nano_utils.h"

// RGB led pins
#define RED_PIN 14 // A0
#define GREEN_PIN 15 // A1
#define BLUE_PIN 16 // A2

#define WARNING_SENSOR 4
#define MISSING_SENSOR 5
#define BUZZER_PIN 7
#define DHT11_PIN 9 // temperature and humidity sensor

DHT dht11(DHT11_PIN, DHT11);

PN532_I2C pn532_i2c(Wire);
NfcAdapter nfc = NfcAdapter(pn532_i2c);
String requiredId = "14 86 AB 05";
String presentId = "None";

volatile int seconds = 10;
volatile bool countdownEnable = false;
volatile bool callPolice = false; 
bool tooHot = false;
bool tooHumid = false;

bool warning = false;
bool previousWarning = false;
int warningLastReading = LOW;
int warningState = LOW;
unsigned long warningDebounceTime = 0;

bool missing = false;
int missingLastReading = HIGH;
int missingState = HIGH;
unsigned long missingDebounceTime = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // initiliaze timer
  Timer1.initialize(1000000);
  Timer1.attachInterrupt(keycardValidationCountdown);

  dht11.begin();
  nfc.begin();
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
  readNFC();
  if(requiredId == presentId){
    Serial.println("Keycard scanned!");
    presentId = "";

    noInterrupts();
    seconds = 10;
    callPolice = false;
    countdownEnable = warning;
    interrupts();
    if(warning) Timer1.restart();
  }

  float humi = dht11.readHumidity();
  float tempC = dht11.readTemperature();

  if (isnan(humi) || isnan(tempC)) {
    Serial.println("Failed to read from DHT11 sensor!");
  } else {
    tooHumid = false;
    tooHot = false;

    if(humi > 53) 
      tooHumid = true;
    if (tempC > 20) 
      tooHot = true;
  }

  int warningSensorReading = debounceIR(WARNING_SENSOR, warningLastReading,
                                warningState, warningDebounceTime);
  if(warningSensorReading == LOW) 
    warning = true;
  else 
    warning = false;
  
  if(warning) {
    lightItUp(RED_PIN, 255, GREEN_PIN, 0, BLUE_PIN, 0);
    if(!previousWarning) {
      noInterrupts();            
      seconds = 10;
      countdownEnable = true;
      interrupts();
      Timer1.restart();          
    }
  }
  else {
    lightItUp(RED_PIN, 0, GREEN_PIN, 0, BLUE_PIN, 0);
    countdownEnable = false;  
  }

  previousWarning = warning;

  int missingSensorReading = debounceIR(MISSING_SENSOR, missingLastReading,
                                missingState, missingDebounceTime);
  if(missingSensorReading == HIGH) 
    missing = true;
  else 
    missing = false;

  if(missing){ 
    digitalWrite(BUZZER_PIN, HIGH);
    callPolice = true; // immediately signal police 
  }
  else
    digitalWrite(BUZZER_PIN, LOW);

  Serial.println(seconds);

  Wire.beginTransmission(9);
  if(callPolice) Wire.write("STOLEN\n");
  else if (tooHot) Wire.write("HOT\n");
  else if (tooHumid) Wire.write("HUMID\n");
  else Wire.write("SAFE\n");
  Wire.endTransmission();
}

void readNFC(){
  if(nfc.tagPresent(100)){
    NfcTag tag = nfc.read();
    presentId = tag.getUidString();
  }
}

void keycardValidationCountdown(void){
  if(countdownEnable){
    if(seconds > 0) seconds--;
    
    if (seconds == 0){
      callPolice = true;
      countdownEnable = false;
    }
  }  
}

