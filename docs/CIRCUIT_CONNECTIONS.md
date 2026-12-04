# Circuit Connections & Power Isolation Guide

![SHODH Circuit Wiring Diagram](../assets/images/circuit_wiring_diagram.png)

## 1. Dual-Buck Power Distribution (Critical Safety Rule)

Never power the Raspberry Pi 5 and servo/motor actuators from the same `5V` regulator. High stall currents (`1.5–2.5 A` across four robotic arm servos) cause instantaneous voltage sags that trigger Raspberry Pi 5 under-voltage brownouts.

| Power Rail | Source | Output Voltage / Current | Supplies |
| :--- | :--- | :--- | :--- |
| **Main Traction Bus** | `11.1V` 3S LiPo / Li-Ion (`10A` fuse + switch) | `11.1V` direct | L298N `12V` terminal, Buck #1 IN, Buck #2 IN |
| **Compute Rail (Buck #1)** | Dedicated DC-DC Buck (`5.1V / 5A`) | `5.1V` regulated | Raspberry Pi 5 USB-C power input exclusively |
| **Actuator Rail (Buck #2)** | Dedicated DC-DC Buck (`5.0V / 3A`) | `5.0V` regulated | PCA9685 `V+` terminal & Soil Probe Servo (`VCC`) |
| **Sensor Logic Rail** | Arduino Uno `5V` pin (fed via Pi 5 USB) | `5.0V` low-current | 3× HC-SR04 `VCC`, MQ Gas `VCC`, Soil `VCC`, PCA9685 `VCC` |
| **Common Ground Bus** | Star ground bus | `0V` reference | Battery `-`, Buck #1 `GND`, Buck #2 `GND`, L298N `GND`, Arduino `GND`, PCA9685 `GND`, Pi 5 `GND` |

> **L298N Jumper Check:** Remove the onboard `5V-EN` jumper if powering above `12V`. Do **not** feed the L298N's `5V` pin into the Raspberry Pi 5 or Arduino `5V` rail.

---

## 2. Complete Arduino Uno R3 Pinout Matrix (`rover_uno.ino`)

| Arduino Pin | Connected Module & Pin | Signal Direction | Function |
| :--- | :--- | :--- | :--- |
| **USB-B Port** | Raspberry Pi 5 USB-A | Bidirectional (`115200` baud) | ASCII motor/arm commands & `150 ms` JSON telemetry |
| **`D2`** | L298N `IN1` | Digital OUT | Left motor bank direction A |
| **`D3`** | L298N `IN2` | Digital OUT | Left motor bank direction B |
| **`D4`** | L298N `IN3` | Digital OUT | Right motor bank direction A |
| **`D5` (PWM)** | L298N `ENA` | PWM OUT (`0–255`) | Left motor bank speed |
| **`D6` (PWM)** | L298N `ENB` | PWM OUT (`0–255`) | Right motor bank speed |
| **`D7`** | L298N `IN4` | Digital OUT | Right motor bank direction B |
| **`D8`** | Front HC-SR04 `TRIG` | Digital OUT (`10 µs`) | Front obstacle sonar trigger |
| **`D9`** | Front HC-SR04 `ECHO` | Digital IN (`pulseIn`) | Front sonar echo (`< 22 cm` hardware motor cutoff) |
| **`D10`** | Left HC-SR04 `TRIG` | Digital OUT | Left flank sonar trigger |
| **`D11`** | Left HC-SR04 `ECHO` | Digital IN | Left flank sonar echo |
| **`D12`** | Right HC-SR04 `TRIG` | Digital OUT | Right flank sonar trigger |
| **`D13`** | Right HC-SR04 `ECHO` | Digital IN | Right flank sonar echo |
| **`A0`** | MQ-Series Gas `AO` | Analog IN (`0–1023`) | Air-quality / hazardous gas concentration (`0–100%`) |
| **`A1`** | Capacitive Soil `AOUT` | Analog IN (`0–1023`) | Subsurface soil moisture percentage (`0–100%`) |
| **`A2`** | Soil Probe Servo `SIG` | Servo PWM (`30°` / `125°`) | Retracts (`UP`) or inserts (`DOWN`) soil moisture probe |
| **`A4` (SDA)** | PCA9685 `SDA` | I2C Data | 4-DOF arm PWM control bus (`0x40`) |
| **`A5` (SCL)** | PCA9685 `SCL` | I2C Clock | 4-DOF arm PWM clock bus (`0x40`) |

---

## 3. PCA9685 16-Channel Servo Channels (`50 Hz`, `150–600` Ticks)

| PCA9685 Channel | Joint | Safe Angular Limits | Home Angle |
| :--- | :--- | :--- | :--- |
| **`CH0`** | Base Yaw | `10° – 170°` | `90°` |
| **`CH1`** | Lower Shoulder | `20° – 160°` | `90°` |
| **`CH2`** | Upper Elbow | `20° – 160°` | `90°` |
| **`CH3`** | Gripper Claw | `15° – 110°` | `45°` |

---

## 4. L298N 4WD Motor Wiring
* **Channel A (`OUT1` & `OUT2`):** Wire Front-Left and Rear-Left DC gearmotors in parallel.
* **Channel B (`OUT3` & `OUT4`):** Wire Front-Right and Rear-Right DC gearmotors in parallel.
* *Direction Fix:* Run `arduino/hardware_diagnostics/hardware_diagnostics.ino` and type `F`. If either side spins backward, swap that side's two wires on `OUT1/OUT2` or `OUT3/OUT4`.
