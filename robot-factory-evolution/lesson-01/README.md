# Lecția 01 [RBF2.1] – Diagnoza Plăcii ESP32 (Health Check)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-01-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-01/lesson-01-kit.zip)**

## Ce conține
- **`ESP32_HealthCheck/ESP32_HealthCheck.ino`** — Primul program de verificare a plăcii ESP32: face să clipească LED-ul integrat (`GPIO 2`) și afișează în Serial Monitor (`115200 baud`) modelul cipului, frecvența CPU, memoria Flash, RAM-ul liber și adresa MAC.

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin ESP32 | Alimentare / Observații |
| :--- | :---: | :--- |
| **ESP32 Dev Module** | — | Alimentat prin cablu **USB de date** de la laptop |
| **LED integrat pe placă** | `GPIO 2` | Intern (nu necesită fire externe) |

- [ ] **Dispozitive externe**: niciunul (placa se testează goală pe USB).
- [ ] **Verificare rapidă**: LED-ul albastru clipește la fiecare 1 s, iar Serial Monitor (`115200 baud`) afișează modelul cipului și MAC-ul.

## Pași Rapizi
1. Deschide `ESP32_HealthCheck/ESP32_HealthCheck.ino` în **Arduino IDE**.
2. Selectează placa **`ESP32 Dev Module`** și portul COM al plăcii.
3. Apasă **Upload** și deschide **Serial Monitor** la **`115200 baud`**.
