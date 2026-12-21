/****************************************************************
 *  Robot Factory: Evolution (RF 2.0) — Lecția 06 [RBF2.6]
 *  Sketch: Motor_Diagnostics.ino
 *  Scop: Diagnostic pe banc (fără roți sau cu șasiul ridicat)
 *        pentru driverul dual de motoare TB6612FNG.
 *
 *  Mapare Pini Standard RF 2.0 (TB6612FNG -> ESP32):
 *    - Motor A (Stânga):  AIN1 = 32 | AIN2 = 33 | PWMA = 25
 *    - Motor B (Dreapta): BIN1 = 14 | BIN2 = 27 | PWMB = 26
 *    - STBY -> conectat la 3.3V pe shield (permanent activ)
 ****************************************************************/

const int PIN_AIN1 = 32;
const int PIN_AIN2 = 33;
const int PIN_PWMA = 25;

const int PIN_BIN1 = 14;
const int PIN_BIN2 = 27;
const int PIN_PWMB = 26;

void setMotors(int speedA, int speedB) {
  speedA = constrain(speedA, -255, 255);
  speedB = constrain(speedB, -255, 255);

  // Motor A
  if (speedA > 0) {
    digitalWrite(PIN_AIN1, HIGH); digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, speedA);
  } else if (speedA < 0) {
    digitalWrite(PIN_AIN1, LOW); digitalWrite(PIN_AIN2, HIGH);
    analogWrite(PIN_PWMA, -speedA);
  } else {
    digitalWrite(PIN_AIN1, LOW); digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, 0);
  }

  // Motor B
  if (speedB > 0) {
    digitalWrite(PIN_BIN1, HIGH); digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, speedB);
  } else if (speedB < 0) {
    digitalWrite(PIN_BIN1, LOW); digitalWrite(PIN_BIN2, HIGH);
    analogWrite(PIN_PWMB, -speedB);
  } else {
    digitalWrite(PIN_BIN1, LOW); digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, 0);
  }
}

void stopMotors() {
  setMotors(0, 0);
}

void setup() {
  Serial.begin(115200);
  delay(600);

  pinMode(PIN_AIN1, OUTPUT);
  pinMode(PIN_AIN2, OUTPUT);
  pinMode(PIN_PWMA, OUTPUT);
  pinMode(PIN_BIN1, OUTPUT);
  pinMode(PIN_BIN2, OUTPUT);
  pinMode(PIN_PWMB, OUTPUT);
  stopMotors();

  Serial.println("================================================");
  Serial.println("  RF 2.0 — DIAGNOSTIC TB6612FNG (Lectia 06)     ");
  Serial.println("  Tineti sasiul ridicat pe banc in timpul test! ");
  Serial.println("================================================");
}

void loop() {
  Serial.println("1. Motor A INAINTE (2s)");
  setMotors(180, 0);
  delay(2000);
  stopMotors();
  delay(800);

  Serial.println("2. Motor B INAINTE (2s)");
  setMotors(0, 180);
  delay(2000);
  stopMotors();
  delay(800);

  Serial.println("3. Ambele Motoare INAINTE (2s)");
  setMotors(180, 180);
  delay(2000);
  stopMotors();
  delay(800);

  Serial.println("4. Ambele Motoare INAPOI (2s)");
  setMotors(-180, -180);
  delay(2000);
  stopMotors();
  delay(800);

  Serial.println("5. Rotire pe loc STANGA (1s) -> DREAPTA (1s)");
  setMotors(-180, 180);
  delay(1000);
  setMotors(180, -180);
  delay(1000);
  stopMotors();

  Serial.println("--- Pauza 3 secunde inainte de reluare ---");
  delay(3000);
}
