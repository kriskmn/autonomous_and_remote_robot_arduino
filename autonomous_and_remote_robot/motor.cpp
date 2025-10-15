/*
Motor control implementation.
Functions to control the motors of the robot.
*/

#include <Arduino.h>
#include "motor.h"
#include "config.h"


void setMotor(int left, int right) {
  // speed: -255 ... +255 (negative speed means driving backwards)
  left = constrain(left, -255, 255);
  right = constrain(right, -255, 255);

  // Left
  if (left >= 0) {
    analogWrite(PIN_LEFT_FORWARD, left);
    analogWrite(PIN_LEFT_REVERSE, 0);
  } else {
    analogWrite(PIN_LEFT_FORWARD, 0);
    analogWrite(PIN_LEFT_REVERSE, -left);
  }

  // Right
  if (right >= 0) {
    analogWrite(PIN_RIGHT_FORWARD, right);
    analogWrite(PIN_RIGHT_REVERSE, 0);
  } else {
    analogWrite(PIN_RIGHT_FORWARD, 0);
    analogWrite(PIN_RIGHT_REVERSE, -right);
  }
}

void driveForward(uint8_t speed) { setMotor(speed, speed); }

void driveBackward(uint8_t speed) { setMotor(-speed, -speed); }

void turnLeft(uint8_t speed) { setMotor(-speed, speed); }

void turnRight(uint8_t speed) { setMotor(speed, -speed); }

void driveForwardLeft (uint8_t speed) { setMotor(0.5 * speed, speed); }

void driveForwardRight (uint8_t speed) { setMotor(speed, 0.5 * speed); }

void driveBackwardLeft (uint8_t speed) { setMotor(-speed, -0.3 * speed); }

void driveBackwardRight (uint8_t speed) { setMotor(-0.3 * speed, -speed); }

void stopMotors() { setMotor(0, 0); }
