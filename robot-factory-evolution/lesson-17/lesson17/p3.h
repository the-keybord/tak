#pragma once
#include "RemoteCore.h"

// Program 3 (Lecția 17): Test demonstrativ 0° -> 90° -> 0°
void p3() {
  monitor.println(">>> P3: Test Servo 0 -> 90 -> 0 <<<");
  setServoAngle(SERVO_POS_0);
  delay(800);
  setServoAngle(SERVO_POS_90);
  delay(1000);
  setServoAngle(SERVO_POS_0);
  delay(500);
}
