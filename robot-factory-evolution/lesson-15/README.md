# Lecția 15 [RBF2.15] – Kit FPV Dual-Radio (ESP32-CAM + RBFesp)

## Ce conține acest folder
- **`FPV_Cam/`** — Firmware pentru **AI-Thinker ESP32-CAM**: cockpit web integrat la `http://192.168.4.1`, stream video low-latency `HQVGA (240x176)` la `:81/stream`, far LED la `/flash` și canale Wi-Fi `1, 5, 9, 13` pentru 16 roboți simultan.
- **`RBFesp/`** — Firmware BLE pentru robot (**ESP32 Dev Module**) cu funcția `move(left, right)`, limitare de viteză anti-brownout (`FPV_MAX_SPEED = 145`), `W A S D` + pivot steering pe **`Q` / `E`** și oprire de siguranță la deconectare.
- **`presentation/index.html`** — Prezentarea interactivă a Lecției 15.

## Pași Rapizi (PC Chrome, Android Chrome & iPhone Bluefy)
1. **ESP32-CAM**: Deschide `FPV_Cam/FPV_Cam.ino`, schimbă `#define ROBOT_ID 1` cu numărul tău (`1..16`), selectează **`AI Thinker ESP32-CAM`** (`Huge APP`, `PSRAM: Enabled`) și încarcă codul. Apoi **separă placa USB `ESP32-CAM-MB`** și alimentează camera pe robot doar la **`5V` și `GND`**.
2. **Robot ESP32**: Deschide `RBFesp/RBFesp.ino`, schimbă `#define BLUETOOTH_NAME`, selectează **`ESP32 Dev Module`** și încarcă codul.
3. **Conectare Wi-Fi**: Conectează laptopul sau telefonul la rețeaua **`FPV_XX`** (parola: `12345678`).
4. **Deschide Cockpitul**: Intră în browser la **`http://192.168.4.1`**:
   - **PC / Android Chrome (o singură dată)**: Dacă apare bannerul galben BLE, folosește cele 2 butoane **Copy** din banner pentru a activa `chrome://flags/#unsafely-treat-insecure-origin-as-secure` cu `http://192.168.4.1` -> **Enabled** -> **Relaunch**.
   - **iPhone**: Deschide direct `http://192.168.4.1` în aplicația **Bluefy** (nu necesită setări).
5. Apasă **`Connect Camera`** și **`Connect BLE`** — conduci cu **`W A S D`**, pivot **`Q / E`** și stop **`X`**!
