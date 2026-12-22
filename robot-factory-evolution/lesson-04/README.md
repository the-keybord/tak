# Lecția 04 [RBF2.4] – Verificare Cablaj & Fascicul Central (Harness Tester)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-04-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-04/lesson-04-kit.zip)**

## Ce conține
- **`Harness_Pin_Tester/Harness_Pin_Tester.ino`** — Utilitar de banc pentru verificarea firelor DuPont/JST proaspăt sertizate: activează pe rând fiecare pin de comandă motoare (`GPIO 32, 33, 25, 14, 27, 26`) la `3.3V` timp de 2 secunde, afișând eticheta exactă în Serial Monitor.

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Semnal Testat | Pin ESP32 | Tensiune / Rol |
| :--- | :---: | :--- |
| **Motor A – `AIN1`** (fir sertizat) | `GPIO 32` | Puls `3.3V` (2s) — Direcție 1 Motor A |
| **Motor A – `AIN2`** (fir sertizat) | `GPIO 33` | Puls `3.3V` (2s) — Direcție 2 Motor A |
| **Motor A – `PWMA`** (fir sertizat) | `GPIO 25` | Puls `3.3V` (2s) — Viteză PWM Motor A |
| **Motor B – `BIN1`** (fir sertizat) | `GPIO 14` | Puls `3.3V` (2s) — Direcție 1 Motor B |
| **Motor B – `BIN2`** (fir sertizat) | `GPIO 27` | Puls `3.3V` (2s) — Direcție 2 Motor B |
| **Motor B – `PWMB`** (fir sertizat) | `GPIO 26` | Puls `3.3V` (2s) — Viteză PWM Motor B |
| **Multimetru / LED de test** | Capăt cablu + `GND` | Verificare continuitate pe fiecare fir |

- [ ] **Driverul `TB6612FNG` este DECONECTAT** (testezi exclusiv fasciculul de cabluri!).
- [ ] **Verificare rapidă**: fiecare fir indică `3.3V` exact atunci când apare eticheta lui în Serial Monitor (`115200 baud`).

## Pași Rapizi
1. Deconectează driverul TB6612FNG și conectează fasciculul de fire la placa de extensie ESP32.
2. Încarcă `Harness_Pin_Tester/Harness_Pin_Tester.ino` pe **`ESP32 Dev Module`**.
3. Măsoară `3.3V` cu multimetrul sau cu un LED de test la capătul fiecărui fir sertizat.
