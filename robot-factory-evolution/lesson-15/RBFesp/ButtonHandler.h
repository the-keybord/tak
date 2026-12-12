#pragma once
#include "RemoteCore.h"

// ==============================================================
//  3x3 Joystick Layout (Q W E / A S D / Z X C) + 2 = Cruise Control
//    Q: Pivot Fwd-Left    W: Forward      E: Pivot Fwd-Right
//    A: Spin Left         S: FULL STOP    D: Spin Right
//    Z: Pivot Back-Left   X: Backward     C: Pivot Back-Right
//    2: Toggle Cruise Control ON/OFF (auto-forward when idle)
// ==============================================================

char activeDriveKey = 0;
bool cruiseControl  = false;

bool isJoystickKey(char k) {
  return (k == 'Q' || k == 'W' || k == 'E' ||
          k == 'A' || k == 'S' || k == 'D' ||
          k == 'Z' || k == 'X' || k == 'C');
}

void applyDriveState() {
  switch (activeDriveKey) {
    case 'W': move(FPV_MAX_SPEED, FPV_MAX_SPEED);       break; // Forward
    case 'X': move(-FPV_MAX_SPEED, -FPV_MAX_SPEED);     break; // Backward
    case 'A': move(-FPV_TURN_SPEED, FPV_TURN_SPEED);    break; // Spin Left
    case 'D': move(FPV_TURN_SPEED, -FPV_TURN_SPEED);    break; // Spin Right
    case 'Q': move(0, FPV_PIVOT_SPEED);                 break; // Pivot Forward-Left
    case 'E': move(FPV_PIVOT_SPEED, 0);                 break; // Pivot Forward-Right
    case 'Z': move(0, -FPV_PIVOT_SPEED);                break; // Pivot Backward-Left
    case 'C': move(-FPV_PIVOT_SPEED, 0);                break; // Pivot Backward-Right
    case 'S': stopMotors();                             break; // Center Brake (always stops!)
    default:
      if (cruiseControl) {
        move(FPV_CRUISE_SPEED, FPV_CRUISE_SPEED);
      } else {
        stopMotors();
      }
      break;
  }
}

void onAllDriveReleased() {
  activeDriveKey = 0;
  applyDriveState();
}

void resetDriveState() {
  activeDriveKey = 0;
  cruiseControl  = false;
  stopMotors();
}

void userSetup() {
  Serial.println("RF 2.0 3x3 Joystick + Cruise Control Ready!");
}

void onButton(KeyEvent event) {
  // Button 2: Toggle Cruise Control ON / OFF
  if (event == '2') {
    if (event.pressed) {
      cruiseControl = !cruiseControl;
      monitor.println(cruiseControl ? "[2] CRUISE: ON (auto-forward)" : "[2] CRUISE: OFF");
      applyDriveState();
    }
    return;
  }

  // Center key S: ALWAYS full stop & disables Cruise Control!
  if (event == 'S') {
    if (event.pressed) {
      cruiseControl = false;
      activeDriveKey = 'S';
      stopMotors();
      monitor.println("[S] FULL STOP (Cruise OFF)");
    } else if (activeDriveKey == 'S') {
      activeDriveKey = 0;
      stopMotors();
    }
    return;
  }

  if (!isJoystickKey(event.key)) return;

  if (event.pressed) {
    activeDriveKey = event.key;
    applyDriveState();
  } else {
    if (event.key == activeDriveKey) {
      const char keys[] = {'W', 'X', 'Q', 'E', 'A', 'D', 'Z', 'C'};
      char nextKey = 0;
      for (int i = 0; i < 8; i++) {
        if (remote.isPressed(keys[i])) {
          nextKey = keys[i];
          break;
        }
      }
      activeDriveKey = nextKey;
      applyDriveState();
    }
  }
}
