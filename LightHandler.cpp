#include <Arduino.h>

#include "LightHandler.h"

int blueLightPin = 32;
int greenLightPin = 33;

// Initialize
void initializeLights() {
  pinMode(blueLightPin, OUTPUT);
  pinMode(greenLightPin, OUTPUT);
}


// Lights on/off
void blueLightOn() {
  digitalWrite(blueLightPin, HIGH);
}

void blueLightOff() {
  digitalWrite(blueLightPin, LOW);
}

void greenLightOn() {
  digitalWrite(greenLightPin, HIGH);
}

void greenLightOff() {
  digitalWrite(greenLightPin, LOW);
}


