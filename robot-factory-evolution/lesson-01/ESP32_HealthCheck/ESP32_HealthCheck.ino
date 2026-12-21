/****************************************************************
 *  Robot Factory: Evolution (RF 2.0) — Lecția 01 [RBF2.1]
 *  Sketch: ESP32_HealthCheck.ino
 *  Scop: Verificarea plăcii ESP32 (LED intern + telemetrie chip)
 *  Placa Arduino IDE: ESP32 Dev Module | Baud: 115200
 ****************************************************************/

const int PIN_LED = 2; // LED albastru integrat pe ESP32 DevKit

void printSystemInfo() {
  Serial.println("==========================================");
  Serial.println("  RF 2.0 — ESP32 HEALTH CHECK (Lectia 01) ");
  Serial.println("==========================================");
  Serial.print("Chip Model   : "); Serial.println(ESP.getChipModel());
  Serial.print("Chip Cores   : "); Serial.println(ESP.getChipCores());
  Serial.print("CPU Freq     : "); Serial.print(ESP.getCpuFreqMHz()); Serial.println(" MHz");
  Serial.print("Flash Size   : "); Serial.print(ESP.getFlashChipSize() / (1024 * 1024)); Serial.println(" MB");
  Serial.print("Free Heap    : "); Serial.print(ESP.getFreeHeap()); Serial.println(" bytes");
  Serial.print("Chip ID (MAC): "); Serial.printf("%012llX\n", ESP.getEfuseMac());
  Serial.println("==========================================");
  Serial.println("Status: ESP32 sanatos! LED-ul de pe GPIO 2 clipeste.");
}

void setup() {
  Serial.begin(115200);
  delay(800);
  pinMode(PIN_LED, OUTPUT);
  printSystemInfo();
}

void loop() {
  static unsigned long beat = 0;
  beat++;

  digitalWrite(PIN_LED, HIGH);
  Serial.print("[Heartbeat #");
  Serial.print(beat);
  Serial.println("] LED ON  | Sistem activ");
  delay(500);

  digitalWrite(PIN_LED, LOW);
  delay(500);
}
