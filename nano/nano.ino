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
int lastSecond = -1;
volatile bool countdownEnable = false;
volatile bool callPolice = false; 
bool tooHot = false;
bool tooHumid = false;

int warningLastReading = HIGH;
int warningState = HIGH;
unsigned long warningDebounceTime = 0;

int missingLastReading = LOW;
int missingState = LOW;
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

    // if the keycard has been scanned before the police was called
    // then reset the countdown
    noInterrupts();
    if(!callPolice){
      seconds = 10;
      countdownEnable = false;
    }
    interrupts();

    if(!callPolice)
      Serial.println("Countdown was reset!");
    else
      Serial.println("Police is already on its way!");
  }

  float humdity = dht11.readHumidity();
  float tempC = dht11.readTemperature();
  if (isnan(humdity) || isnan(tempC)) {
    Serial.println("Failed to read from DHT11 sensor!");
  } else {
    tooHumid = false;
    tooHot = false;

    if(humdity > 53) 
      tooHumid = true;
    if (tempC > 20) 
      tooHot = true;
  }

  int warningSensorReading = debounceIR(WARNING_SENSOR, warningLastReading,
                                  warningState, warningDebounceTime);
  if(warningSensorReading == LOW) {
    // if presence is detected
    lightItUp(RED_PIN, 255, GREEN_PIN, 0, BLUE_PIN, 0);           
    countdownEnable = true;
  }
  else
    lightItUp(RED_PIN, 0, GREEN_PIN, 0, BLUE_PIN, 0);

  if(countdownEnable){
    noInterrupts();
    int s = seconds;
    interrupts();
    if(s != lastSecond){
      lastSecond = s;
      Serial.print("Seconds remaining until police is called: ");
      Serial.println(s);
    }
  }
  else
    lastSecond = -1;

  int missingSensorReading = debounceIR(MISSING_SENSOR, missingLastReading,
                                  missingState, missingDebounceTime);
  if(missingSensorReading == HIGH) 
    callPolice = true;

  if(callPolice){
    digitalWrite(BUZZER_PIN, HIGH);
  }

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
    tag.print();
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

