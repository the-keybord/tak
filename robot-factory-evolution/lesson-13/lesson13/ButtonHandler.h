#pragma once
#include "RemoteCore.h"

// ==============================================================
//  RBFesp - Lectia 13: Senzori IR Digitali Bordură Sumo & TB6612FNG
// ==============================================================
//  Mapare Pini Hardware:
//  - Motor A (Stânga):
//      PWMA -> GPIO 25  (PWM Viteză 0-255 prin analogWrite)
//      AIN1 -> GPIO 32  (Direcție 1)
//      AIN2 -> GPIO 33  (Direcție 2)
//  - Motor B (Dreapta):
//      BIN1 -> GPIO 14  (Direcție 1)
//      BIN2 -> GPIO 27  (Direcție 2)
//      PWMB -> GPIO 26  (PWM Viteză 0-255 prin analogWrite)
//  - Senzori Linie IR Digitali (Pini frontali DO / OUT):
//      Senzor Stânga  -> GPIO 18
//      Senzor Dreapta -> GPIO 19
// ==============================================================

// Pini Motor Stânga (Motor A)
const int PIN_AIN1 = 32;
const int PIN_AIN2 = 33;
const int PIN_PWMA = 25;

// Pini Motor Dreapta (Motor B)
const int PIN_BIN1 = 14;
const int PIN_BIN2 = 27;
const int PIN_PWMB = 26;

// Pini Senzori IR Digitali (Intrare digitală DO / OUT)
const int PIN_LINE_LEFT  = 18; // GPIO 18 (față-stânga)
const int PIN_LINE_RIGHT = 19; // GPIO 19 (față-dreapta)

// Viteză implicită de deplasare manuală (0 - 255)
const int DEFAULT_SPEED = 220;

// Nivel digital pentru detecția bordurii (HIGH = 1 sau LOW = 0).
// Se calibrează automat la pornirea programului P1 pe ringul de Sumo
// sau se poate seta manual (majoritatea modulelor IR digitale scot HIGH pe negru):
int borderStateLeft  = HIGH;
int borderStateRight = HIGH;

// Oprește imediat ambele motoare
void stopMotors() {
  analogWrite(PIN_PWMA, 0);
  analogWrite(PIN_PWMB, 0);
  digitalWrite(PIN_AIN1, LOW);
  digitalWrite(PIN_AIN2, LOW);
  digitalWrite(PIN_BIN1, LOW);
  digitalWrite(PIN_BIN2, LOW);
}

// Controlează viteza și sensul ambelor motoare (-255 la +255)
// Corectat pe baza cinematicei reale a robotului:
// Motorul Stânga este conectat pe canalul B (Pini 14, 27, PWM 26)
// Motorul Dreapta este conectat pe canalul A (Pini 32, 33, PWM 25) cu polaritate inversată
void setMotors(int speedLeft, int speedRight) {
  // --- Control Motor Stânga (Canal B: Pini 14, 27, PWM 26) ---
  if (speedLeft > 0) {
    digitalWrite(PIN_BIN1, HIGH);
    digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, constrain(speedLeft, 0, 255));
  } else if (speedLeft < 0) {
    digitalWrite(PIN_BIN1, LOW);
    digitalWrite(PIN_BIN2, HIGH);
    analogWrite(PIN_PWMB, constrain(-speedLeft, 0, 255));
  } else {
    digitalWrite(PIN_BIN1, LOW);
    digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, 0);
  }

  // --- Control Motor Dreapta (Canal A: Pini 32, 33, PWM 25 - sens corectat) ---
  if (speedRight > 0) {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, HIGH);
    analogWrite(PIN_PWMA, constrain(speedRight, 0, 255));
  } else if (speedRight < 0) {
    digitalWrite(PIN_AIN1, HIGH);
    digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, constrain(-speedRight, 0, 255));
  } else {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, 0);
  }
}

// Funcții ajutătoare de mișcare pentru elevi
void moveForward(int speed = DEFAULT_SPEED) {
  setMotors(speed, speed);
}

void moveBackward(int speed = DEFAULT_SPEED) {
  setMotors(-speed, -speed);
}

void turnLeft(int speed = DEFAULT_SPEED) {
  setMotors(-speed, speed); // Rotație pe loc stânga
}

void turnRight(int speed = DEFAULT_SPEED) {
  setMotors(speed, -speed); // Rotație pe loc dreapta
}

void pivotLeft(int speed = DEFAULT_SPEED) {
  setMotors(0, speed); // Pivotare în jurul roții stângi
}

void pivotRight(int speed = DEFAULT_SPEED) {
  setMotors(speed, 0); // Pivotare în jurul roții drepte
}

// Funcții ajutătoare pentru citirea digitală a bordurii
bool isLeftBorderDetected() {
  return digitalRead(PIN_LINE_LEFT) == borderStateLeft;
}

bool isRightBorderDetected() {
  return digitalRead(PIN_LINE_RIGHT) == borderStateRight;
}

bool isBorderDetected() {
  return isLeftBorderDetected() || isRightBorderDetected();
}

// ==============================================================
//  USER SETUP (Lecția 13)
// ==============================================================
void userSetup() {
  pinMode(PIN_AIN1, OUTPUT); // 32
  pinMode(PIN_AIN2, OUTPUT); // 33
  pinMode(PIN_BIN1, OUTPUT); // 14
  pinMode(PIN_BIN2, OUTPUT); // 27

  pinMode(PIN_PWMA, OUTPUT); // 25
  pinMode(PIN_PWMB, OUTPUT); // 26

  // Configurare pini senzori linie IR digitali (GPIO 18 & 19)
  pinMode(PIN_LINE_LEFT, INPUT);  // 18
  pinMode(PIN_LINE_RIGHT, INPUT); // 19

  stopMotors();

  monitor.println("Lectia 13: TB6612FNG si Senzori IR Digitali (Pini 18, 19) Initializati!");
  monitor.println("Apasati P1 pentru 'Nu cadea de pe masa' sau P2 pentru calibrare!");
}

// ==============================================================
//  ON BUTTON (WASD + Q/E Pivot - Mod Manual Teleoperat)
//  Comportamentul manual ramane neschimbat in mod normal.
// ==============================================================
void onButton(KeyEvent event) {
  if (event.key == 'W') {
    if (event.pressed) {
      moveForward(DEFAULT_SPEED);
      monitor.println("▲ INAINTE (Forward)");
    } else {
      stopMotors();
      monitor.println("■ STOP");
    }
  }
  else if (event.key == 'S') {
    if (event.pressed) {
      moveBackward(DEFAULT_SPEED);
      monitor.println("▼ INAPOI (Backward)");
    } else {
      stopMotors();
      monitor.println("■ STOP");
    }
  }
  else if (event.key == 'A') {
    if (event.pressed) {
      turnLeft(DEFAULT_SPEED);
      monitor.println("◄ ROTIRE STANGA (Turn Left)");
    } else {
      stopMotors();
      monitor.println("■ STOP");
    }
  }
  else if (event.key == 'D') {
    if (event.pressed) {
      turnRight(DEFAULT_SPEED);
      monitor.println("► ROTIRE DREAPTA (Turn Right)");
    } else {
      stopMotors();
      monitor.println("■ STOP");
    }
  }
  else if (event.key == 'Q') {
    if (event.pressed) {
      pivotLeft(DEFAULT_SPEED);
      monitor.println("↰ PIVOT STANGA");
    } else {
      stopMotors();
    }
  }
  else if (event.key == 'E') {
    if (event.pressed) {
      pivotRight(DEFAULT_SPEED);
      monitor.println("↱ PIVOT DREAPTA");
    } else {
      stopMotors();
    }
  }
}
