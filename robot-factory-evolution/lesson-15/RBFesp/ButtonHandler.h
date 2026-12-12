#pragma once
#include "RemoteCore.h"

// ==============================================================
//  Available motor functions (defined in RBFesp.ino):
//    move(leftSpeed, rightSpeed);  // capped to +/- FPV_MAX_SPEED (145)
//    stopMotors();                 // stops both motors
// ==============================================================

char activeDriveKey = 0;

bool isDriveKey(char k) {
  return (k == 'Q' || k == 'W' || k == 'E' || k == 'A' || k == 'S' || k == 'D');
}

void applyDriveKey(char k) {
  switch (k) {
    case 'W': move(FPV_MAX_SPEED, FPV_MAX_SPEED);     break; // Forward
    case 'S': move(-FPV_MAX_SPEED, -FPV_MAX_SPEED);   break; // Backward
    case 'A': move(-FPV_TURN_SPEED, FPV_TURN_SPEED);  break; // Spin Left
    case 'D': move(FPV_TURN_SPEED, -FPV_TURN_SPEED);  break; // Spin Right
    case 'Q': move(0, FPV_PIVOT_SPEED);               break; // Pivot Left
    case 'E': move(FPV_PIVOT_SPEED, 0);               break; // Pivot Right
    default:  stopMotors();                           break;
  }
}

void userSetup() {
  Serial.println("RF 2.0 Seamless FPV Drive Ready!");
}

void onButton(KeyEvent event) {
  // X: Emergency Stop
  if (event == 'X') {
    activeDriveKey = 0;
    stopMotors();
    if (event.pressed) monitor.println("[X] STOP");
    return;
  }

  if (!isDriveKey(event.key)) return;

  if (event.pressed) {
    // Immediately switch to the newly touched/pressed drive key (zero stop stutter!)
    activeDriveKey = event.key;
    applyDriveKey(activeDriveKey);
  } else {
    // Only change/stop if the released key was the currently active drive key
    if (event.key == activeDriveKey) {
      const char fallbackOrder[] = {'W', 'S', 'Q', 'E', 'A', 'D'};
      char nextKey = 0;
      for (int i = 0; i < 6; i++) {
        if (remote.isPressed(fallbackOrder[i])) {
          nextKey = fallbackOrder[i];
          break;
        }
      }
      activeDriveKey = nextKey;
      applyDriveKey(activeDriveKey);
    }
  }
}
