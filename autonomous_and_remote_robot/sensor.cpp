/*
Ultrasonic sensor implementation.
Implements safe measurement with filtering.
*/

#include <Arduino.h>
#include "sensor.h"
#include "config.h"


float measureDistanceCm() {
  // Safe trigger-sequence
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  // With timeout, avoids delay in case of missing echo
  // (Wait maximum of ECHO_TIMEOUT_US for LOW -> HIGH change on PIN_ECHO)
  unsigned long dur = pulseIn(PIN_ECHO, HIGH, ECHO_TIMEOUT_US);
  if (dur == 0) return NAN;

  // Calculate distance based on speed of sound (0.0343 cm/us)
  float dist = (dur * 0.0343f) / 2.0f;
  return dist;
}

bool isValidDistance(float cm) {
  // Filter NaN, too short or too long distance
  return !isnan(cm) && cm > 0.5f && cm < 400.0f;
}

// Median of 3 values
float median3(float a, float b, float c) {
  // Replace NANs as good as possible by existing values
  if (isnan(a)) a = isnan(b) ? c : b;
  if (isnan(b)) b = a;
  if (isnan(c)) c = b;

  if (a > b) swap(a, b);
  if (b > c) swap(b, c);
  if (a > b) swap(a, b);
  return b;
}

// Swap values of two variables
template<typename T> void swap(T &x, T &y) {
  T t = x;
  x = y;
  y = t;
}
