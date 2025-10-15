/*
Pin definitions and constant parameters for the robot.
*/

#pragma once


// Pins
const uint8_t PIN_TRIG = 11; // Trigger of ultrasonic sensor
const uint8_t PIN_ECHO = 12; // Echo of ultrasonic sensor
const uint8_t PIN_IR_RECEIVER = 2; // IR receiver
const uint8_t PIN_RIGHT_FORWARD = 5; // Control right motor, PWM
const uint8_t PIN_RIGHT_REVERSE = 3; // Control right motor, PWM
const uint8_t PIN_LEFT_FORWARD = 6; // Control left motor, PWM
const uint8_t PIN_LEFT_REVERSE = 9; // Control left motor, PWM
const uint8_t PIN_LED1 = 8; // Status LED: if on, robot detected obstacle
const uint8_t PIN_LED2 = 10; // Status LED: if on, robot is remote controlled

// Ultrasonic sensor parameters
const unsigned long ECHO_TIMEOUT_US = 30000UL; // ~5m range
extern uint16_t PING_INTERVAL_MS; // HC-SR04 (ultrasonic sensor) minimum ping interval

// Distance thresholds in cm
const float STOP_THRESHOLD_CM = 12.0;
const float GO_THRESHOLD_CM = 15.0;

// Exponential moving average filter parameters
const float EMA_ALPHA = 0.35f; // Smoothing factor in range (0,1)

// Driving parameters
const uint8_t DRIVE_SPEED = 255; // Can be set in range [0,255]
const uint8_t REVERSE_SPEED = 255; // Can be set in range [0,255]
const uint16_t REVERSE_TIME_MS = 500;
const uint16_t TURN_TIME_MS = 500;

// Robot modes
enum class ControlMode {AUTONOMOUS, MANUAL};

//#define DEBUG_AUTONOMOUS
//#define DEBUG_REMOTE


// Function declarations
void setupPins();
