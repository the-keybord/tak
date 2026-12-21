# Lecția 02 [RBF2.2] – Monitorizare Tensiune Baterie 2S Li-Ion (ADC)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-02-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-02/lesson-02-kit.zip)**

## Ce conține
- **`Battery_Voltage_Monitor/Battery_Voltage_Monitor.ino`** — Citește tensiunea pachetului 2S Li-Ion (`7.4V` nominal, `8.4V` plin) printr-un divizor rezistiv (`20kΩ` + `10kΩ`) pe **`GPIO 34`** (`ADC1`), calculează procentul de încărcare și avertizează pe LED (`GPIO 2`) dacă apare risc de *brownout* (`< 6.8V`).

## Pași Rapizi
1. Conectează divizorul de tensiune la **`GPIO 34`** și **`GND`** (nu aplica niciodată `7.4V` direct pe un pin GPIO de `3.3V`!).
2. Deschide `Battery_Voltage_Monitor/Battery_Voltage_Monitor.ino`, selectează **`ESP32 Dev Module`** și apasă **Upload**.
3. Urmărește tensiunea și statusul în **Serial Monitor** (`115200 baud`).
