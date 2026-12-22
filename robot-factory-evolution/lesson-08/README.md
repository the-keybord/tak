# Lecția 08 [RBF2.8] – Testare Wireless BLE a Senzorilor (`IR` & `HC-SR04`)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-08-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-08/lesson-08-kit.zip)**

## Ce conține
- **`RBFesp_Sensors_BLE/`** — Firmware modular BLE care permite citirea wireless a senzorilor direct în consola browserului (`monitor.println`):
  - Tasta **`Q`**: citește senzorul IR digital (`GPIO 32`) → `LINIE NEAGRĂ / SUPRAFAȚĂ ALBĂ`.
  - Tasta **`E`**: măsoară distanța în `cm` cu senzorul ultrasonic `HC-SR04` (`TRIG = GPIO 18`, `ECHO = GPIO 19`).
  - **`P1`**: stream live de telemetrie (IR + Ultrasonic) timp de 10 secunde.

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Senzor IR de Linie (`TCRT5000`)** | `DO` / `OUT` | `GPIO 32` | `VCC → 3.3V/5V`, `GND → GND` (testat cu tasta `Q`) |
| **Senzor Ultrasonic `HC-SR04`** | `TRIG` / `ECHO` | `GPIO 18` / `GPIO 19` | `VCC → 5V`, `GND → GND` (testat cu tasta `E`) |
| **Telecomandă Web BLE** | Wireless | BLE | `web-controller/index.html` (`RF2_Sensors_Bot`) |

- [ ] **Oprește alimentarea** înainte de a conecta/deconecta senzorii.
- [ ] **Verificare rapidă**: apasă `Q` (vezi starea IR), apasă `E` (vezi distanța în `cm`), apoi `P1` pentru 10 s de telemetrie live.

## Pași Rapizi
1. Deschide `RBFesp_Sensors_BLE/RBFesp_Sensors_BLE.ino`, schimbă `#define BLUETOOTH_NAME` și încarcă pe **`ESP32 Dev Module`**.
2. Conectează-te din [`web-controller/index.html`](../web-controller/index.html) și testează tastele **`Q`**, **`E`** și **`P1`**.
