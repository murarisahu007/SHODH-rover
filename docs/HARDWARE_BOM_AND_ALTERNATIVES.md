# Hardware Bill of Materials (BOM) & Design Trade-Offs

## 1. Core Bill of Materials

| Component | Qty | Role in SHODH | High-End Upgrade | Affordable Alternative |
| :--- | :---: | :--- | :--- | :--- |
| **Raspberry Pi 5 (4GB/8GB)** | 1 | Edge-AI vision, homography, A* planner, Flask server | Jetson Orin Nano / Hailo AI HAT+ | Raspberry Pi 4B (2GB) or Pi Zero 2 W |
| **Arduino Uno R3** | 1 | Real-time motor PWM, `<22cm` sonar stop, ADC | ESP32-S3 / STM32F4 | Arduino Nano (ATmega328P) |
| **USB Webcam (`640×480` MJPG)** | 1 | Forward ground & obstacle capture | Intel RealSense D435i | Any standard UVC USB 2.0 webcam |
| **L298N Dual H-Bridge** | 1 | 4WD differential & skid-pivot motor driver | TB6612FNG / BTS7960 | MX1508 or L293D module |
| **DC Gear Motors + Wheels** | 4 | 4WD rover propulsion | 12V Metal-Gear Motors w/ Encoders | Standard yellow BO gearmotors |
| **HC-SR04 Ultrasonic Sensors** | 3 | Front, left, right obstacle sensing | VL53L0X ToF / RPLIDAR A1 | 1× HC-SR04 on a panning micro-servo |
| **MQ-Series Gas Sensor** | 1 | Ambient gas & air-quality sensing (`A0`) | BME688 / SGP30 | MQ-2 / MQ-135 analog module |
| **Capacitive Soil Sensor** | 1 | Corrosion-resistant soil moisture (`A1`) | Industrial RS485 TDR Probe | YL-69 resistive probe (short duty) |
| **PCA9685 16-Ch PWM Driver** | 1 | Jitter-free I2C 4-DOF arm servo control | Serial Bus Smart Servos | Direct Arduino PWM pins |
| **Servo Motors (SG90/MG996R)** | 5 | 4-DOF wooden arm + soil probe lifter | DS3218 20kg Coreless Digital | MG90S metal-gear micro servos |
| **11.1V 3S LiPo + Dual Bucks** | 1 set | Isolated `5.1V/5A` + `5V/3A` power buses | LiFePO4 + Smart BMS + USB-C PD | 2× LM2596 buck modules (calibrated) |

## 2. Why Split-Brain (Pi 5 + Arduino Uno)?
- **Why not Pi 5 alone?** No onboard analog ADC for MQ/soil sensors, `3.3V` GPIO cannot safely accept `5V` HC-SR04 echo pulses without level shifters, and Linux OS scheduling jitter can stall emergency stops during neural inference.
- **Why not Arduino Uno alone?** Only `2 KB` SRAM and `16 MHz` clock cannot store a single `640×480` RGB frame (`~900 KB`), run MobileNet-SSD (`23 MB`), or stream MJPEG video over HTTPS.

## 3. Why HC-SR04 Ultrasonic Over Standard IR Modules?
Standard IR obstacle sensors fail on matte-black objects (infrared absorption), transparent glass (pass-through), and sunlight (ambient IR saturation), and cannot report calibrated distance in centimeters. HC-SR04 detects glass, dark surfaces, and sunlit terrain reliably (`2–400 cm`).
