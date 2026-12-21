#pragma once
#include "RemoteCore.h"

// Program 1 (Lecția 07): Semnal SOS pe LED-ul intern (GPIO 2)
void p1() {
  monitor.println(">>> P1: Semnal luminos SOS pe GPIO 2 <<<");
  const int dot = 150, dash = 450;
  // S (...)
  for (int i = 0; i < 3; i++) { digitalWrite(2, HIGH); delay(dot);  digitalWrite(2, LOW); delay(150); }
  delay(200);
  // O (---)
  for (int i = 0; i < 3; i++) { digitalWrite(2, HIGH); delay(dash); digitalWrite(2, LOW); delay(150); }
  delay(200);
  // S (...)
  for (int i = 0; i < 3; i++) { digitalWrite(2, HIGH); delay(dot);  digitalWrite(2, LOW); delay(150); }
  monitor.println(">>> SOS complet! <<<");
}
