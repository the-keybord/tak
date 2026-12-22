# Lecția 12 [RBF2.12] – Securitate BLE cu Parolă Privată

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-12-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-12/lesson-12-kit.zip)**

## Ce conține
- **`lesson12/lesson12.ino`** (+ `RemoteCore.h`, `ButtonHandler.h`, `p1.h`–`p4.h`) — Protejează robotul împotriva conectărilor accidentale din arenă:
  - La conectare, robotul rămâne blocat (`stopMotors()`) și cere parola secretă din 4 taste (`#define ROBOT_PASSWORD "1234"`).
  - Maxim **3 încercări** sau **timeout 30 secunde** — după care deconectează automat intrusul!
  - Include direcția motoarelor calibrată pe cinematica reală RF 2.0 + programele **`P1`** (Sprint) și **`P2`** (Sumo).

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin Modul | Pin ESP32 | Observații |
| :--- | :---: | :---: | :--- |
| **Driver `TB6612FNG` – Canal A (Dreapta)** | `AIN1` / `AIN2` / `PWMA` | `GPIO 32` / `33` / `25` | Sens inversat software în `setMotors()` |
| **Driver `TB6612FNG` – Canal B (Stânga)** | `BIN1` / `BIN2` / `PWMB` | `GPIO 14` / `27` / `26` | Canal stânga în cinematica RF 2.0 |
| **Acumulator 2S Li-Ion (`7.4V`)** | `VIN` / `VM` + `GND` | Shield `VIN` + `GND` | Switch ON/OFF pe bateria 2S |
| **Telecomandă Web BLE** | Wireless | BLE | Introdu parola din 4 taste după **Connect** |

- [ ] **Verificare rapidă**: după **Connect**, motoarele rămân blocate până tastezi parola corectă (`* * * *` → `PAROLA CORECTA!`).

## Personalizare Parolă
Deschide `lesson12/lesson12.ino` și schimbă linia:
```cpp
#define ROBOT_PASSWORD "1234"
```
cu propriul tău cod secret din 4 taste (ex: `"1423"`, `"WASD"`).
