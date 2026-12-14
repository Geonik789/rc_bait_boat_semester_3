#pragma once          // include this file only once, even if several files include it
#include <Arduino.h>


void writePulseUs(uint8_t which, float us);
void escStop();

void escBegin();

void escWrite(float left, float right);