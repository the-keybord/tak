# Lecția 05 [RBF2.5] – Radar Ultrasonic de Distanță (`HC-SR04`)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-05-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-05/lesson-05-kit.zip)**

## Ce conține
- **`Ultrasonic_HC_SR04_Radar/Ultrasonic_HC_SR04_Radar.ino`** — Măsoară distanța în `cm` și `mm` prin *Time-of-Flight* cu senzorul **`HC-SR04`** (`TRIG = GPIO 18`, `ECHO = GPIO 19`), filtrează zgomotul prin media a 3 citiri și aprinde LED-ul de avertizare (`GPIO 2`) la obstacole sub `15 cm`.

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Senzor Ultrasonic `HC-SR04`** | `VCC` | `5V` | Necesită `5V` stabil pentru impuls acustic |
| **Senzor Ultrasonic `HC-SR04`** | `GND` | `GND` | Masă comună |
| **Senzor Ultrasonic `HC-SR04`** | `TRIG` | `GPIO 18` | Ieșire digitală (impuls `10 µs`) |
| **Senzor Ultrasonic `HC-SR04`** | `ECHO` | `GPIO 19` | Intrare digitală (`pulseIn`) |
| **LED avertizare obstacol** | Intern | `GPIO 2` | Se aprinde la distanță `< 15 cm` |

- [ ] **Verificare rapidă**: pune palma la `10 cm` și `30 cm` în fața senzorului și verifică citirile în Serial Monitor (`115200 baud`).
