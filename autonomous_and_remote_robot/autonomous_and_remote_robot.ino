/*
Main sketch for the IR-controlled or autonomous robot.
Integrates IR-remote, motors, and ultrasonic module.
*/


#include "motor.h"
#include "sensor.h"
#include "avoid.h"
#include "states.h"
#include "ircontrol.h"
#include "config.h"


void setup() {
    Serial.begin(4800);
    setupPins();
    initIR();
    stopMotors();
}


void loop() {
    handleIRInput();
    runRobotLogic();
}
