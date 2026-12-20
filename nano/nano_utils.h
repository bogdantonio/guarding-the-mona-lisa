#ifndef NANO_UTILS_H
#define NANO_UTILS_H

void lightItUp(int rpin, int red, 
               int gpin, int green, 
               int bpin, int blue);

int debounceIR(int pin, int &lastReading, int &stableState,
                unsigned long &lastDebounceTime);

#endif  // NANO_UTILS_H
