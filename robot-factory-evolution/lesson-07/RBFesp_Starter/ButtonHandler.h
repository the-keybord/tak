#pragma once
#include "RemoteCore.h"

// ==============================================================
//  RBFesp - Lectia 07: Introducere BLE & Echo Taste + LED GPIO 2
// ==============================================================

const int PIN_LED = 2;

void userSetup() {
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  monitor.println("Lectia 07: RBFesp BLE Starter pregatit!");
}

void onButton(KeyEvent event) {
  if (event.pressed) {
    digitalWrite(PIN_LED, HIGH);
    monitor.print("Tasta APASATA : ");
    monitor.println(event.key);
  } else {
    digitalWrite(PIN_LED, LOW);
    monitor.print("Tasta ELIBERATA: ");
    monitor.println(event.key);
  }
}
