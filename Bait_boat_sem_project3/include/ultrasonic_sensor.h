#pragma once
#include <Arduino.h>

class UltrasonicSensor {
public:
  void init();
  float getDistance();
private:
  unsigned long last_measurement_time;
};


