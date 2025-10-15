/*
Obstacle avoidance implementation.
Implements the avoidance state machine.
*/

#include <Arduino.h>
#include "avoid.h"
#include "motor.h"
#include "config.h"


AvoidState avoidState = AvoidState::NONE;
unsigned long avoidStart = 0;

void avoidObstacleStep() {
  unsigned long now = millis();

  switch(avoidState) {
    case AvoidState::NONE:
      driveBackward(REVERSE_SPEED);
      avoidStart = now;
      avoidState = AvoidState::BACKING;
      break;

    case AvoidState::BACKING:
      if (now - avoidStart >= REVERSE_TIME_MS) {
        turnRight(REVERSE_SPEED);
        avoidStart = now;
        avoidState = AvoidState::TURNING;
      }
      break;

    case AvoidState::TURNING:
      if (now - avoidStart >= TURN_TIME_MS) {
        stopMotors();
        avoidState = AvoidState::NONE;
      }
      break;
  }
}
