# Lecția 17 [RBF2.17] – Control Servomotor pe 2 Butoane (`0°` / `90°`)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-17-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-17/lesson-17-kit.zip)**

## Ce conține
- **`lesson17/lesson17.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Controlul unui servomotor (`SG90` / `MG90S`) integrat cu firmware-ul BLE `RBFesp`:
  - **La pornire (*boot*)**: servomotorul pornește automat în poziția **`0°`**.
  - **Butonul 1 (`0°`)**: tasta **`R`** (sau **`P1`**) din Web Bluetooth, ori buton fizic opțional pe **`GPIO 16`**.
  - **Butonul 2 (`90°`)**: tasta **`F`** (sau **`P2`**) din Web Bluetooth, ori buton fizic opțional pe **`GPIO 17`**.
  - **`P3`**: test demonstrativ `0° → 90° → 0°`.
  - Păstrează activ controlul motoarelor `TB6612FNG` pe **`W A S D`** și **`Q / E`**.

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Servomotor (`SG90` / `MG90S`)** | Semnal (Portocaliu/Galben) | `GPIO 13` | PWM hardware `50 Hz` (`LEDC Ch 4`), pornește la `0°` la boot (fără biblioteci externe!) |
| **Servomotor – Alimentare** | `VCC` (Roșu) / `GND` (Maro) | `5V` / `GND` | Alimentare din linia `5V` a plăcii de extensie |
| **Buton fizic `0°` (opțional)** | Contact NO | `GPIO 16` + `GND` | `INPUT_PULLUP` (nu necesită rezistor extern) |
| **Buton fizic `90°` (opțional)** | Contact NO | `GPIO 17` + `GND` | `INPUT_PULLUP` (nu necesită rezistor extern) |
| **Driver `TB6612FNG` – Motoare** | `A: AIN1/2/PWM` \| `B: BIN1/2/PWM` | `32/33/25` \| `14/27/26` | Control `W A S D` + `Q/E` activ în paralel |
| **Telecomandă Web BLE** | Wireless | BLE | `web-controller/index.html` (`RF2_Servo_Bot`) |

- [ ] **Bibliotecă necesară**: `ESP32Servo` instalată în Arduino IDE (Library Manager).
- [ ] **Verificare rapidă**: la alimentare, brațul servomotorului se aliniază la `0°`; apasă **`F`** / **`P2`** → se rotește la `90°`; apasă **`R`** / **`P1`** → revine la `0°`.

## 🔧 Provocare de Calibrare pentru Elevi
Unghiurile implicite (`0°` și `90°`) sunt doar punctul de plecare — în funcție de cum este montat brațul pe robot, deschide **`ButtonHandler.h`** și modifică valorile **`SERVO_POS_0`** și **`SERVO_POS_90`** (între `0` și `180`) până găsești pozițiile exacte pentru mecanismul tău (fără ca servomotorul să forțeze în capăt mecanic!).
