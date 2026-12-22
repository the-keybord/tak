# Lecția 15 [RBF2.15] – Kit FPV Dual-Radio (ESP32-CAM + RBFesp)

## 📥 Descarcă Tot Kitul cu 1 Click
👉 **[Descarcă `lesson-15-fpv-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-15/lesson-15-fpv-kit.zip)**  
*(Click pe link → se descarcă instant ZIP-ul → Click dreapta → `Extract All` → deschide `FPV_Cam/FPV_Cam.ino` și `RBFesp/RBFesp.ino` în Arduino IDE!)*

---

## Ce conține arhiva
- **`FPV_Cam/`** — Firmware pentru **AI-Thinker ESP32-CAM**: cockpit web integrat la `http://192.168.4.1`, stream video low-latency `HQVGA (240x176)` la `:81/stream`, far LED la `/flash` și canale Wi-Fi `1, 5, 9, 13` pentru 16 roboți simultan.
- **`RBFesp/`** — Firmware BLE pentru robot (**ESP32 Dev Module**) cu joystick 3×3 (`Q W E / A S D / Z X C`), Cruise Control pe **`2`**, frână totală pe **`S`**, viteză maximă `180` și butoane live de calibrare direcție (`Swap L/R`, `Inv L`, `Inv R`).

## ⚡ Quick Check — Pini & Dispozitive Conectate

### 1. Robot Principal (`ESP32 Dev Module` — `RBFesp.ino`)
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Driver `TB6612FNG` – Motor A (Stânga)** | `AIN1` / `AIN2` / `PWMA` | `GPIO 32` / `33` / `25` | `Swap L/R` & `Inv L/R` reglabili live din cockpit |
| **Driver `TB6612FNG` – Motor B (Dreapta)** | `BIN1` / `BIN2` / `PWMB` | `GPIO 14` / `27` / `26` | Limită anti-brownout: `FPV_MAX_SPEED = 180` |
| **Acumulator 2S Li-Ion (`7.4V`)** | `VIN` / `VM` + `GND` | Shield `VIN` + `GND` | Încărcat `> 7.8V` pentru alimentare dual-board |

### 2. Modul Cameră FPV (`AI-Thinker ESP32-CAM` — `FPV_Cam.ino`)
| Dispozitiv / Componentă | Pin ESP32-CAM | Conectare / Observații |
| :--- | :---: | :--- |
| **Alimentare `5V` stabilizat** | `5V` & `GND` | **DOAR pe `5V` + `GND`** după separarea plăcii USB `ESP32-CAM-MB`! (Niciodată pe `3.3V`!) |
| **Cameră `OV2640` (2 MP + PSRAM)** | Pini interni AI-Thinker | Conectată pe panglica CSI integrată (`PSRAM: Enabled`) |
| **Far LED Flash integrat** | `GPIO 4` | Controlat din cockpit prin butonul `Flash` (`/flash`) |

- [ ] **Verificare critică**: placa `ESP32-CAM-MB` este scoasă după upload, `ROBOT_ID` (`1..16`) este unic în sală, iar bateria robotului are `> 7.8V`.

## Pași Rapizi (PC Chrome, Android Chrome & iPhone Bluefy)
1. **ESP32-CAM**: Deschide `FPV_Cam/FPV_Cam.ino`, schimbă `#define ROBOT_ID 1` cu numărul tău (`1..16`), selectează **`AI Thinker ESP32-CAM`** (`Huge APP`, `PSRAM: Enabled`) și încarcă codul. Apoi **separă placa USB `ESP32-CAM-MB`** și alimentează camera pe robot doar la **`5V` și `GND`**.
2. **Robot ESP32**: Deschide `RBFesp/RBFesp.ino`, schimbă `#define BLUETOOTH_NAME`, selectează **`ESP32 Dev Module`** și încarcă codul.
3. **Conectare Wi-Fi**: Conectează laptopul sau telefonul la rețeaua **`FPV_XX`** (parola: `12345678`).
4. **Deschide Cockpitul**: Intră în browser la **`http://192.168.4.1`** (pe PC/Android Chrome folosește o dată cele 2 butoane **Copy** din banner pentru `chrome://flags`; pe iPhone folosește direct **Bluefy**).
5. Apasă **`Connect Camera`** și **`Connect BLE`** — conduci glisând degetul pe **`Q W E / A S D / Z X C`**, **`2`** = Cruise Control, **`S`** = Stop total!
