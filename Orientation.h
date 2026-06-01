#ifndef ORIENTATION_H
#define ORIENTATION_H

void initializeMPU();
void readMPU();

float getRoll(const int raw_y, const int raw_z, const float pitch);
float getPitch(const int raw_x, const int raw_y, const int raw_z);

void saveOrientation(const int pitch, const int roll);
void compareOrientation(const int pitch, const int roll);

#endif