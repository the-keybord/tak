# Lecția 09 [RBF2.9] – Pianul Wireless BLE cu Buzzer Pasiv (`RBFesp`)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-09-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-09/lesson-09-kit.zip)**

## Ce conține
- **`lesson09/lesson09.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Pian muzical wireless prin Web Bluetooth folosind un buzzer pasiv pe **`GPIO 23`**:
  - Tastele **`W, S, A, D`** generează frecvențe muzicale (`tone()`) cât timp sunt ținute apăsate și opresc sunetul la eliberare (`noTone()`).
  - **`P1`**: melodie demonstrativă automată (Do – Re – Mi – Do).

## Pași Rapizi
1. Conectează buzzer-ul pasiv la **`GPIO 23`** (`+`) și **`GND`** (`-`).
2. Deschide `lesson09/lesson09.ino`, personalizează `#define BLUETOOTH_NAME` și încarcă pe **`ESP32 Dev Module`**.
3. Conectează-te din [`web-controller/index.html`](../web-controller/index.html) și cântă din tastele `W A S D`!
