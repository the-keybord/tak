# Lecția 02 [RBF2.2] – Monitorizare Tensiune Baterie 2S Li-Ion (ADC)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-02-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-02/lesson-02-kit.zip)**

## Ce conține
- **`Battery_Voltage_Monitor/Battery_Voltage_Monitor.ino`** — Citește tensiunea pachetului 2S Li-Ion (`7.4V` nominal, `8.4V` plin) printr-un divizor rezistiv (`20kΩ` + `10kΩ`) pe **`GPIO 34`** (`ADC1`), calculează procentul de încărcare și avertizează pe LED (`GPIO 2`) dacă apare risc de *brownout* (`< 6.8V`).

## ⚡ Quick Check — Pini & Dispozitive Conectate
| Dispozitiv / Componentă | Pin ESP32 | Alimentare / Observații |
| :--- | :---: | :--- |
| **Divizor rezistiv baterie 2S** (`R1=20kΩ`, `R2=10kΩ`) | `GPIO 34` (`ADC1`) | Punctul median al divizorului (`max 2.8V` la `8.4V` baterie) |
| **Masă comună baterie 2S** | `GND` | Obligatoriu comună cu ESP32 |
| **LED avertizare tensiune joasă** | `GPIO 2` | LED integrat pe placă (se aprinde sub `6.8V`) |

- [ ] **Siguranță critică**: nu conecta niciodată `7.4V` / `8.4V` direct la `GPIO 34` fără divizor rezistiv (`max 3.3V` pe pinii ESP32!).
- [ ] **Verificare rapidă**: Serial Monitor (`115200 baud`) afișează tensiunea reală în `V` și procentul estimat.

## Pași Rapizi
1. Conectează divizorul de tensiune la **`GPIO 34`** și **`GND`**.
2. Deschide `Battery_Voltage_Monitor/Battery_Voltage_Monitor.ino`, selectează **`ESP32 Dev Module`** și apasă **Upload**.
3. Urmărește tensiunea și statusul în **Serial Monitor** (`115200 baud`).
