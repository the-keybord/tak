/****************************************************************
 *  Robot Factory: Evolution (RF 2.0) — Lecția 03 [RBF2.3]
 *  Sketch: ESP32_GPIO_PWM_Test.ino
 *  Scop: Demonstrarea ieșirilor digitale (GPIO) și a semnalului PWM
 *        (analogWrite 0..255) pe LED-ul integrat ESP32 (GPIO 2).
 *
 *  Comenzi în Serial Monitor (115200 baud):
 *    - Scrie un număr între 0 și 255 -> setează manual PWM-ul LED-ului
 *    - Scrie "auto" -> revine la efectul automat de Fade (0 -> 255 -> 0)
 ****************************************************************/

const int PIN_PWM_LED = 2;

bool autoFadeMode = true;
int manualDuty = 0;

void setup() {
  Serial.begin(115200);
  delay(600);
  pinMode(PIN_PWM_LED, OUTPUT);

  Serial.println("===========================================");
  Serial.println("  RF 2.0 — GPIO & PWM LAB (Lectia 03)      ");
  Serial.println("===========================================");
  Serial.println("Scrie 0..255 pentru control manual PWM,");
  Serial.println("sau 'auto' pentru modul automat Fade.");
}

void checkSerialCommands() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();

  if (cmd.equalsIgnoreCase("auto")) {
    autoFadeMode = true;
    Serial.println(">> Mod AUTOMAT (Fade PWM 0 -> 255 -> 0)");
  } else if (cmd.length() > 0) {
    int val = constrain(cmd.toInt(), 0, 255);
    autoFadeMode = false;
    manualDuty = val;
    analogWrite(PIN_PWM_LED, manualDuty);
    Serial.print(">> Mod MANUAL: PWM = ");
    Serial.print(manualDuty);
    Serial.print("/255 (");
    Serial.print((manualDuty * 100) / 255);
    Serial.println("%)");
  }
}

void loop() {
  checkSerialCommands();

  if (autoFadeMode) {
    for (int duty = 0; duty <= 255 && autoFadeMode; duty += 5) {
      analogWrite(PIN_PWM_LED, duty);
      checkSerialCommands();
      delay(20);
    }
    for (int duty = 255; duty >= 0 && autoFadeMode; duty -= 5) {
      analogWrite(PIN_PWM_LED, duty);
      checkSerialCommands();
      delay(20);
    }
  } else {
    delay(20);
  }
}
