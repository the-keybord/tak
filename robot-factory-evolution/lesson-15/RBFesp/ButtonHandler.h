#pragma once
#include "RemoteCore.h"

// ==============================================================
//  Available motor functions (defined in RBFesp.ino):
//    move(leftSpeed, rightSpeed);  // capped to +/- FPV_MAX_SPEED (145)
//    stopMotors();                 // stops both motors
// ==============================================================

void userSetup() {
  Serial.println("RF 2.0 FPV Drive Ready!");
}

void onButton(KeyEvent event) {
  // W: Forward
  if (event == 'W') {
    if (event.pressed) {
      move(FPV_MAX_SPEED, FPV_MAX_SPEED);
      monitor.println("[W] FORWARD");
    } else {
      stopMotors();
    }
  }
  // S: Backward
  else if (event == 'S') {
    if (event.pressed) {
      move(-FPV_MAX_SPEED, -FPV_MAX_SPEED);
      monitor.println("[S] BACKWARD");
    } else {
      stopMotors();
    }
  }
  // A: Spin Left in place
  else if (event == 'A') {
    if (event.pressed) {
      move(-FPV_TURN_SPEED, FPV_TURN_SPEED);
      monitor.println("[A] SPIN LEFT");
    } else {
      stopMotors();
    }
  }
  // D: Spin Right in place
  else if (event == 'D') {
    if (event.pressed) {
      move(FPV_TURN_SPEED, -FPV_TURN_SPEED);
      monitor.println("[D] SPIN RIGHT");
    } else {
      stopMotors();
    }
  }
  // Q: Pivot Left (left wheel stopped, right wheel forward)
  else if (event == 'Q') {
    if (event.pressed) {
      move(0, FPV_PIVOT_SPEED);
      monitor.println("[Q] PIVOT LEFT");
    } else {
      stopMotors();
    }
  }
  // E: Pivot Right (right wheel stopped, left wheel forward)
  else if (event == 'E') {
    if (event.pressed) {
      move(FPV_PIVOT_SPEED, 0);
      monitor.println("[E] PIVOT RIGHT");
    } else {
      stopMotors();
    }
  }
  // X: Emergency Stop
  else if (event == 'X') {
    stopMotors();
    if (event.pressed) monitor.println("[X] STOP");
  }
}
