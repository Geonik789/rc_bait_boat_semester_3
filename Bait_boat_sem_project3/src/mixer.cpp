#include <math.h>
#include <Arduino.h>
#include "mixer.h"
#include "config.h"

Mix mixDifferential(float throttle, float steering) {
  float s     = steering * STEER_GAIN;
  float left  = throttle + s;
  float right = throttle - s;

  float biggest = fmaxf(fabsf(left), fabsf(right));
  if (biggest > 1.0f) {
    left  /= biggest;
    right /= biggest;
  }
  return { left, right };
}