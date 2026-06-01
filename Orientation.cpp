#include "Orientation.h"
#include "LightHandler.h"

#include <math.h>
#include <iomanip>
#include <iostream>

#include <Arduino.h>
#include <Wire.h>

using namespace std;

// MPU Address
const uint16_t MPU_ADDRESS = 0x68;

void initializeMPU() {
  // SCL = 21, SDA = 22
  // DATA PIN MUST COME FIRST, THEN CLOCK
  Wire.begin(22, 21);

  // MPU Initialization
  Wire.beginTransmission(MPU_ADDRESS);        // Establishes connection for data to transfer
  Wire.write(0x6B);                           // Sends byte to transmission buffer - asking to access register 0x6B - Power Management 1 register
  Wire.write(0x00);                           // Will write this to register 0x6B - "wakes up" MPU
}

void readMPU () {
    // Starts reading from byte 0x3B
  Wire.beginTransmission(MPU_ADDRESS);
  Wire.write(0x3B);
  Wire.endTransmission(true);

  // Request 14 bytes of data from byte 0x3B
  // Wire.requestFrom(address, quantity, stop?)
  Wire.requestFrom(MPU_ADDRESS, 6, true);
}

// For pitch and roll calculations
#define PI 3.14159265358979323846

float getPitch(const int raw_x, const int raw_y, const int raw_z) {

  float sensitivity = 16384.0; // Set on module

  // Gives us measurement of force in g's
  float gx = raw_x / sensitivity;
  float gy = raw_y / sensitivity;
  float gz = raw_z / sensitivity;

  // Calculates using g's to give us degrees
  float pitch = atan2(-gx, sqrt(gy * gy + gz * gz)) * 180 / PI; 
  //cout << "Pitch: " << fixed << setprecision(2) << pitch << " degrees" << endl;

  return pitch;
}

float getRoll(const int raw_y, const int raw_z, const float pitch) {

  // Roll unstable if Pitch is nearing getting upside down. If so, return -1.
  if (abs(pitch) > 85) {
    return -1;
  }

  float sensitivity = 16384.0; // Set on module

  // Gives us measurement of force in g's
  float gy = raw_y / sensitivity; 
  float gz = raw_z / sensitivity;

  // Calculates using g's to give us degrees
  float roll  = atan2(gy, gz) * 180.0 / PI;
  //cout << "Roll: " << fixed << setprecision(2) << roll << " degrees" << endl;

  return roll;

}

int savedPitch = 0;
int savedRoll = 0;

bool compare = false;

// Save orientation and allow to compare
void saveOrientation(const int pitch, const int roll) {
  savedPitch = pitch;
  savedRoll = roll;
  cout << "SAVED - PITCH: " << savedPitch << " | ROLL: " << savedRoll << endl;

  compare = true;
}

// Compare orientation and signal if the same or not
void compareOrientation(const int pitch, const int roll) {

// Must be w/in 5 degrees for match
  if (compare) {
    if ((savedPitch <= pitch + 5 && savedPitch >= pitch - 5) && (savedRoll <= roll + 5 && savedRoll >= roll - 5)) {
      blueLightOff();
      greenLightOn();
      delay(200);
    } else {
      blueLightOn();
      greenLightOff();
      delay(200);
    }
  }
}




