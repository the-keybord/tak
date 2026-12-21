# Lecția 05 [RBF2.5] – Radar Ultrasonic de Distanță (`HC-SR04`)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-05-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-05/lesson-05-kit.zip)**

## Ce conține
- **`Ultrasonic_HC_SR04_Radar/Ultrasonic_HC_SR04_Radar.ino`** — Măsoară distanța în `cm` și `mm` prin *Time-of-Flight* cu senzorul **`HC-SR04`** (`TRIG = GPIO 18`, `ECHO = GPIO 19`), filtrează zgomotul prin media a 3 citiri și aprinde LED-ul de avertizare (`GPIO 2`) la obstacole sub `15 cm`.

## Cablare `HC-SR04` → ESP32
- `VCC` → `5V` | `GND` → `GND`
- `TRIG` → **`GPIO 18`** | `ECHO` → **`GPIO 19`**
