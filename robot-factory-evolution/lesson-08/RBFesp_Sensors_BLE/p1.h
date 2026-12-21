#pragma once
#include "RemoteCore.h"

// Program 1 (Lecția 08): Telemetrie live 10 secunde (IR + Ultrasonic)
void p1() {
  monitor.println(">>> P1: Telemetrie Live Senzori (10 secunde) <<<");
  for (int i = 0; i < 20; i++) {
    int ir = digitalRead(PIN_IR);
    long cm = citesteDistantaCm();
    String msg = "IR=" + String(ir ? "NEGRU" : "ALB  ") + " | Dist=" +
                 (cm < 0 ? "---" : String(cm) + " cm");
    monitor.println(msg);
    delay(500);
  }
  monitor.println(">>> Telemetrie finalizata! <<<");
}
