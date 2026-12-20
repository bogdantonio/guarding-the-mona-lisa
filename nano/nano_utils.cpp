#include <Arduino.h>
#include "nano_utils.h"

void lightItUp(int rpin, int red, 
               int gpin, int green, 
               int bpin, int blue){
  analogWrite(rpin, red);
  analogWrite(gpin, green);
  analogWrite(bpin, blue);  
}

int debounceIR(int pin, int &lastReading, int &stableState,
                unsigned long &lastDebounceTime){
  int reading = digitalRead(pin);

  if(reading != lastReading){
    lastDebounceTime = millis();
    lastReading = reading;
  }

  if(millis() - lastDebounceTime >= 50){
    stableState = reading;
  }

  return stableState;
}
