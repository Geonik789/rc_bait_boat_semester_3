#include <Arduino.h>
#include <math.h>
#include "rc_input.h"
#include "mixer.h"
#include "config.h"
#include "esc_output.h"
#include "test_signal.h"
#include "ultrasonic_sensor.h"


UltrasonicSensor ultrasonicSensor;   // one global sensor object, used in setup() and loop()

void setup() {
  Serial.begin(115200);

  escBegin();                        // outputs go to neutral FIRST, before anything else

#if LOOPBACK_TEST
  pinMode(PIN_TEST_THROTTLE, OUTPUT);
  pinMode(PIN_TEST_STEERING, OUTPUT);
  digitalWrite(PIN_TEST_THROTTLE, LOW);
  digitalWrite(PIN_TEST_STEERING, LOW);
#endif

testSignalsBegin();   // does nothing if LOOPBACK_TEST is 0
  rcBegin();
  ultrasonicSensor.init();

  delay(2000);                       // neutral for 2 s so the ESCs can arm
  Serial.println("Ready");
}

void loop() {

testSignalsUpdate();

  // Only run the control part every LOOP_MS milliseconds
  static uint32_t lastRun = 0;
  uint32_t now = millis();
  if (now - lastRun < LOOP_MS) return;
  lastRun = now;
 ultrasonicSensor.getDistance();

  // Remembered between runs of loop() ("static")
  static bool     armed = false;
  static uint32_t signalGoodSince = 0;
  static uint32_t lastPrint = 0;

  float throttle = rcThrottle();
  float steering = rcSteering();
  bool  signalOk = rcSignalOk();

  float left = 0.0f, right = 0.0f;

  if (!signalOk) {
    // FAILSAFE: signal lost -> stop immediately and require re-arming
    armed = false;
    signalGoodSince = 0;
    escStop();
  } else {
    if (signalGoodSince == 0) signalGoodSince = now;

    // ARMING: stay disarmed until the signal is steady and the sticks are centred
    if (!armed &&
        (now - signalGoodSince) > ARM_AFTER_OK_MS &&
        fabsf(throttle) < ARM_BAND && fabsf(steering) < ARM_BAND) {
      armed = true;
    }

    if (armed) {
      if (Stopboat == 1) {
        // OBSTACLE: both thrusters to neutral, decided BEFORE anything is written to the ESCs.
        // (Later, to block only forward thrust and still allow reverse, replace this
        //  branch with:  if (throttle > 0.0f) throttle = 0.0f;  and run the mixer as usual.)
        left  = 0.0f;
        right = 0.0f;
        escStop();
      } else {
        Mix m = mixDifferential(throttle, steering);
        left  = m.left;
        right = m.right;
        escWrite(left, right);
      }
    } else {
      escStop();
    }
  }

  // Print a status line 5 times a second
  if (now - lastPrint >= 2000) {
    lastPrint = now;
    Serial.printf("signal=%d armed=%d  thr=%.2f str=%.2f  ->  L=%.2f R=%.2f\n",
                  signalOk, armed, throttle, steering, left, right);
  }
}
  