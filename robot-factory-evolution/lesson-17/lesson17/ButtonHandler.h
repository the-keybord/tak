#pragma once
#include "RemoteCore.h"

// ==============================================================
//  RBFesp - Lectia 17: Control Servomotor pe 2 Butoane (0° / 90°)
// ==============================================================
//  Mapare Pini Hardware:
//  - Servomotor (SG90 / MG90S):
//      Semnal (Portocaliu/Galben) -> GPIO 13 (LEDC Ch 4, 50 Hz)
//      VCC (Roșu)                 -> 5V
//      GND (Maro/Negru)           -> GND
//  - Butoane fizice opționale (conectate între GPIO și GND):
//      Buton 0°  -> GPIO 16 (INPUT_PULLUP)
//      Buton 90° -> GPIO 17 (INPUT_PULLUP)
//  - Driver Motoare TB6612FNG (Standard RF 2.0):
//      Motor A: AIN1=32, AIN2=33, PWMA=25
//      Motor B: BIN1=14, BIN2=27, PWMB=26
// ==============================================================

// Pin Servomotor & Configurare PWM Hardware 50 Hz (Timer dedicat Ch 4)
const int PIN_SERVO        = 13;
const int SERVO_LEDC_CH    = 4;     // Canal 4 -> Timer 2 (fără conflict cu analogWrite!)
const int SERVO_FREQ_HZ    = 50;    // 50 Hz (perioadă 20 000 us)
const int SERVO_RES_BITS   = 16;    // Rezoluție 16 biți (0..65535)
const int SERVO_MIN_US     = 500;   // Puls 0° (500 us)
const int SERVO_MAX_US     = 2400;  // Puls 180° (2400 us)

// ================= CALIBRARE UNGHIURI (EDITAȚI AICI!) =================
//  Schimbați aceste două valori (între 0 și 180) până când brațul / cleștele
//  robotului vostru se oprește exact în pozițiile ideale (deschis / închis)!
const int SERVO_POS_0      = 0;   // Poziția de pornire (boot) & Buton 1 (R / P1)
const int SERVO_POS_90     = 90;  // Poziția activată & Buton 2 (F / P2)
// ======================================================================

// Butoane fizice opționale (activ LOW la apăsare spre GND)
const int PIN_BTN_0        = 16;
const int PIN_BTN_90       = 17;

// Pini Motoare TB6612FNG
const int PIN_AIN1 = 32;
const int PIN_AIN2 = 33;
const int PIN_PWMA = 25;
const int PIN_BIN1 = 14;
const int PIN_BIN2 = 27;
const int PIN_PWMB = 26;

const int DEFAULT_SPEED = 200;

int currentServoAngle = SERVO_POS_0;
unsigned long lastBtnTime = 0;

void writeServoHardware(int angle) {
  angle = constrain(angle, 0, 180);
  uint32_t pulseUs = map(angle, 0, 180, SERVO_MIN_US, SERVO_MAX_US);
  uint32_t duty = (pulseUs * 65535UL) / 20000UL;
  ledcWrite(PIN_SERVO, duty);
}

void setServoAngle(int angle) {
  angle = constrain(angle, 0, 180);
  currentServoAngle = angle;
  writeServoHardware(angle);
  monitor.print("Servo -> ");
  monitor.print(angle);
  monitor.println(" grade");
}

void stopMotors() {
  analogWrite(PIN_PWMA, 0);
  analogWrite(PIN_PWMB, 0);
  digitalWrite(PIN_AIN1, LOW);
  digitalWrite(PIN_AIN2, LOW);
  digitalWrite(PIN_BIN1, LOW);
  digitalWrite(PIN_BIN2, LOW);
}

void setMotors(int speedLeft, int speedRight) {
  if (speedLeft > 0) {
    digitalWrite(PIN_AIN1, HIGH);
    digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, constrain(speedLeft, 0, 255));
  } else if (speedLeft < 0) {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, HIGH);
    analogWrite(PIN_PWMA, constrain(-speedLeft, 0, 255));
  } else {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, 0);
  }

  if (speedRight > 0) {
    digitalWrite(PIN_BIN1, HIGH);
    digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, constrain(speedRight, 0, 255));
  } else if (speedRight < 0) {
    digitalWrite(PIN_BIN1, LOW);
    digitalWrite(PIN_BIN2, HIGH);
    analogWrite(PIN_PWMB, constrain(-speedRight, 0, 255));
  } else {
    digitalWrite(PIN_BIN1, LOW);
    digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, 0);
  }
}

void moveForward(int speed = DEFAULT_SPEED)  { setMotors(speed, speed); }
void moveBackward(int speed = DEFAULT_SPEED) { setMotors(-speed, -speed); }
void turnLeft(int speed = DEFAULT_SPEED)     { setMotors(-speed, speed); }
void turnRight(int speed = DEFAULT_SPEED)    { setMotors(speed, -speed); }
void pivotLeft(int speed = DEFAULT_SPEED)    { setMotors(0, speed); }
void pivotRight(int speed = DEFAULT_SPEED)   { setMotors(speed, 0); }

void checkPhysicalServoButtons() {
  unsigned long now = millis();
  if (now - lastBtnTime < 200) return; // debounce 200 ms

  if (digitalRead(PIN_BTN_0) == LOW) {
    lastBtnTime = now;
    setServoAngle(SERVO_POS_0);
  } else if (digitalRead(PIN_BTN_90) == LOW) {
    lastBtnTime = now;
    setServoAngle(SERVO_POS_90);
  }
}

// ==============================================================
//  USER SETUP (Lecția 17)
// ==============================================================
void userSetup() {
  // 1. Inițializare motoare TB6612FNG
  pinMode(PIN_AIN1, OUTPUT);
  pinMode(PIN_AIN2, OUTPUT);
  pinMode(PIN_BIN1, OUTPUT);
  pinMode(PIN_BIN2, OUTPUT);
  pinMode(PIN_PWMA, OUTPUT);
  pinMode(PIN_PWMB, OUTPUT);
  stopMotors();

  // 2. Inițializare butoane fizice opționale (cu rezistor intern PULLUP)
  pinMode(PIN_BTN_0,  INPUT_PULLUP);
  pinMode(PIN_BTN_90, INPUT_PULLUP);

  // 3. Inițializare Servomotor pe GPIO 13 (LEDC Ch 4, 50 Hz) -> poziție 0° la boot!
  bool ok = ledcAttachChannel(PIN_SERVO, SERVO_FREQ_HZ, SERVO_RES_BITS, SERVO_LEDC_CH);
  currentServoAngle = SERVO_POS_0;
  writeServoHardware(SERVO_POS_0);

  Serial.print("Lectia 17: Servo pe GPIO 13 (50Hz Ch4) = ");
  Serial.println(ok ? "OK! Pozitie boot: 0 grade" : "EROARE LEDC!");
}

// ==============================================================
//  ON BUTTON (BLE: R = 0°, F = 90° | WASD + Q/E = Motoare)
// ==============================================================
void onButton(KeyEvent event) {
  // --- Control Servomotor pe 2 butoane BLE ---
  if (event.isPressed('R')) {
    setServoAngle(SERVO_POS_0);
    return;
  }
  if (event.isPressed('F')) {
    setServoAngle(SERVO_POS_90);
    return;
  }

  // --- Control Motoare WASD + Q/E ---
  if (event.key == 'W') {
    if (event.pressed) { moveForward(DEFAULT_SPEED); monitor.println("▲ INAINTE"); }
    else               { stopMotors(); monitor.println("■ STOP"); }
  }
  else if (event.key == 'S') {
    if (event.pressed) { moveBackward(DEFAULT_SPEED); monitor.println("▼ INAPOI"); }
    else               { stopMotors(); monitor.println("■ STOP"); }
  }
  else if (event.key == 'A') {
    if (event.pressed) { turnLeft(DEFAULT_SPEED); monitor.println("◄ STANGA"); }
    else               { stopMotors(); monitor.println("■ STOP"); }
  }
  else if (event.key == 'D') {
    if (event.pressed) { turnRight(DEFAULT_SPEED); monitor.println("► DREAPTA"); }
    else               { stopMotors(); monitor.println("■ STOP"); }
  }
  else if (event.key == 'Q') {
    if (event.pressed) { pivotLeft(DEFAULT_SPEED); }
    else               { stopMotors(); }
  }
  else if (event.key == 'E') {
    if (event.pressed) { pivotRight(DEFAULT_SPEED); }
    else               { stopMotors(); }
  }
}
