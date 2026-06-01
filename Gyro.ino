/* ABOUT
*/

/* NOTES
  SCL and SDA
  - SDA (Serial Data) is responsible for sending data back and fourth. SCL (Serial Clock) is resposible for sync between the module and the controller.
  - Works on I2C protocol

  Reading bytes
  - Byte register:
    - 0x3b - ACCEL_XOUT_H
    - Ox3c - ACCEL_XOUT_L
    - 0x3D	ACCEL_YOUT_H
    - 0x3E	ACCEL_YOUT_L
    - 0x3F	ACCEL_ZOUT_H
    - 0x40	ACCEL_ZOUT_L
    - 0x41	TEMP_OUT_H
    - 0x42	TEMP_OUT_L
    - 0x43	GYRO_XOUT_H
    - 0x44	GYRO_XOUT_L
    - 0x45	GYRO_YOUT_H
    - 0x46	GYRO_YOUT_L
    - 0x47	GYRO_ZOUT_H
    - 0x48	GYRO_ZOUT_L
*/

#include <Wire.h>
#include <iostream>
#include <iomanip>

using namespace std;

#include "Orientation.h"
#include "ButtonHandler.h"
#include "LightHandler.h"

void printAccl(const int, const int, const int);

// 16 bit int 
int16_t gyroX, gyroY, gyroZ;
int16_t acclX, acclY, acclZ;

// Saved pitch and roll  
float pitchSave = 0;
float rollSave = 0;

const uint16_t MPU_ADDRESS = 0x68;

void setup() {

  Serial.begin(115200);

  delay(200);

  // Initialize
  initializeButton();
  initializeMPU();
  initializeLights();
  
  delay(3000);

  Serial.println("Device initialized!");

}

void loop() {
  
  // Begin reading mpu
  readMPU();

  // Reads the high byte, shifts it 8 bits in the int16_t. Reads second byte, and or operator merges them together
  acclX = Wire.read() << 8 | Wire.read();   acclY = Wire.read() << 8 | Wire.read();   acclZ = Wire.read() << 8 | Wire.read();

  // Convert to degrees to calculate the pitch and roll 
  float pitch = getPitch(acclX, acclY, acclZ);
  float roll = getRoll(acclY, acclZ, pitch);

  // If button is pressed, save pitch and roll
  if (buttonPressed()) {
    saveOrientation(pitch, roll);
  }

  // Compare current pitch and roll to saved if saved
  compareOrientation(pitch, roll);
  
  delay(1000);

}

void printAccl(const int x, const int y, const int z) {

  // Print gyroscope
  Serial.println("=== Accelerometer ===");
  Serial.print("| X: ");
  Serial.print(x);

  Serial.print(" | Y: ");
  Serial.print(y);

  Serial.print(" | Z: ");
  Serial.println(z);

}
