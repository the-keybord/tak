# Lecția 13 [RBF2.13] – Senzori IR Evitare Bordură Sumo ("Don't Fall Mode")

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-13-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-13/lesson-13-kit.zip)**

## Ce conține
- **`lesson13/lesson13.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Autonomie de ring Sumo cu 2 senzori IR analogici (`GPIO 34` Stânga & `GPIO 35` Dreapta):
  - Execuție neblocantă pe `loop()`: orice apăsare de tastă oprește instant programul autonom!
  - **`P1`**: modul *„Mers pe ALB – Evitare Bordură NEAGRĂ”* cu auto-calibrare în primele 3 secunde (oprire, retragere, rotire în interior și continuare).
  - **`P2`**: test live de calibrare a senzorilor IR (afișează valorile stânga/dreapta la fiecare `250 ms` în consola BLE).
  - Include securitate BLE cu parolă (`ROBOT_PASSWORD`) și control manual `WASD`.
