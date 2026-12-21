/****************************************************************
 *  Robot Factory: Evolution (RF 2.0) — Lecția 05 [RBF2.5]
 *  Sketch: Ultrasonic_HC_SR04_Radar.ino
 *  Scop: Măsurarea distanței prin Time-of-Flight (ecou ultrasonic)
 *        cu modulul HC-SR04 conectat la ESP32.
 *
 *  Cablare HC-SR04 -> ESP32:
 *    - VCC  -> 5V
 *    - GND  -> GND
 *    - TRIG -> GPIO 18
 *    - ECHO -> GPIO 19
 ****************************************************************/

const int PIN_TRIG = 18;
const int PIN_ECHO = 19;
const int PIN_LED  = 2;

// Măsoară distanța în cm folosind media a 3 citiri valide
float measureDistanceCm() {
  float sum = 0;
  int valid = 0;

  for (int i = 0; i < 3; i++) {
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);

    unsigned long duration = pulseIn(PIN_ECHO, HIGH, 30000); // max ~5m
    if (duration > 0) {
      sum += (duration * 0.0343f) / 2.0f;
      valid++;
    }
    delay(15);
  }

  if (valid == 0) return -1.0f;
  return sum / valid;
}

void setup() {
  Serial.begin(115200);
  delay(600);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_LED, OUTPUT);

  Serial.println("================================================");
  Serial.println("  RF 2.0 — RADAR ULTRASONIC HC-SR04 (Lectia 05) ");
  Serial.println("  TRIG = GPIO 18 | ECHO = GPIO 19               ");
  Serial.println("================================================");
}

void loop() {
  float cm = measureDistanceCm();

  if (cm < 0) {
    Serial.println("Distanta: --- (Niciun obstacol in raza senzorului)");
    digitalWrite(PIN_LED, LOW);
  } else {
    Serial.print("Distanta: ");
    Serial.print(cm, 1);
    Serial.print(" cm (");
    Serial.print((int)(cm * 10));
    Serial.print(" mm)  |  Zona: ");

    if (cm < 15.0f) {
      Serial.println("PERICOL — OBSTACOL FOARTE APROAPE!");
      digitalWrite(PIN_LED, HIGH);
    } else if (cm < 40.0f) {
      Serial.println("ATENTIE — Obstacol in apropiere");
      digitalWrite(PIN_LED, LOW);
    } else {
      Serial.println("DRUM LIBER");
      digitalWrite(PIN_LED, LOW);
    }
  }

  delay(200);
}
