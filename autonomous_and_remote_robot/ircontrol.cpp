/*
IR remote control implementation using the IRremote library.
*/

#include <Arduino.h>
#include <IRremote.h>
#include "ircontrol.h"
#include "motor.h"
#include "states.h"
#include "config.h"


IRrecv irrecv(PIN_IR_RECEIVER);
decode_results results;
ControlMode controlMode = ControlMode::AUTONOMOUS; // Start in autonomous mode

void initIR() {
    IrReceiver.begin(PIN_IR_RECEIVER, ENABLE_LED_FEEDBACK); // Start the IR receiver
    Serial.println("IR receiver ready.");
}

void handleIRInput() {
    if (IrReceiver.decode()) {
        unsigned long code = IrReceiver.decodedIRData.decodedRawData;

        static unsigned long lastCode = 0;
        static unsigned long lastCodeTime = 0;
        unsigned long now = millis();

        // Debouncing: ignore the same code if it is repeated within 300ms
        if (code == lastCode && (now - lastCodeTime < 300)) {
            IrReceiver.resume();
            return;
        }
        lastCode = code;
        lastCodeTime = now;

        #ifdef DEBUG_REMOTE
            Serial.print("IR code: ");
            Serial.println(code, HEX);

            IrReceiver.printIRResultShort(&Serial);
        #endif

        // Button Remote Control - Code
        // 0 - E916FF00
        // 1 - F30CFF00
        // 2 - E718FF00
        // 3 - A15EFF00
        // 4 - F708FF00
        // 5 - E31CFF00
        // 6 - A55AFF00
        // 7 - BD42FF00
        // 8 - AD52FF00
        // 9 - B54AFF00

        // Handle commands from remote control
        switch (code) {
            // Toggle between modes
            case 0xE916FF00: // Button "0"
                if (controlMode == ControlMode::AUTONOMOUS) {
                    // Switch to manual
                    controlMode = ControlMode::MANUAL;
                    Serial.println("Switched to MANUAL mode.");
                    stopMotors(); // Stop and wait
                }
                else {
                    // Switch to autonomous
                    controlMode = ControlMode::AUTONOMOUS;
                    Serial.println("Switched to AUTONOMOUS mode.");
                    driveForward(DRIVE_SPEED); // Immediately start driving forward
                }
                break;

            // Manual driving controls
            case 0xE718FF00: // Button "2"
                if (controlMode == ControlMode::MANUAL) driveForward(DRIVE_SPEED);
                break;
            
            case 0xAD52FF00: // Button "8"
                if (controlMode == ControlMode::MANUAL) driveBackward(REVERSE_SPEED);
                break;

            case 0xF30CFF00: // Button "1"
                if (controlMode == ControlMode::MANUAL) driveForwardLeft(DRIVE_SPEED);
                break;

            case 0xA15EFF00: // Button "3"
                if (controlMode == ControlMode::MANUAL) driveForwardRight(DRIVE_SPEED);
                break;

            case 0xBD42FF00: // Button "7"
                if (controlMode == ControlMode::MANUAL) driveBackwardLeft(REVERSE_SPEED);
                break;

            case 0xB54AFF00: // Button "9"
                if (controlMode == ControlMode::MANUAL) driveBackwardRight(REVERSE_SPEED);
                break;

            case 0xF708FF00: // Button "4"
                if (controlMode == ControlMode::MANUAL) turnLeft(DRIVE_SPEED);
                break;

            case 0xA55AFF00: // Button "6"
                if (controlMode == ControlMode::MANUAL) turnRight(DRIVE_SPEED);
                break;

            case 0xE31CFF00: // Button "5"
                if (controlMode == ControlMode::MANUAL) stopMotors();
                break;

            default:
                #ifdef DEBUG_REMOTE
                    Serial.print("Unknown IR code: ");
                    Serial.println(code, HEX);
                #endif
                break;
        }

        // LED feedback to indicate whether manual or autonomous mode is activated
        digitalWrite(PIN_LED2, controlMode == ControlMode::MANUAL ? HIGH : LOW);

        IrReceiver.resume(); // Prepare for receiving next value
    }
}
