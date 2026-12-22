# Lecția 11 [RBF2.11] – Validarea Tracțiunii în Arenă (Sprint Racing & Sumo)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-11-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-11/lesson-11-kit.zip)**

## Ce conține
- **`lesson11/lesson11.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Versiune calibrată pentru turneul din arenă:
  - Viteză crescută de arenă (`DEFAULT_SPEED = 220`) și oprire automată de siguranță (`stopMotors()`) la deconectarea BLE.
  - **`P1`**: calibrare **Sprint Racing** (accelerare maximă `255`, frână de urgență, retragere).
  - **`P2`**: manevră tactică **Robot Sumo** (*Spin 360° & Ram*).

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Driver `TB6612FNG` – Motor A (Stânga)** | `AIN1` / `AIN2` / `PWMA` | `GPIO 32` / `33` / `25` | `AO1`, `AO2` → Motor TT Stânga |
| **Driver `TB6612FNG` – Motor B (Dreapta)** | `BIN1` / `BIN2` / `PWMB` | `GPIO 14` / `27` / `26` | `BO1`, `BO2` → Motor TT Dreapta |
| **Acumulator 2S Li-Ion (`7.4V`)** | `VIN` / `VM` + `GND` | Shield `VIN` + `GND` | Recomandat `> 7.6V` pentru Sprint la `255` |
| **Telecomandă Web BLE** | Wireless | BLE | `web-controller/index.html` (`W A S D`, `Q/E`, `P1`, `P2`) |

- [ ] **Failsafe BLE**: la deconectare, motoarele se opresc automat.
- [ ] **Verificare rapidă**: roțile sunt bine fixate pe axe, firele nu ating anvelopele, `#define BLUETOOTH_NAME` este unic în sală.
