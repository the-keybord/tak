# Lecția 14 [RBF2.14] – Senzor Digital IR pe `GPIO 4` & Control Autonom (`RBFesp`)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-14-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-14/lesson-14-kit.zip)**

## Ce conține
- **`lesson14/lesson14.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Program de laborator pentru testarea și integrarea senzorului digital conectat pe **`GPIO 4`** cu motoarele `TB6612FNG`:
  - **`P1`**: deplasare autonomă controlată de starea digitală a senzorului de pe `GPIO 4` (merge înainte cât timp `digitalRead(4) == 0`, se oprește altfel; se oprește oricând prin apăsarea unei taste din BLE).
  - **`P2`**: citire instantanee `digitalRead(4)` trimisă în consola BLE.
  - Include securitate BLE cu parolă (`ROBOT_PASSWORD`).
