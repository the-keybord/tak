/****************************************************************
 *  Robot Factory: Evolution (RF 2.0) — Lecția 02 [RBF2.2]
 *  Sketch: Battery_Voltage_Monitor.ino
 *  Scop: Monitorizarea tensiunii pachetului 2S Li-Ion (7.4V nominal)
 *        printr-un divizor de tensiune conectat la GPIO 34 (ADC1).
 *
 *  Divizor de tensiune recomandat (pentru maxim 8.4V -> < 3.3V):
 *    Baterie (+) ---[ R1 = 20k ohm ]---+---[ R2 = 10k ohm ]--- GND
 *                                      |
 *                                   GPIO 34
 *  Factor divizor: (R1 + R2) / R2 = 3.0
 ****************************************************************/

const int PIN_VBAT_ADC = 34; // ADC1_CH6 (compatibil cu Wi-Fi/BLE)
const int PIN_LED_WARN = 2;  // LED avertizare tensiune joasă

// Parametri divizor de tensiune (ajustați după rezistoarele folosite)
const float R1_OHM = 20000.0;
const float R2_OHM = 10000.0;
const float DIVIDER_RATIO = (R1_OHM + R2_OHM) / R2_OHM;

// Praguri 2S Li-Ion (2 x 18650 în serie)
const float VBAT_FULL     = 8.10; // ~95-100%
const float VBAT_NOMINAL  = 7.40; // ~50%
const float VBAT_LOW      = 6.80; // Încărcare necesară!
const float VBAT_CRITICAL = 6.40; // Risc brownout & degradare celule!

float readBatteryVoltage() {
  long totalMilliVolts = 0;
  const int SAMPLES = 16;
  for (int i = 0; i < SAMPLES; i++) {
    totalMilliVolts += analogReadMilliVolts(PIN_VBAT_ADC);
    delay(5);
  }
  float avgPinVolts = (totalMilliVolts / (float)SAMPLES) / 1000.0;
  return avgPinVolts * DIVIDER_RATIO;
}

void setup() {
  Serial.begin(115200);
  delay(600);
  pinMode(PIN_VBAT_ADC, INPUT);
  pinMode(PIN_LED_WARN, OUTPUT);
  analogReadResolution(12);

  Serial.println("============================================");
  Serial.println("  RF 2.0 — MONITOR BATERIE 2S Li-Ion (L02) ");
  Serial.println("============================================");
}

void loop() {
  float vbat = readBatteryVoltage();
  int percent = constrain((int)((vbat - 6.40) / (8.40 - 6.40) * 100.0), 0, 100);

  Serial.print("Tensiune 2S: ");
  Serial.print(vbat, 2);
  Serial.print(" V  (~");
  Serial.print(percent);
  Serial.print("%)  |  Status: ");

  if (vbat >= VBAT_FULL) {
    Serial.println("INCARCATA COMPLET (FULL)");
    digitalWrite(PIN_LED_WARN, LOW);
  } else if (vbat >= VBAT_NOMINAL) {
    Serial.println("OPTIMA PENTRU ARENA (OK)");
    digitalWrite(PIN_LED_WARN, LOW);
  } else if (vbat >= VBAT_LOW) {
    Serial.println("MEDIE — pregatiti incarcatorul");
    digitalWrite(PIN_LED_WARN, LOW);
  } else if (vbat >= VBAT_CRITICAL) {
    Serial.println("ATENTIE: TENSIUNE JOASA! Incarcati acum!");
    digitalWrite(PIN_LED_WARN, HIGH);
  } else {
    Serial.println("CRITIC: RISC BROWNOUT / BATERIE DECONECTATA!");
    digitalWrite(PIN_LED_WARN, !digitalRead(PIN_LED_WARN));
  }

  delay(1000);
}
