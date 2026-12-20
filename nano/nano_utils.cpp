#include "nano_utils.h"
#include <Arduino.h>

void lightItUp(int rpin, int red, 
                int gpin, int green, 
                int bpin, int blue){
  analogWrite(rpin, red);
  analogWrite(gpin, green);
  analogWrite(bpin, blue);  
}
