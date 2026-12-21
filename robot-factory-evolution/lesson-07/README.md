# Lecția 07 [RBF2.7] – Introducere în BLE & Arhitectura Modulară `RBFesp`

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-07-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-07/lesson-07-kit.zip)**

## Ce conține
- **`RBFesp_Starter/`** — Template-ul modular BLE (`RBFesp_Starter.ino`, `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`):
  - Afișează live în consola Web Bluetooth fiecare tastă apăsată/eliberată și aprinde LED-ul de pe `GPIO 2`.
  - **`P1`**: Semnal luminos autonom **SOS** pe `GPIO 2`.

## Pași Rapizi
1. Deschide `RBFesp_Starter/RBFesp_Starter.ino`, personalizează `#define BLUETOOTH_NAME` și încarcă pe **`ESP32 Dev Module`**.
2. Deschide [`web-controller/index.html`](../web-controller/index.html) în **Google Chrome / Edge**, apasă **Connect** și testează tastele + butonul **`P1`**.
