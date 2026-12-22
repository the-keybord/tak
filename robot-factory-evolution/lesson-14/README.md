# Lecția 14 [RBF2.14] – Senzor Digital IR pe `GPIO 4` & Control Autonom (`RBFesp`)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-14-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-14/lesson-14-kit.zip)**

## Ce conține
- **`lesson14/lesson14.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Program de laborator pentru testarea și integrarea senzorului digital conectat pe **`GPIO 4`** cu motoarele `TB6612FNG`:
  - **`P1`**: deplasare autonomă controlată de starea digitală a senzorului de pe `GPIO 4` (merge înainte cât timp `digitalRead(4) == 0`, se oprește altfel; se oprește oricând prin apăsarea unei taste din BLE).
  - **`P2`**: citire instantanee `digitalRead(4)` trimisă în consola BLE.
  - Include securitate BLE cu parolă (`ROBOT_PASSWORD`).

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Driver `TB6612FNG` – Motor A** | `AIN1` / `AIN2` / `PWMA` | `GPIO 32` / `33` / `25` | `AO1`, `AO2` → Motor TT A |
| **Driver `TB6612FNG` – Motor B** | `BIN1` / `BIN2` / `PWMB` | `GPIO 14` / `27` / `26` | `BO1`, `BO2` → Motor TT B |
| **Senzor Digital IR / Obstacol** | `DO` / `OUT` | `GPIO 4` | `VCC → 3.3V/5V`, `GND → GND` (`0` = merge, `1` = stop) |
| **Acumulator 2S Li-Ion (`7.4V`)** | `VIN` / `VM` + `GND` | Shield `VIN` + `GND` | Switch ON/OFF pe bateria 2S |
| **Telecomandă Web BLE** | Wireless | BLE | Parolă `ROBOT_PASSWORD` + `P1` (Auto) / `P2` (Citire `GPIO 4`) |

- [ ] **Verificare rapidă**: apasă **`P2`** ca să verifici că `GPIO 4` întoarce `0` și `1` la trecerea peste obstacol/linie, apoi testează **`P1`**.
