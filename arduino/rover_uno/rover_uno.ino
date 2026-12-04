/*
 * SHODH — Smart Habitat Observation & Data Harvester
 * Arduino Uno Embedded Motor, Sensor & 4-DOF Arm Firmware
 * Serial Protocol: 115200 baud
 * Required Library: Adafruit PWM Servo Driver Library
 */

#include <Wire.h>
#include <Servo.h>
#include <Adafruit_PWMServoDriver.h>

const int ENA = 5;
const int IN1 = 2;
const int IN2 = 3;
const int IN3 = 4;
const int IN4 = 7;
const int ENB = 6;

const int TRIG_F = 8,  ECHO_F = 9;
const int TRIG_L = 10, ECHO_L = 11;
const int TRIG_R = 12, ECHO_R = 13;

const int PIN_GAS   = A0;
const int PIN_SOIL  = A1;
const int PIN_PROBE = A2;

Servo probeServo;
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

const uint8_t CH_BASE  = 0;
const uint8_t CH_LOWER = 1;
const uint8_t CH_UPPER = 2;
const uint8_t CH_CLAW  = 3;

int angBase = 90, angLower = 90, angUpper = 90, angClaw = 45;
bool killed = false;
String probeState = "UP";
String inBuf = "";
unsigned long lastTelem = 0;

int angleToPulse(int ang) {
  ang = constrain(ang, 0, 180);
  return map(ang, 0, 180, 150, 600);
}

void setArmJoints() {
  pwm.setPWM(CH_BASE,  0, angleToPulse(angBase));
  pwm.setPWM(CH_LOWER, 0, angleToPulse(angLower));
  pwm.setPWM(CH_UPPER, 0, angleToPulse(angUpper));
  pwm.setPWM(CH_CLAW,  0, angleToPulse(angClaw));
}

void homeArm() {
  angBase = 90;
  angLower = 90;
  angUpper = 90;
  angClaw = 45;
  setArmJoints();
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void driveRover(float steerDeg, float speedNorm) {
  if (killed) { stopMotors(); return; }
  speedNorm = constrain(speedNorm, 0.0, 1.0);
  int basePwm = (int)(speedNorm * 255.0);
  float turn = constrain(steerDeg / 45.0, -1.0, 1.0);

  int leftPwm  = basePwm;
  int rightPwm = basePwm;

  if (abs(turn) > 0.85) {
    if (turn < 0) {
      digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
    } else {
      digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
    }
    analogWrite(ENA, basePwm);
    analogWrite(ENB, basePwm);
    return;
  }

  if (turn < 0) leftPwm  = (int)(basePwm * (1.0 + turn));
  if (turn > 0) rightPwm = (int)(basePwm * (1.0 - turn));

  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, constrain(leftPwm, 0, 255));
  analogWrite(ENB, constrain(rightPwm, 0, 255));
}

long readUltrasonicCm(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long dur = pulseIn(echoPin, HIGH, 18000);
  if (dur == 0) return 200;
  return dur / 58;
}

void handleCommand(String cmd) {
  cmd.trim();
  if (cmd.length() == 0) return;

  if (cmd == "K") {
    killed = true;
    stopMotors();
  } else if (cmd == "R") {
    killed = false;
  } else if (cmd == "S") {
    stopMotors();
  } else if (cmd.startsWith("D,")) {
    int c1 = cmd.indexOf(',');
    int c2 = cmd.indexOf(',', c1 + 1);
    if (c1 > 0 && c2 > c1) {
      float st = cmd.substring(c1 + 1, c2).toFloat();
      float sp = cmd.substring(c2 + 1).toFloat();
      driveRover(st, sp);
    }
  } else if (cmd == "M") {
    probeServo.write(125);
    probeState = "DOWN";
  } else if (cmd == "U") {
    probeServo.write(30);
    probeState = "UP";
  } else if (cmd == "H") {
    homeArm();
  } else if (cmd.startsWith("A,")) {
    char joint = cmd.charAt(2);
    int delta = cmd.substring(4).toInt();
    if (joint == 'B') angBase  = constrain(angBase + delta, 10, 170);
    if (joint == 'L') angLower = constrain(angLower + delta, 20, 160);
    if (joint == 'U') angUpper = constrain(angUpper + delta, 20, 160);
    if (joint == 'C') angClaw  = constrain(angClaw + delta, 15, 110);
    setArmJoints();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG_F, OUTPUT); pinMode(ECHO_F, INPUT);
  pinMode(TRIG_L, OUTPUT); pinMode(ECHO_L, INPUT);
  pinMode(TRIG_R, OUTPUT); pinMode(ECHO_R, INPUT);

  stopMotors();
  probeServo.attach(PIN_PROBE);
  probeServo.write(30);

  pwm.begin();
  pwm.setPWMFreq(50);
  homeArm();
}

void loop() {
  while (Serial.available() > 0) {
    char ch = (char)Serial.read();
    if (ch == '\n') {
      handleCommand(inBuf);
      inBuf = "";
    } else {
      inBuf += ch;
    }
  }

  if (millis() - lastTelem >= 150) {
    lastTelem = millis();
    int gasRaw  = analogRead(PIN_GAS);
    int soilRaw = analogRead(PIN_SOIL);
    int gasPct  = constrain(map(gasRaw, 100, 900, 0, 100), 0, 100);
    int soilPct = constrain(map(soilRaw, 950, 300, 0, 100), 0, 100);

    long dF = readUltrasonicCm(TRIG_F, ECHO_F);
    int obsFlag = (dF > 2 && dF < 22) ? 1 : 0;
    if (obsFlag && !killed) stopMotors();

    Serial.print("{\"gas_raw\":");   Serial.print(gasRaw);
    Serial.print(",\"gas_pct\":");   Serial.print(gasPct);
    Serial.print(",\"soil_raw\":");  Serial.print(soilRaw);
    Serial.print(",\"soil_pct\":");  Serial.print(soilPct);
    Serial.print(",\"obs\":");       Serial.print(obsFlag);
    Serial.print(",\"probe\":\"");   Serial.print(probeState);
    Serial.print("\",\"killed\":"); Serial.print(killed ? 1 : 0);
    Serial.println("}");
  }
}
