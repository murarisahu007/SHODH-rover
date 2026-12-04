/*
 * SHODH — Hardware Assembly & Bench Diagnostics Sketch
 * Flash this sketch BEFORE final assembly to verify:
 *   1. L298N wheel directions (Forward, Left Pivot, Right Pivot)
 *   2. All 3 HC-SR04 Ultrasonic sensors (Front, Left, Right)
 *   3. MQ Gas (A0) and Capacitive Soil (A1) analog readouts
 *   4. Soil Probe Servo (A2) and PCA9685 4-DOF Arm Home (90/90/90/45)
 * Open Serial Monitor at 115200 baud.
 */

#include <Wire.h>
#include <Servo.h>
#include <Adafruit_PWMServoDriver.h>

const int ENA = 5, IN1 = 2, IN2 = 3, IN3 = 4, IN4 = 7, ENB = 6;
const int TRIG_F = 8, ECHO_F = 9;
const int TRIG_L = 10, ECHO_L = 11;
const int TRIG_R = 12, ECHO_R = 13;
const int PIN_GAS = A0, PIN_SOIL = A1, PIN_PROBE = A2;

Servo probeServo;
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

int angleToPulse(int ang) { return map(constrain(ang, 0, 180), 0, 180, 150, 600); }

long pingCm(int t, int e) {
  digitalWrite(t, LOW); delayMicroseconds(2);
  digitalWrite(t, HIGH); delayMicroseconds(10);
  digitalWrite(t, LOW);
  long d = pulseIn(e, HIGH, 18000);
  return d == 0 ? 200 : d / 58;
}

void stopAll() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG_F, OUTPUT); pinMode(ECHO_F, INPUT);
  pinMode(TRIG_L, OUTPUT); pinMode(ECHO_L, INPUT);
  pinMode(TRIG_R, OUTPUT); pinMode(ECHO_R, INPUT);
  stopAll();

  probeServo.attach(PIN_PROBE);
  probeServo.write(30);

  pwm.begin();
  pwm.setPWMFreq(50);
  pwm.setPWM(0, 0, angleToPulse(90));
  pwm.setPWM(1, 0, angleToPulse(90));
  pwm.setPWM(2, 0, angleToPulse(90));
  pwm.setPWM(3, 0, angleToPulse(45));

  Serial.println("=== SHODH HARDWARE DIAGNOSTICS READY ===");
  Serial.println("Type 'F'=Forward 1s, 'L'=Left Pivot 1s, 'R'=Right Pivot 1s, 'P'=Probe Sweep");
}

void loop() {
  if (Serial.available()) {
    char c = toupper(Serial.read());
    if (c == 'F') {
      Serial.println("TEST: FORWARD (1s)");
      digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
      analogWrite(ENA, 180); analogWrite(ENB, 180);
      delay(1000); stopAll();
    } else if (c == 'L') {
      Serial.println("TEST: LEFT SKID-PIVOT (1s)");
      digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
      analogWrite(ENA, 200); analogWrite(ENB, 200);
      delay(1000); stopAll();
    } else if (c == 'R') {
      Serial.println("TEST: RIGHT SKID-PIVOT (1s)");
      digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
      analogWrite(ENA, 200); analogWrite(ENB, 200);
      delay(1000); stopAll();
    } else if (c == 'P') {
      Serial.println("TEST: PROBE DOWN -> UP");
      probeServo.write(125); delay(1500);
      probeServo.write(30);
    }
  }

  Serial.print("SONAR(cm) F:"); Serial.print(pingCm(TRIG_F, ECHO_F));
  Serial.print(" L:"); Serial.print(pingCm(TRIG_L, ECHO_L));
  Serial.print(" R:"); Serial.print(pingCm(TRIG_R, ECHO_R));
  Serial.print(" | GAS_RAW:"); Serial.print(analogRead(PIN_GAS));
  Serial.print(" | SOIL_RAW:"); Serial.println(analogRead(PIN_SOIL));
  delay(400);
}
