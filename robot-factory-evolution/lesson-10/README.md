# Lecția 10 [RBF2.10] – Control Tracțiune Motoare DC (`TB6612FNG` + BLE)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-10-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-10/lesson-10-kit.zip)**

## Ce conține
- **`lesson10/lesson10.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Control complet al tracțiunii RF 2.0 prin BLE cu driverul **`TB6612FNG`**:
  - Control manual **`W A S D`** + pivotare **`Q / E`**.
  - Funcții modulare pentru elevi: `setMotors()`, `moveForward()`, `moveBackward()`, `turnLeft()`, `turnRight()`, `pivotLeft()`, `pivotRight()`, `stopMotors()`.
  - **`P1`**: test diagnostic pe banc (înainte, înapoi, stânga, dreapta).
  - **`P2`**: traseu autonom în formă de pătrat (*Square Maneuver*).

## Mapare Pini Hardware (`TB6612FNG`)
- **Motor A (Stânga)**: `AIN1 = 32` | `AIN2 = 33` | `PWMA = 25`
- **Motor B (Dreapta)**: `BIN1 = 14` | `BIN2 = 27` | `PWMB = 26`
