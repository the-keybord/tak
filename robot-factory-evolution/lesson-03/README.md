# Lecția 03 [RBF2.3] – Anatomia ESP32, GPIO & Control PWM

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-03-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-03/lesson-03-kit.zip)**

## Ce conține
- **`ESP32_GPIO_PWM_Test/ESP32_GPIO_PWM_Test.ino`** — Demonstrează controlul intensității prin **PWM** (`analogWrite` de la `0` la `255`) pe LED-ul intern (`GPIO 2`), cu mod automat *Fade* și control manual direct din **Serial Monitor**.

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin ESP32 | Alimentare / Observații |
| :--- | :---: | :--- |
| **ESP32 Dev Module** | — | Alimentat prin cablu USB de la laptop |
| **LED PWM (intern sau extern cu rezistor `220Ω`)** | `GPIO 2` | Semnal PWM `0 – 255` (`analogWrite`) |

- [ ] **Dispozitive externe**: opțional un LED extern cu rezistor `220Ω` între `GPIO 2` și `GND` (altfel folosește LED-ul integrat).
- [ ] **Verificare rapidă**: LED-ul pulsează lin (*Fade*), iar scrierea unui număr `0..255` în Serial Monitor schimbă instant luminozitatea.

## Pași Rapizi
1. Deschide `ESP32_GPIO_PWM_Test/ESP32_GPIO_PWM_Test.ino` în Arduino IDE și încarcă-l pe **`ESP32 Dev Module`**.
2. Deschide **Serial Monitor** (`115200 baud`): scrie orice număr între **`0` și `255`** pentru a testa factorul de umplere (*duty cycle*), sau scrie **`auto`** pentru efectul *Fade*.
