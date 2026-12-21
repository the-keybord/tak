# Web Bluetooth Remote Controller (`RBFesp`)

Interfața web de telecomandă Bluetooth Low Energy (BLE) pentru roboții **ESP32 RF 2.0** (Lecțiile 07 – 14).

## Cum se folosește
1. Deschide **`index.html`** în **Google Chrome** sau **Microsoft Edge** (pe laptop sau telefon Android).
2. Pornește robotul ESP32 cu firmware-ul `RBFesp` încărcat.
3. Apasă **`Connect`**, alege numele robotului tău și controlează-l cu tastele **`W A S D`**, **`Q / E`** și programele autonome **`P1 – P4`**.
4. Mesajele trimise de robot prin `monitor.println()` apar live în consola integrată!

*(Notă: pentru Lecția 15 FPV cu cameră video ESP32-CAM, cockpitul dual-radio este integrat direct în `FPV_Cam.ino` la `http://192.168.4.1`.)*
