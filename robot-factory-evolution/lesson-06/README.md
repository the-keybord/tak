# Lecția 06 [RBF2.6] – Diagnostic Tracțiune `TB6612FNG` & Senzori Optici IR

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-06-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-06/lesson-06-kit.zip)**

## Ce conține
- **`Motor_Diagnostics/Motor_Diagnostics.ino`** — Secvență completă de diagnostic pe banc pentru driverul dual **`TB6612FNG`** (Motor A, Motor B, Înainte, Înapoi, Rotire Stânga/Dreapta).
- **`IR_Line_Sensor_Test/IR_Line_Sensor_Test.ino`** — Test live pentru senzorii optici de podea **`TCRT5000`** (`GPIO 34` Stânga, `GPIO 35` Dreapta), cu afișarea valorilor ADC (`0..4095`).

## Mapare Pini Standard RF 2.0
- **Motor A**: `AIN1 = 32` | `AIN2 = 33` | `PWMA = 25`
- **Motor B**: `BIN1 = 14` | `BIN2 = 27` | `PWMB = 26`
- **Senzori IR**: Stânga = `GPIO 34` | Dreapta = `GPIO 35`
