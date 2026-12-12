# Lecția 15 [RBF2.15] – Kit FPV Dual-Radio (ESP32-CAM + RBFesp)

## 📥 Descarcă Tot Kitul cu 1 Click
👉 **[Descarcă `lesson-15-fpv-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-15/lesson-15-fpv-kit.zip)**  
*(Click pe link → se descarcă instant ZIP-ul → Click dreapta → `Extract All` → deschide `FPV_Cam/FPV_Cam.ino` și `RBFesp/RBFesp.ino` în Arduino IDE!)*

---

## Ce conține arhiva
- **`FPV_Cam/`** — Firmware pentru **AI-Thinker ESP32-CAM**: cockpit web integrat la `http://192.168.4.1`, stream video low-latency `HQVGA (240x176)` la `:81/stream`, far LED la `/flash` și canale Wi-Fi `1, 5, 9, 13` pentru 16 roboți simultan.
- **`RBFesp/`** — Firmware BLE pentru robot (**ESP32 Dev Module**) cu joystick 3×3 (`Q W E / A S D / Z X C`), Cruise Control pe **`2`**, frână totală pe **`S`**, viteză maximă `180` și butoane live de calibrare direcție (`Swap L/R`, `Inv L`, `Inv R`).

## Pași Rapizi (PC Chrome, Android Chrome & iPhone Bluefy)
1. **ESP32-CAM**: Deschide `FPV_Cam/FPV_Cam.ino`, schimbă `#define ROBOT_ID 1` cu numărul tău (`1..16`), selectează **`AI Thinker ESP32-CAM`** (`Huge APP`, `PSRAM: Enabled`) și încarcă codul. Apoi **separă placa USB `ESP32-CAM-MB`** și alimentează camera pe robot doar la **`5V` și `GND`**.
2. **Robot ESP32**: Deschide `RBFesp/RBFesp.ino`, schimbă `#define BLUETOOTH_NAME`, selectează **`ESP32 Dev Module`** și încarcă codul.
3. **Conectare Wi-Fi**: Conectează laptopul sau telefonul la rețeaua **`FPV_XX`** (parola: `12345678`).
4. **Deschide Cockpitul**: Intră în browser la **`http://192.168.4.1`** (pe PC/Android Chrome folosește o dată cele 2 butoane **Copy** din banner pentru `chrome://flags`; pe iPhone folosește direct **Bluefy**).
5. Apasă **`Connect Camera`** și **`Connect BLE`** — conduci glisând degetul pe **`Q W E / A S D / Z X C`**, **`2`** = Cruise Control, **`S`** = Stop total!
