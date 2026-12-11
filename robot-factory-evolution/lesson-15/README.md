# Lecția 15 [RBF2.15] – Kit FPV Dual-Radio (ESP32-CAM + RBFesp)

## Ce conține acest folder
- **`FPV_Cam/`** — Firmware pentru **AI-Thinker ESP32-CAM** (include cockpitul web integrat la `http://192.168.4.1`, stream video la `:81/stream`, control far LED la `/flash` și răspândire automată pe canalele Wi-Fi `1, 5, 9, 13` pentru 16 roboți simultan).
- **`RBFesp/`** — Firmware BLE pentru placa principală a robotului (**ESP32 Dev Module**).
- **`fpv-controller/`** — Cockpit FPV offline pentru laptop (`START_FPV.bat` -> `http://localhost:8080`).
- **`presentation/index.html`** — Prezentarea interactivă a Lecției 15.

## Pași Rapizi de Testare
1. Deschide `FPV_Cam/FPV_Cam.ino` în Arduino IDE, schimbă `#define ROBOT_ID 1` cu numărul tău (`1..16`), selectează **`AI Thinker ESP32-CAM`** (`Huge APP`, `PSRAM: Enabled`) și încarcă codul.
2. Conectează Wi-Fi la **`FPV_XX`** (parola: `12345678`).
3. **Pe iPhone (Bluefy)** sau **Android/PC Chrome** *(cu `chrome://flags/#unsafely-treat-insecure-origin-as-secure` activat pentru `http://192.168.4.1`)*: deschide direct **`http://192.168.4.1`**.
4. **Pe laptop Windows (fără setări Chrome)**: rulează dublu-click pe **`fpv-controller/START_FPV.bat`** (`http://localhost:8080`).
5. Apasă **`Connect Camera`** și **`Connect BLE`** — conduci cu `W A S D` privind live din cockpit!
