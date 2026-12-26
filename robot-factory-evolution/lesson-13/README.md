# Lecția 13 [RBF2.13] – Senzori IR Evitare Bordură Sumo ("Don't Fall Mode")

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-13-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-13/lesson-13-kit.zip)**

## Ce conține
- **`lesson13/lesson13.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Autonomie de ring Sumo cu 2 senzori IR digitali (`GPIO 18` Stânga & `GPIO 19` Dreapta):
  - Execuție neblocantă pe `loop()`: orice apăsare de tastă oprește instant programul autonom!
  - **`P1`**: modul *„Mers pe ALB – Evitare Bordură NEAGRĂ”* cu auto-calibrare digitală (`LOW` / `HIGH`) în primele 3 secunde (oprire, retragere, rotire în interior și continuare).
  - **`P2`**: test live de diagnostic al senzorilor IR digitali (afișează `0 (LOW)` / `1 (HIGH)` stânga/dreapta la fiecare `250 ms` în consola BLE).
  - Include securitate BLE cu parolă (`ROBOT_PASSWORD`) și control manual `WASD`.

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Driver `TB6612FNG` – Canal A (Dreapta)** | `AIN1` / `AIN2` / `PWMA` | `GPIO 32` / `33` / `25` | Motoare TT alimentate la `7.4V 2S` |
| **Driver `TB6612FNG` – Canal B (Stânga)** | `BIN1` / `BIN2` / `PWMB` | `GPIO 14` / `27` / `26` | `STBY → 3.3V`, `GND` comun |
| **Senzor IR Stânga (Digital)** | `DO` / `OUT` | `GPIO 18` | `VCC → 3.3V/5V`, `GND → GND` (montat față-stânga) |
| **Senzor IR Dreapta (Digital)** | `DO` / `OUT` | `GPIO 19` | `VCC → 3.3V/5V`, `GND → GND` (montat față-dreapta) |
| **Telecomandă Web BLE** | Wireless | BLE | Parolă `ROBOT_PASSWORD` + `P1` (Auto) / `P2` (Diagnostic) |

- [ ] **De ce `GPIO 18` & `19`?** Sunt pini digitali frontali liberi pe ESP32, fără conflicte cu driverul de motoare sau Bluetooth BLE!
- [ ] **Verificare rapidă**: rulează mai întâi **`P2`** și mișcă robotul peste ALB și NEGRU ca să confirmi că ambii senzori comută clar între `0 (LOW)` și `1 (HIGH)` (reglează potențiometrul senzorului dacă nu se schimbă LED-ul).
