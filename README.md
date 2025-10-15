# Autonomous and Remote-Controlled Robot (Arduino)

This project implements a **two-motor differential-drive robot** that can operate in two modes:
1. **Autonomous mode:** The robot drives forward and uses an ultrasonic sensor to detect and avoid obstacles automatically.
2. **Manual (remote) mode:** The robot is controlled via an **infrared (IR) remote control** using the [Arduino-IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote) library.

The project runs on an Arduino Nano (or other models) and uses simple DC motors, an HC-SR04 ultrasonic sensor, and a standard 38 kHz IR receiver.

---

## Features

* Dual operating modes: **Autonomous** or **Manual** mode.
* **Smooth motor control** using PWM outputs.
* **Filtered distance sensing** with exponential smoothing and median filtering.
* **Status LEDs**:
  - LED1: obstacle detected
  - LED2: remote/manual mode active
* **Easily expandable** for additional sensors or motor drivers.

---

## Hardware Requirements

| Component                              | Quantity | Notes                                     |
| -------------------------------------- | -------- | ----------------------------------------- |
| Arduino Nano                           | 1        | Main controller                           |
| HC-SR04 ultrasonic sensor              | 1        | For obstacle detection                    |
| IR receiver module (38 kHz)            | 1        | For remote control input                  |
| IR remote control                      | 1        | Any standard remote supported by IRremote |
| L298N / L293D or similar motor driver  | 1        | To drive the DC motors                    |
| DC motors + wheels                     | 2        | Differential drive                        |
| LEDs + resistors                       | 2        | Status indicators                         |
| Power source                           | 1        | Separate supply for motors recommended    |
| Breadboard + jumper wires              | -        | For wiring connections                    |


---

## Wiring

| Signal                  | Pin (Arduino Nano) | Description             |
| ----------------------- | ------------------ | ----------------------- |
| **Ultrasonic Trigger**  | D11                | Output to HC-SR04 TRIG  |
| **Ultrasonic Echo**     | D12                | Input from HC-SR04 ECHO |
| **IR Receiver Signal**  | D2                 | Input from IR receiver  |
| **Left Motor Forward**  | D6                 | PWM                     |
| **Left Motor Reverse**  | D9                 | PWM                     |
| **Right Motor Forward** | D5                 | PWM                     |
| **Right Motor Reverse** | D3                 | PWM                     |
| **Status LED 1**        | D8                 | Obstacle indicator      |
| **Status LED 2**        | D10                | Manual mode indicator   |

**Important**:
If possible, supply the motors from a separate battery or power rail than the Arduino and the sensors.
Connect all grounds together.

---

## Key Parameters

The key parameters are defined in `config.h`:

| Parameter           | Default | Description                           |
| ------------------- | ------- | ------------------------------------- |
| `DRIVE_SPEED`       | 255     | Motor speed in forward/turn           |
| `REVERSE_SPEED`     | 255     | Motor speed for reversing             |
| `STOP_THRESHOLD_CM` | 12.0    | Distance (cm) to stop                 |
| `GO_THRESHOLD_CM`   | 15.0    | Distance (cm) to resume motion        |
| `EMA_ALPHA`         | 0.35    | Filter smoothing factor               |
| `REVERSE_TIME_MS`   | 500     | Time (ms) to reverse during avoidance |
| `TURN_TIME_MS`      | 500     | Time (ms) to turn during avoidance    |

You might want to adapt these parameters based on your desired driving behaviour.

---

## Debugging Options

You can enable optional serial debug output by uncommenting the following lines in `config.h`:

```cpp
//#define DEBUG_AUTONOMOUS
//#define DEBUG_REMOTE
```

Ensure the Serial Monitor baud rate matches `Serial.begin(4800)`.

---

## Required Arduino Libraries

### IRremote

This project uses the Arduino IRremote library version 4.5.0.

To install the library via Arduino IDE:

1. Go to **Sketch** → **Include Library** → **Manage Libraries**.
2. Search for **IRremote**.
3. Select version **4.5.0**.
4. Click **Install**.

The repository and documentation of the Arduino IRremote library can be found here: [Arduino-IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote).

---

## License

This project is licensed under the **MIT License** - see the **LICENSE** file for details.
