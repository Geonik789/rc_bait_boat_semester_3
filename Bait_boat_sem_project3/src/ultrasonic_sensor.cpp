#include "ultrasonic_sensor.h"
#include "config.h"
#include <Arduino.h>
int Stopboat = 0;

void UltrasonicSensor::init() {

  pinMode(PIN_TRIG_RX, OUTPUT);
  pinMode(PIN_ECHO_TX, INPUT);
  last_measurement_time = millis();
}

float UltrasonicSensor::getDistance() {

  if (millis() - last_measurement_time < PERIOD_MS) return -1.0f;   // not due yet
  last_measurement_time = millis();

  float cm = -1.0f;
  digitalWrite(PIN_TRIG_RX, LOW);
  delayMicroseconds(50);
  digitalWrite(PIN_TRIG_RX, HIGH);
  delayMicroseconds(100);
  digitalWrite(PIN_TRIG_RX, LOW);

  // Measure how long ECHO stays HIGH (returns 0 on timeout)
  uint32_t echoUs = pulseIn(PIN_ECHO_TX, HIGH, ECHO_TIMEOUT_US);

  if (echoUs == 0) {
    Serial.println("no echo (timeout)");
    Stopboat=0; // Set the stopBoat flag to 0 when no obstacle is detected
  } else {
    cm = echoUs * 0.01715f;
    if (cm < MIN_CM) {
      Serial.printf("too close: %.1f cm (echo %lu us)\n", cm, (unsigned long)echoUs);
    } else if (cm > MAX_CM) {
      Serial.printf("out of range: %.1f cm (echo %lu us)\n", cm, (unsigned long)echoUs);
    } else {
      Serial.printf("distance: %.1f cm (echo %lu us)\n", cm, (unsigned long)echoUs);
    }
    if(cm< SaafetyDistance){
        Stopboat=1; // Set the stopBoat flag to 1 when an obstacle is detected

      Serial.println("Obstacle detected! Stopping the boat.");
    }
    if(cm>= SaafetyDistance){
        Stopboat=0; // Set the stopBoat flag to 0 when no obstacle is detected

      Serial.println("No obstacle detected. Boat can move.");
    }
  }

   
  return cm;
}