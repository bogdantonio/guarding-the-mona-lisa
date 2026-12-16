#include <Wire.h>

#define RED_PIN 14 // A0
#define GREEN_PIN 15 // A1
#define BLUE_PIN 16 // A2

#define WARNING_SENSOR 4 // D4

bool warning = false;

void setup() {
  Serial.begin(115200);

  // led pins
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  pinMode(WARNING_SENSOR, INPUT);
}

void loop() {
  int warningSensorReading = digitalRead(WARNING_SENSOR);

  if(warningSensorReading == HIGH){
    warning = true;
  }
  else{
    warning = false;
  }

  if(warning){
    lightItUp(255, 0, 0);
  }
  else
  {
    lightItUp(0, 0, 0);
  }

}

void lightItUp(int red, int green, int blue){
  analogWrite(RED_PIN, red);
  analogWrite(GREEN_PIN, green);
  analogWrite(BLUE_PIN, blue);
}
