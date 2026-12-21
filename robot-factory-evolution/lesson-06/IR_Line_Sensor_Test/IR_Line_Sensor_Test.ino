/****************************************************************
 *  Robot Factory: Evolution (RF 2.0) — Lecția 06 [RBF2.6]
 *  Sketch: IR_Line_Sensor_Test.ino
 *  Scop: Calibrarea și testarea senzorilor optici IR de podea
 *        (TCRT5000) pe suprafață ALBĂ vs. bandă NEAGRĂ.
 *
 *  Cablare Senzori IR (Analogic ADC1) -> ESP32:
 *    - Senzor Stânga  (AO/OUT) -> GPIO 34
 *    - Senzor Dreapta (AO/OUT) -> GPIO 35
 *    - VCC -> 3.3V (sau 5V) | GND -> GND
 ****************************************************************/

const int PIN_IR_LEFT  = 34;
const int PIN_IR_RIGHT = 35;
const int THRESHOLD    = 2000; // Prag 0..4095 (ajustați după citiri)

void setup() {
  Serial.begin(115200);
  delay(600);
  pinMode(PIN_IR_LEFT, INPUT);
  pinMode(PIN_IR_RIGHT, INPUT);
  analogReadResolution(12);

  Serial.println("================================================");
  Serial.println("  RF 2.0 — TEST SENZORI IR PODEA (Lectia 06)    ");
  Serial.println("  Stanga = GPIO 34 | Dreapta = GPIO 35          ");
  Serial.println("================================================");
}

void loop() {
  int valL = analogRead(PIN_IR_LEFT);
  int valR = analogRead(PIN_IR_RIGHT);

  Serial.print("Stanga(34): ");
  Serial.print(valL);
  Serial.print(valL > THRESHOLD ? " [HIGH]  |  " : " [LOW ]  |  ");

  Serial.print("Dreapta(35): ");
  Serial.print(valR);
  Serial.println(valR > THRESHOLD ? " [HIGH]" : " [LOW ]");

  delay(200);
}
