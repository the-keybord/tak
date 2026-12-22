# Robot Factory: Evolution (RF 2.0) — Toate Etapele & Programele ESP32

Catalogul complet al programelor Arduino/ESP32 pentru toate etapele cursului **Robot Factory: Evolution (Nivelul 2, 11–15 ani)**, de la primul *Health Check* al plăcii ESP32 până la sistemul FPV Dual-Radio (BLE + Wi-Fi ESP32-CAM).

Fiecare folder de lecție conține un sketch Arduino complet și o arhivă **`lesson-XX-kit.zip`** generată automat pentru descărcare cu **1 singur click**.

---

## 🎮 Telecomandă Web Bluetooth (Lecțiile 07 – 14)
- **[`web-controller/index.html`](web-controller/index.html)** — Interfața Web Bluetooth (`WASD`, `Q/E`, `P1–P4` + Serial Monitor wireless). Deschide fișierul în Google Chrome / Edge și apasă **Connect**.

---

## 🗺️ Catalogul Complet al Lecțiilor & Programelor ESP32

| Lecție | Etapă / Temă | Program ESP32 | Descărcare 1-Click |
| :---: | :--- | :--- | :---: |
| **01** | Diagnoza Plăcii ESP32 & Telemetrie Chip | [`ESP32_HealthCheck`](lesson-01/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-01/lesson-01-kit.zip) |
| **02** | Monitorizare Tensiune Baterie 2S Li-Ion (ADC) | [`Battery_Voltage_Monitor`](lesson-02/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-02/lesson-02-kit.zip) |
| **03** | Anatomia ESP32, GPIO & Control PWM | [`ESP32_GPIO_PWM_Test`](lesson-03/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-03/lesson-03-kit.zip) |
| **04** | Verificare Cablaj & Fascicul Central (Harness) | [`Harness_Pin_Tester`](lesson-04/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-04/lesson-04-kit.zip) |
| **05** | Măsurare Distanță Time-of-Flight (`HC-SR04`) | [`Ultrasonic_HC_SR04_Radar`](lesson-05/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-05/lesson-05-kit.zip) |
| **06** | Diagnostic Motoare `TB6612FNG` & Senzori IR | [`Motor_Diagnostics` + `IR_Line_Sensor_Test`](lesson-06/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-06/lesson-06-kit.zip) |
| **07** | Introducere BLE & Template Modular `RBFesp` | [`RBFesp_Starter`](lesson-07/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-07/lesson-07-kit.zip) |
| **08** | Testare Wireless BLE Senzori (`IR` + `HC-SR04`) | [`RBFesp_Sensors_BLE`](lesson-08/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-08/lesson-08-kit.zip) |
| **09** | Pianul Wireless BLE cu Buzzer Pasiv (`GPIO 23`) | [`lesson09`](lesson-09/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-09/lesson-09-kit.zip) |
| **10** | Control Tracțiune Motoare DC (`TB6612FNG` + BLE) | [`lesson10`](lesson-10/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-10/lesson-10-kit.zip) |
| **11** | Validare Tracțiune Arenă (Sprint Racing & Sumo) | [`lesson11`](lesson-11/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-11/lesson-11-kit.zip) |
| **12** | Securitate BLE cu Parolă Privată (`ROBOT_PASSWORD`) | [`lesson12`](lesson-12/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-12/lesson-12-kit.zip) |
| **13** | Senzori IR Evitare Bordură Sumo ("Don't Fall Mode") | [`lesson13`](lesson-13/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-13/lesson-13-kit.zip) |
| **14** | Senzor Digital IR (`GPIO 4`) & Control Autonom | [`lesson14`](lesson-14/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-14/lesson-14-kit.zip) |
| **15** | Sistem FPV Dual-Radio (`ESP32-CAM` + `RBFesp`) | [`FPV_Cam` + `RBFesp`](lesson-15/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-15/lesson-15-kit.zip) |
| **17** | Control Servomotor pe 2 Butoane (`0°` / `90°`, Boot `0°`) | [`lesson17`](lesson-17/) | [ZIP](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-17/lesson-17-kit.zip) |

---

## 🔌 Pinout Standard Hardware RF 2.0 (ESP32 Dev Module)
- **Driver Motoare `TB6612FNG`**:
  - Motor A: `AIN1 = GPIO 32` | `AIN2 = GPIO 33` | `PWMA = GPIO 25`
  - Motor B: `BIN1 = GPIO 14` | `BIN2 = GPIO 27` | `PWMB = GPIO 26`
- **Buzzer Pasiv**: `GPIO 23`
- **Senzori IR Linie (Analogici ADC1)**: Stânga = `GPIO 34` | Dreapta = `GPIO 35` (sau Digital `GPIO 4` / `GPIO 32`)
- **Senzor Ultrasonic `HC-SR04`**: `TRIG = GPIO 18` | `ECHO = GPIO 19`
- **Camera `ESP32-CAM`**: Alimentată separat la **`5V` și `GND`** (după separarea plăcii USB `ESP32-CAM-MB`).
