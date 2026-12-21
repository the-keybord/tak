# Lecția 04 [RBF2.4] – Verificare Cablaj & Fascicul Central (Harness Tester)

## 📥 Descarcă Kitul cu 1 Click
👉 **[Descarcă `lesson-04-kit.zip`](https://raw.githubusercontent.com/the-keybord/tak/main/robot-factory-evolution/lesson-04/lesson-04-kit.zip)**

## Ce conține
- **`Harness_Pin_Tester/Harness_Pin_Tester.ino`** — Utilitar de banc pentru verificarea firelor DuPont/JST proaspăt sertizate: activează pe rând fiecare pin de comandă motoare (`GPIO 32, 33, 25, 14, 27, 26`) la `3.3V` timp de 2 secunde, afișând eticheta exactă în Serial Monitor.

## Pași Rapizi
1. Deconectează driverul TB6612FNG (testează doar fasciculul de cabluri!).
2. Încarcă `Harness_Pin_Tester/Harness_Pin_Tester.ino` pe **`ESP32 Dev Module`**.
3. Măsoară `3.3V` cu multimetrul sau cu un LED de test la capătul fiecărui fir sertizat pe măsură ce apare în **Serial Monitor** (`115200 baud`).
