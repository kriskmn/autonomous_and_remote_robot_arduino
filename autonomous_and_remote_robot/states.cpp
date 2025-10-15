/*
Robot state logic implementation.
Handles movement state transistions and integrates sensor & motor control.
*/

#include <Arduino.h>
#include "states.h"
#include "motor.h"
#include "sensor.h"
#include "avoid.h"
#include "ircontrol.h"
#include "config.h"


extern ControlMode controlMode;

RobotState robotState = RobotState::STOPPED;
float emaDist = NAN;
unsigned long lastPingMs = 0;

void runRobotLogic() {
    if (controlMode == ControlMode::MANUAL) {
        // IR remote directly controls movement
        return;
    }
    
    else {
        const unsigned long now = millis();

        // Regular measurement cycle
        // (If last ping longer ago than minimum ping interval)
        if (now - lastPingMs >= PING_INTERVAL_MS) {
            lastPingMs = now;

            float d = measureDistanceCm();
            if (isValidDistance(d)) {
            // Median from 3 samples against outliers
            static float d1 = NAN, d2 = NAN;
            float med = median3(d, d1, d2);
            d2 = d1;
            d1 = d;

            // Exponential smoothing
            if (isnan(emaDist)) emaDist = med;
            else emaDist = EMA_ALPHA * med + (1.0f - EMA_ALPHA) * emaDist;

            #ifdef DEBUG_AUTONOMOUS
                Serial.print("raw: "); Serial.print(d);
                Serial.print(" med3: "); Serial.print(med);
                Serial.print(" ema: "); Serial.println(emaDist);
            #endif
            }
        }

        // State logic with hysteresis
        if (!isnan(emaDist)) {
            switch(robotState) {
            case RobotState::FORWARD:
                if (emaDist <= STOP_THRESHOLD_CM) {
                digitalWrite(PIN_LED1, HIGH);
                stopMotors();
                robotState = RobotState::STOPPED;
                }
                break;

            case RobotState::STOPPED:
                if (emaDist >= GO_THRESHOLD_CM) {
                digitalWrite(PIN_LED1, LOW);
                driveForward(DRIVE_SPEED);
                robotState = RobotState::FORWARD;
                } else {
                avoidState = AvoidState::NONE;
                robotState = RobotState::AVOIDING;
                }
                break;

            case RobotState::AVOIDING:
                avoidObstacleStep();
                if (avoidState == AvoidState::NONE) {
                stopMotors();
                robotState = RobotState::STOPPED; 
                }
                break;
            }
        }
    }
}
