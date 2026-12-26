#pragma once
#include "RemoteCore.h"

// Variabilă externă definită în lesson13.ino pentru cererea de oprire
extern volatile bool stopProgramRequested;

// ==============================================================
//  PROGRAM 1 (p1) - Modul "Mers pe ALB - Evitare Bordură NEAGRĂ"
// ==============================================================
//  Funcționalitate:
//  - Robotul merge înainte cât timp suprafața este ALBĂ.
//  - În primele 3 secunde, așezați robotul pe suprafața ALBĂ.
//    Robotul citește starea digitală de ALB (0 LOW sau 1 HIGH).
//  - Când oricare senzor detectează BORDURA NEAGRĂ (sau marginea mesei):
//      1. Se oprește instant.
//      2. Dă cu spatele (moveBackward) pentru a reveni pe alb.
//      3. Se rotește către interiorul suprafeței albe.
//      4. Continuă mersul înainte pe alb.
//  - Se poate opri oricând apăsând din nou o tastă sau deconectând BLE.
// ==============================================================

void p1() {
  monitor.println("========================================");
  monitor.println(">>> P1: MERS PE ALB - EVITARE NEGRU <<<");
  monitor.println("Suprafata: ALBA | Bordura: NEAGRA");
  monitor.println("Senzori IR Digitali: GPIO 18 (Stg) & GPIO 19 (Dr)");
  monitor.println("========================================");
  monitor.println("Asezati robotul pe suprafata ALBA!");
  monitor.println("Calibrare automata nivel ALB (digital)...");

  int highCountL = 0;
  int highCountR = 0;
  const int SAMPLES = 3;

  for (int i = SAMPLES; i > 0; i--) {
    if (stopProgramRequested) {
      stopMotors();
      monitor.println("⏹️ P1 Oprit in timpul calibrarii!");
      return;
    }

    int l = digitalRead(PIN_LINE_LEFT);
    int r = digitalRead(PIN_LINE_RIGHT);
    if (l == HIGH) highCountL++;
    if (r == HIGH) highCountR++;

    monitor.print("Start in ");
    monitor.print(String(i));
    monitor.print("s | Citire pe ALB: Stg(18)=");
    monitor.print(l == HIGH ? "1 (HIGH)" : "0 (LOW)");
    monitor.print(" | Dr(19)=");
    monitor.println(r == HIGH ? "1 (HIGH)" : "0 (LOW)");
    delay(1000);
  }

  // Starea digitală de pe ALB (vot majoritar din 3 citiri)
  int whiteStateL = (highCountL >= 2) ? HIGH : LOW;
  int whiteStateR = (highCountR >= 2) ? HIGH : LOW;

  // Bordura NEAGRĂ este starea digitală opusă față de ALB
  borderStateLeft  = (whiteStateL == HIGH) ? LOW : HIGH;
  borderStateRight = (whiteStateR == HIGH) ? LOW : HIGH;

  monitor.println("----------------------------------------");
  monitor.print("Baza ALBA confirmata: Stg=");
  monitor.print(whiteStateL == HIGH ? "1 (HIGH)" : "0 (LOW)");
  monitor.print(" | Dr=");
  monitor.println(whiteStateR == HIGH ? "1 (HIGH)" : "0 (LOW)");

  monitor.print("Tinta BORDURA NEAGRA: Stg=");
  monitor.print(borderStateLeft == HIGH ? "1 (HIGH)" : "0 (LOW)");
  monitor.print(" | Dr=");
  monitor.println(borderStateRight == HIGH ? "1 (HIGH)" : "0 (LOW)");
  monitor.println("----------------------------------------");

  monitor.println("🚀 START: Robotul inainteaza pe ALB!");

  // Parametri de deplasare și manevră
  const int SPEED_WALK   = 190; // Viteză înaintare pe alb
  const int SPEED_ESCAPE = 210; // Viteză retragere din bordură
  const int TIME_BACK    = 450; // Timp retragere înapoi (ms)
  const int TIME_TURN    = 450; // Timp rotire laterală (ms)
  const int TIME_TURN180 = 700; // Timp rotire frontală (ms)

  unsigned long lastLogTime = 0;

  while (!stopProgramRequested) {
    // Detecție digitală bordură NEAGRĂ (starea opusă față de ALB):
    bool leftBlackBorder  = isLeftBorderDetected();
    bool rightBlackBorder = isRightBorderDetected();

    // CAZUL 1: AMBII SENZORI AU ATINS BORDURA NEAGRĂ (Impact Frontal)
    if (leftBlackBorder && rightBlackBorder) {
      stopMotors();
      monitor.println("⚠️ BORDURA NEAGRA FRONTALA! Retragere + intoarcere...");
      delay(50);

      moveBackward(SPEED_ESCAPE);
      delay(TIME_BACK + 150);
      stopMotors();
      delay(50);

      turnRight(SPEED_ESCAPE);
      delay(TIME_TURN180);
      stopMotors();
      delay(50);

      monitor.println(">> Reluare mers pe alb...");
    }
    // CAZUL 2: SENZORUL STÂNGA A ATINS BORDURA NEAGRĂ
    else if (leftBlackBorder) {
      stopMotors();
      monitor.println("⚠️ BORDURA NEAGRA STANGA! Retragere + rotire dreapta...");
      delay(50);

      moveBackward(SPEED_ESCAPE);
      delay(TIME_BACK);
      stopMotors();
      delay(50);

      turnRight(SPEED_ESCAPE);
      delay(TIME_TURN);
      stopMotors();
      delay(50);

      monitor.println(">> Reluare mers pe alb...");
    }
    // CAZUL 3: SENZORUL DREAPTA A ATINS BORDURA NEAGRĂ
    else if (rightBlackBorder) {
      stopMotors();
      monitor.println("⚠️ BORDURA NEAGRA DREAPTA! Retragere + rotire stanga...");
      delay(50);

      moveBackward(SPEED_ESCAPE);
      delay(TIME_BACK);
      stopMotors();
      delay(50);

      turnLeft(SPEED_ESCAPE);
      delay(TIME_TURN);
      stopMotors();
      delay(50);

      monitor.println(">> Reluare mers pe alb...");
    }
    // CAZUL 4: AMBII SENZORI PE ALB (ZONĂ SIGURĂ)
    else {
      moveForward(SPEED_WALK);

      // Afișează periodic pe ecran la fiecare 2.5 secunde
      if (millis() - lastLogTime > 2500) {
        lastLogTime = millis();
        monitor.println("✓ Pe ALB (Zona sigura). Inainte...");
      }

      delay(15);
    }
  }

  stopMotors();
  monitor.println("⏹️ P1 Oprit!");
}
