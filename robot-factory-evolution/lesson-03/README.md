# Lecția 03 [RBF2.3] – Anatomia ESP32, GPIO & Control PWM

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-03-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-03/lesson-03-kit.zip)**

## Ce conține
- **`ESP32_GPIO_PWM_Test/ESP32_GPIO_PWM_Test.ino`** — Demonstrează controlul intensității prin **PWM** (`analogWrite` de la `0` la `255`) pe LED-ul intern (`GPIO 2`), cu mod automat *Fade* și control manual direct din **Serial Monitor**.

## Pași Rapizi
1. Deschide `ESP32_GPIO_PWM_Test/ESP32_GPIO_PWM_Test.ino` în Arduino IDE și încarcă-l pe **`ESP32 Dev Module`**.
2. Deschide **Serial Monitor** (`115200 baud`): scrie orice număr între **`0` și `255`** pentru a testa factorul de umplere (*duty cycle*), sau scrie **`auto`** pentru efectul *Fade*.
