#include "ButtonHandler.h"
#include "LightHandler.h"
#include "Arduino.h"

#include <iostream>

using namespace std;

const int buttonPin = 12;

void initializeButton() {
  pinMode(buttonPin, INPUT_PULLUP);
}

// Detect button press - return bool
bool buttonPressed() {
  
  if (digitalRead(buttonPin) == LOW) {
    blueLightOn();
    return true;
  } 

  return false;

}

