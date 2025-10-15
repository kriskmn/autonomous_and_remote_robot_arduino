/*
Hardware pin initialization.
*/

#include <Arduino.h>
#include "config.h"


uint16_t PING_INTERVAL_MS = 60; // HC-SR04 (ultrasonic sensor) minimum ping interval

void setupPins() {
    pinMode(PIN_TRIG, OUTPUT);
    pinMode(PIN_ECHO, INPUT);

    pinMode(PIN_RIGHT_FORWARD, OUTPUT);
    pinMode(PIN_RIGHT_REVERSE, OUTPUT);
    pinMode(PIN_LEFT_FORWARD, OUTPUT);
    pinMode(PIN_LEFT_REVERSE, OUTPUT);

    pinMode(PIN_LED1, OUTPUT);
    pinMode(PIN_LED2, OUTPUT);

    pinMode(PIN_IR_RECEIVER, INPUT);

    digitalWrite(PIN_TRIG, LOW);
    digitalWrite(PIN_LED1, LOW);
    digitalWrite(PIN_LED2, LOW);
}