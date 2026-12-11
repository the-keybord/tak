#pragma once
#include "RemoteCore.h"

// ==============================================================
//  RF 2.0 TB6612FNG Motor Pinout
// ==============================================================
#define PIN_PWMA 25   // Left motor PWM speed
#define PIN_AIN1 26   // Left motor direction 1
#define PIN_AIN2 27   // Left motor direction 2
#define PIN_STBY 14   // Driver standby (HIGH = active)
#define PIN_BIN1 12   // Right motor direction 1
#define PIN_BIN2 13   // Right motor direction 2
#define PIN_PWMB 33   // Right motor PWM speed

// ==============================================================
//  FPV BROWNOUT-SAFE SPEED CAP (0 .. 255)
//  Capping PWM below ~60% prevents motor current spikes from
//  rebooting the ESP32-CAM when both run on the same battery.
// ==============================================================
#define FPV_MAX_SPEED   145   // Forward / Backward cap (~57%)
#define FPV_TURN_SPEED  125   // Spin turn (A / D) cap
#define FPV_PIVOT_SPEED 135   // Pivot turn (Q / E) cap

void setMotorLeft(int speed) {
  speed = constrain(speed, -FPV_MAX_SPEED, FPV_MAX_SPEED);
  if (speed > 0) {
    digitalWrite(PIN_AIN1, HIGH);
    digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, speed);
  } else if (speed < 0) {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, HIGH);
    analogWrite(PIN_PWMA, -speed);
  } else {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, 0);
  }
}

void setMotorRight(int speed) {
  speed = constrain(speed, -FPV_MAX_SPEED, FPV_MAX_SPEED);
  if (speed > 0) {
    digitalWrite(PIN_BIN1, HIGH);
    digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, speed);
  } else if (speed < 0) {
    digitalWrite(PIN_BIN1, LOW);
    digitalWrite(PIN_BIN2, HIGH);
    analogWrite(PIN_PWMB, -speed);
  } else {
    digitalWrite(PIN_BIN1, LOW);
    digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, 0);
  }
}

void stopMotors() {
  setMotorLeft(0);
  setMotorRight(0);
}

void userSetup() {
  pinMode(PIN_PWMA, OUTPUT);
  pinMode(PIN_AIN1, OUTPUT);
  pinMode(PIN_AIN2, OUTPUT);
  pinMode(PIN_STBY, OUTPUT);
  pinMode(PIN_BIN1, OUTPUT);
  pinMode(PIN_BIN2, OUTPUT);
  pinMode(PIN_PWMB, OUTPUT);

  digitalWrite(PIN_STBY, HIGH); // Enable TB6612FNG driver
  stopMotors();
  Serial.println("RF 2.0 FPV Drive Ready (Speed Capped for Brownout Safety)");
}

void onButton(KeyEvent event) {
  // W: Forward (speed-capped)
  if (event == 'W') {
    if (event.pressed) {
      setMotorLeft(FPV_MAX_SPEED);
      setMotorRight(FPV_MAX_SPEED);
      monitor.println("[W] FORWARD (capped)");
    } else {
      stopMotors();
    }
  }
  // S: Backward (speed-capped)
  else if (event == 'S') {
    if (event.pressed) {
      setMotorLeft(-FPV_MAX_SPEED);
      setMotorRight(-FPV_MAX_SPEED);
      monitor.println("[S] BACKWARD (capped)");
    } else {
      stopMotors();
    }
  }
  // A: Spin Left in place
  else if (event == 'A') {
    if (event.pressed) {
      setMotorLeft(-FPV_TURN_SPEED);
      setMotorRight(FPV_TURN_SPEED);
      monitor.println("[A] SPIN LEFT");
    } else {
      stopMotors();
    }
  }
  // D: Spin Right in place
  else if (event == 'D') {
    if (event.pressed) {
      setMotorLeft(FPV_TURN_SPEED);
      setMotorRight(-FPV_TURN_SPEED);
      monitor.println("[D] SPIN RIGHT");
    } else {
      stopMotors();
    }
  }
  // Q: Pivot Left (left wheel stopped, right wheel forward)
  else if (event == 'Q') {
    if (event.pressed) {
      setMotorLeft(0);
      setMotorRight(FPV_PIVOT_SPEED);
      monitor.println("[Q] PIVOT LEFT");
    } else {
      stopMotors();
    }
  }
  // E: Pivot Right (right wheel stopped, left wheel forward)
  else if (event == 'E') {
    if (event.pressed) {
      setMotorLeft(FPV_PIVOT_SPEED);
      setMotorRight(0);
      monitor.println("[E] PIVOT RIGHT");
    } else {
      stopMotors();
    }
  }
  // X: Emergency Stop
  else if (event == 'X') {
    stopMotors();
    if (event.pressed) monitor.println("[X] STOP");
  }
}
