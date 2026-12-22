# Lecția 10 [RBF2.10] – Control Tracțiune Motoare DC (`TB6612FNG` + BLE)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-10-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-10/lesson-10-kit.zip)**

## Ce conține
- **`lesson10/lesson10.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Control complet al tracțiunii RF 2.0 prin BLE cu driverul **`TB6612FNG`**:
  - Control manual **`W A S D`** + pivotare **`Q / E`**.
  - Funcții modulare pentru elevi: `setMotors()`, `moveForward()`, `moveBackward()`, `turnLeft()`, `turnRight()`, `pivotLeft()`, `pivotRight()`, `stopMotors()`.
  - **`P1`**: test diagnostic pe banc (înainte, înapoi, stânga, dreapta).
  - **`P2`**: traseu autonom în formă de pătrat (*Square Maneuver*).

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Driver `TB6612FNG` – Motor A (Stânga)** | `AIN1` / `AIN2` / `PWMA` | `GPIO 32` / `33` / `25` | `AO1`, `AO2` → Motor TT Stânga |
| **Driver `TB6612FNG` – Motor B (Dreapta)** | `BIN1` / `BIN2` / `PWMB` | `GPIO 14` / `27` / `26` | `BO1`, `BO2` → Motor TT Dreapta |
| **Driver `TB6612FNG` – Alimentare** | `VM` / `VCC` / `STBY` / `GND` | `7.4V 2S` / `3.3V` / `3.3V` / `GND` | Comutator ON/OFF pe linia `+` a bateriei |
| **Telecomandă Web BLE** | Wireless | BLE | `web-controller/index.html` (`W A S D`, `Q/E`, `P1`, `P2`) |

- [ ] **Verificare rapidă**: bateria 2S Li-Ion încărcată (`> 7.4V`), switch ON, apasă `W` → ambele roți trag înainte sincron; apasă `P1` pe banc.
