#pragma once
#include "RemoteCore.h"

// ==============================================================
//  RBFesp - Lectia 08: Testare Wireless BLE Senzori (IR & HC-SR04)
// ==============================================================
//  Cablare:
//  - Senzor IR de Linie (DO) -> GPIO 32
//  - Senzor Ultrasonic HC-SR04: TRIG -> GPIO 18 | ECHO -> GPIO 19
// ==============================================================

const int PIN_IR   = 32;
const int PIN_TRIG = 18;
const int PIN_ECHO = 19;

long citesteDistantaCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long durata = pulseIn(PIN_ECHO, HIGH, 30000);
  if (durata == 0) return -1;
  return (long)(durata * 0.034f / 2.0f);
}

void userSetup() {
  pinMode(PIN_IR, INPUT);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  monitor.println("Lectia 08: Senzori IR (32) & Ultrasonic (18/19) gata!");
}

void onButton(KeyEvent event) {
  if (event.isPressed('Q')) {
    int valoareIR = digitalRead(PIN_IR);
    if (valoareIR == HIGH) {
      monitor.println("[IR] LINIE NEAGRA detectata! (1)");
    } else {
      monitor.println("[IR] Suprafata ALBA reflectiva! (0)");
    }
  }
  else if (event.isPressed('E')) {
    long cm = citesteDistantaCm();
    if (cm < 0) {
      monitor.println("[HC-SR04] Drum liber (niciun obstacol)!");
    } else {
      monitor.println("[HC-SR04] Distanta (cm): ", cm);
    }
  }
}
