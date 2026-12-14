#pragma once          // include this file only once, even if several files include it
#include <Arduino.h>


struct Mix {
  float left;   
  float right;   
};

// Turns throttle and steering (-1..+1) into a command for each thruster.
Mix mixDifferential(float throttle, float steering);
