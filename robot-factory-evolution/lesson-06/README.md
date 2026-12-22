# Lecția 06 [RBF2.6] – Diagnostic Tracțiune `TB6612FNG` & Senzori Optici IR

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-06-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-06/lesson-06-kit.zip)**

## Ce conține
- **`Motor_Diagnostics/Motor_Diagnostics.ino`** — Secvență completă de diagnostic pe banc pentru driverul dual **`TB6612FNG`** (Motor A, Motor B, Înainte, Înapoi, Rotire Stânga/Dreapta).
- **`IR_Line_Sensor_Test/IR_Line_Sensor_Test.ino`** — Test live pentru senzorii optici de podea **`TCRT5000`** (`GPIO 34` Stânga, `GPIO 35` Dreapta), cu afișarea valorilor ADC (`0..4095`).

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Driver `TB6612FNG` – Motor A** | `AIN1` / `AIN2` / `PWMA` | `GPIO 32` / `33` / `25` | Motor TT Stânga (`AO1`, `AO2`) |
| **Driver `TB6612FNG` – Motor B** | `BIN1` / `BIN2` / `PWMB` | `GPIO 14` / `27` / `26` | Motor TT Dreapta (`BO1`, `BO2`) |
| **Driver `TB6612FNG` – Power** | `VM` / `VCC` / `STBY` / `GND` | `7.4V 2S` / `3.3V` / `3.3V` / `GND` | `STBY` legat la `3.3V` (activ) |
| **Senzor IR Stânga (`TCRT5000`)** | `AO` (sau `OUT`) | `GPIO 34` | `VCC → 3.3V/5V`, `GND → GND` |
| **Senzor IR Dreapta (`TCRT5000`)** | `AO` (sau `OUT`) | `GPIO 35` | `VCC → 3.3V/5V`, `GND → GND` |

- [ ] **Siguranță test motoare**: ridică șasiul pe un suport (fără roți pe masă) înainte să pornești bateria `7.4V`!
- [ ] **Verificare rapidă**: ambele motoare răspund pe rând la `Motor_Diagnostics`, iar valorile IR se schimbă clar între ALB și NEGRU în `IR_Line_Sensor_Test`.
