/****************************************************************
 *  Robot Factory: Evolution (RF 2.0) — Lecția 04 [RBF2.4]
 *  Sketch: Harness_Pin_Tester.ino
 *  Scop: Verificarea pe banc a fasciculului de cabluri sertizate
 *        (Main Cable Harness) pentru driverul TB6612FNG.
 *
 *  Cum se folosește:
 *    1. Deconectează driverul TB6612FNG (testează doar cablurile!).
 *    2. Încarcă sketch-ul și deschide Serial Monitor (115200 baud).
 *    3. Programul activează pe rând fiecare pin de comandă timp de 2s
 *       la 3.3V, ca să poți verifica continuitatea cu multimetrul
 *       sau cu un LED de test la capătul conectorului DuPont/JST.
 ****************************************************************/

struct PinCheck {
  const char *label;
  int gpio;
};

const PinCheck RF2_MOTOR_PINS[] = {
  { "Motor A - AIN1 (Directie 1)", 32 },
  { "Motor A - AIN2 (Directie 2)", 33 },
  { "Motor A - PWMA (Viteza PWM)", 25 },
  { "Motor B - BIN1 (Directie 1)", 14 },
  { "Motor B - BIN2 (Directie 2)", 27 },
  { "Motor B - PWMB (Viteza PWM)", 26 }
};

const int NUM_PINS = sizeof(RF2_MOTOR_PINS) / sizeof(RF2_MOTOR_PINS[0]);

void setup() {
  Serial.begin(115200);
  delay(600);

  for (int i = 0; i < NUM_PINS; i++) {
    pinMode(RF2_MOTOR_PINS[i].gpio, OUTPUT);
    digitalWrite(RF2_MOTOR_PINS[i].gpio, LOW);
  }

  Serial.println("================================================");
  Serial.println("  RF 2.0 — HARNESS PIN TESTER (Lectia 04)       ");
  Serial.println("  Masoara 3.3V pe fiecare fir sertizat pe rand! ");
  Serial.println("================================================");
}

void loop() {
  for (int i = 0; i < NUM_PINS; i++) {
    Serial.print(">>> ACTIV (3.3V): GPIO ");
    Serial.print(RF2_MOTOR_PINS[i].gpio);
    Serial.print(" -> ");
    Serial.println(RF2_MOTOR_PINS[i].label);

    digitalWrite(RF2_MOTOR_PINS[i].gpio, HIGH);
    delay(2000);
    digitalWrite(RF2_MOTOR_PINS[i].gpio, LOW);
    delay(400);
  }

  Serial.println("--- Ciclu complet! Repornire in 2 secunde... ---");
  delay(2000);
}
