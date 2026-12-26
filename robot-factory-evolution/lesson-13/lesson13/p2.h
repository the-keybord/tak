#pragma once
#include "RemoteCore.h"

extern volatile bool stopProgramRequested;

// ==============================================================
//  PROGRAM 2 (p2) - Test Diagnostic Senzori Digitali (Pini 18, 19)
// ==============================================================
//  Afișează starea digitală (0 LOW sau 1 HIGH) la fiecare 250ms pe ecran.
//  Observați ce valoare apare pe NEGRU și ce valoare apare pe ALB!
//  Reglați potențiometrul de pe senzor dacă LED-ul nu comută clar.
// ==============================================================

void p2() {
  monitor.println("========================================");
  monitor.println(">>> P2: TEST DIAGNOSTIC SENZORI IR <<<");
  monitor.println("Pini Digitali: GPIO 18 (Stanga) & GPIO 19 (Dreapta)");
  monitor.println("Miscati robotul peste NEGRU si ALB!");
  monitor.println("Apasati orice tasta pentru a opri testul.");
  monitor.println("========================================");

  stopMotors();

  unsigned long startTime = millis();

  // Rulează timp de 45 secunde sau până la oprire
  while (!stopProgramRequested && (millis() - startTime < 45000)) {
    int valLeft  = digitalRead(PIN_LINE_LEFT);  // 18
    int valRight = digitalRead(PIN_LINE_RIGHT); // 19

    String stateL = (valLeft == HIGH)  ? "1 (HIGH)" : "0 (LOW) ";
    String stateR = (valRight == HIGH) ? "1 (HIGH)" : "0 (LOW) ";

    String msg = "Senzori -> Stanga(18): " + stateL + " | Dreapta(19): " + stateR;

    monitor.println(msg);
    delay(250);
  }

  monitor.println(">>> P2: Test Diagnostic Incheiat! <<<");
}
