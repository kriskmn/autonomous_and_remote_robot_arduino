/*
Motor control declarations.
*/

#pragma once

void setMotor(int left, int right);
void driveForward(uint8_t speed);
void driveBackward(uint8_t speed);
void driveForwardLeft(uint8_t speed);
void driveForwardRight(uint8_t speed);
void driveBackwardLeft(uint8_t speed);
void driveBackwardRight(uint8_t speed);
void turnLeft(uint8_t speed);
void turnRight(uint8_t speed);
void stopMotors();
