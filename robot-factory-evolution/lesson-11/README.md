# Lecția 11 [RBF2.11] – Validarea Tracțiunii în Arenă (Sprint Racing & Sumo)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-11-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-11/lesson-11-kit.zip)**

## Ce conține
- **`lesson11/lesson11.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Versiune calibrată pentru turneul din arenă:
  - Viteză crescută de arenă (`DEFAULT_SPEED = 220`) și oprire automată de siguranță (`stopMotors()`) la deconectarea BLE.
  - **`P1`**: calibrare **Sprint Racing** (accelerare maximă `255`, frână de urgență, retragere).
  - **`P2`**: manevră tactică **Robot Sumo** (*Spin 360° & Ram*).
