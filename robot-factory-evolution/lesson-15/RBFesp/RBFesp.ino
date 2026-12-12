/****************************************************************
 *  ==============================================================
 *   RBFesp - ESP32 Remote Controller Core + RF 2.0 Motor Drive
 *  ==============================================================
 *   NOTE FOR STUDENTS:
 *   Edit your button controls in: ButtonHandler.h, p1.h - p4.h
 *   Change your robot name below (#define BLUETOOTH_NAME)
 *  ==============================================================
 ****************************************************************/

#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

#include "RemoteCore.h"

void _sendRemotePacket(const String &text);
void _sendRemoteRaw(const String &packet);

RemoteMonitor monitor;
RemoteController remote;

// ================= STUDENT CONFIGURATION =================
#define BLUETOOTH_NAME "Obsydian_Terminator"
// =========================================================

#define SERVICE_UUID           "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHARACTERISTIC_UUID_RX "6e400002-b5a3-f393-e0a9-e50e24dcca9e"
#define CHARACTERISTIC_UUID_TX "6e400003-b5a3-f393-e0a9-e50e24dcca9e"

// ================= RF 2.0 MOTOR PINOUT =================
// Motor A pins (Left)
const int IN1  = 32;
const int IN2  = 33;
const int PWMA = 25;

// Motor B pins (Right)
const int IN3  = 14;
const int IN4  = 27;
const int PWMB = 26;

// FPV Brownout-Safe Speed Cap (0..255)
#define FPV_MAX_SPEED    180
#define FPV_TURN_SPEED   155
#define FPV_PIVOT_SPEED  165
#define FPV_CRUISE_SPEED 155

// Runtime motor calibration flags (toggled live from FPV Cockpit UI!)
bool swapMotors  = false;
bool invertLeft  = false;
bool invertRight = false;

void initMotors() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(PWMB, OUTPUT);
}

void move(int leftSpeed, int rightSpeed) {
  leftSpeed  = constrain(leftSpeed,  -FPV_MAX_SPEED, FPV_MAX_SPEED);
  rightSpeed = constrain(rightSpeed, -FPV_MAX_SPEED, FPV_MAX_SPEED);

  if (swapMotors) {
    int tmp = leftSpeed;
    leftSpeed = rightSpeed;
    rightSpeed = tmp;
  }
  if (invertLeft)  leftSpeed  = -leftSpeed;
  if (invertRight) rightSpeed = -rightSpeed;

  // Motor A (Left)
  if (leftSpeed > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(PWMA, leftSpeed);
  } else if (leftSpeed < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    analogWrite(PWMA, -leftSpeed);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(PWMA, 0);
  }

  // Motor B (Right)
  if (rightSpeed > 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite(PWMB, rightSpeed);
  } else if (rightSpeed < 0) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    analogWrite(PWMB, -rightSpeed);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    analogWrite(PWMB, 0);
  }
}

void stopMotors() {
  move(0, 0);
}

BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic = NULL;
bool isConnected = false;
bool isProgramRunning = false;

void _sendRemoteRaw(const String &packet) {
  if (isConnected && pTxCharacteristic != NULL) {
    pTxCharacteristic->setValue(packet.c_str());
    pTxCharacteristic->notify();
  }
}

void _sendRemotePacket(const String &text) {
  Serial.print(text);
  _sendRemoteRaw("M:" + text);
}

#include "ButtonHandler.h"
#include "p1.h"
#include "p2.h"
#include "p3.h"
#include "p4.h"

void executeProgram(char programKey) {
  isProgramRunning = true;
  stopMotors();
  _sendRemoteRaw("LOCK:P" + String(programKey));
  monitor.println(">>> RUNNING P", String(programKey) + " <<<");
  delay(50);

  if (programKey == '1') p1();
  else if (programKey == '2') p2();
  else if (programKey == '3') p3();
  else if (programKey == '4') p4();

  stopMotors();
  monitor.println(">>> P", String(programKey) + " Done! Ready.");
  _sendRemoteRaw("UNLOCK");
  isProgramRunning = false;
}

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    isConnected = true;
    remote._setConnected(true);
    Serial.println(">>> RBFesp Connected! <<<");
    monitor.println("Connected! Max speed=180 | 2=Cruise | S=Stop");
    _sendRemoteRaw("UNLOCK");
  }

  void onDisconnect(BLEServer *pServer) {
    isConnected = false;
    remote._setConnected(false);
    resetDriveState(); // Safety failsafe: stop motors & disable cruise if BLE drops
    Serial.println("<<< RBFesp Disconnected! Motors stopped. >>>");
    pServer->startAdvertising();
  }
};

class MyRxCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    if (isProgramRunning) return;

    String message = pCharacteristic->getValue().c_str();

    // Runtime motor direction config: "C<swap><invL><invR>" e.g. "C010"
    if (message.length() >= 4 && message[0] == 'C') {
      swapMotors  = (message[1] == '1');
      invertLeft  = (message[2] == '1');
      invertRight = (message[3] == '1');
      stopMotors();
      monitor.println("[Motors] Swap:" + String(swapMotors) + " InvL:" + String(invertLeft) + " InvR:" + String(invertRight));
      return;
    }

    // Explicit all-keys-released sync packet "!" from cockpit (prevents stuck motors!)
    if (message.length() >= 1 && message[0] == '!') {
      onAllDriveReleased();
      return;
    }

    if (message.length() >= 2) {
      char action = message[0];
      char key = message[1];
      bool isPressed = (action == '+');
      remote._setKeyState(key, isPressed);

      // Key '2' is reserved for Cruise Control toggle (handled in ButtonHandler.h)
      if (key == '1' || key == '3' || key == '4') {
        if (isPressed) executeProgram(key);
        return;
      }

      KeyEvent event(key, isPressed);
      onButton(event);
    }
  }
};

void setup() {
  Serial.begin(115200);
  Serial.println("Starting RBFesp RF 2.0 FPV Robot...");

  initMotors();
  stopMotors();

  BLEDevice::init(BLUETOOTH_NAME);
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);

  pTxCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID_TX, BLECharacteristic::PROPERTY_NOTIFY);
  pTxCharacteristic->addDescriptor(new BLE2902());

  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID_RX,
      BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  pRxCharacteristic->setCallbacks(new MyRxCallbacks());

  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("RBFesp Ready! Connect from http://192.168.4.1");
  userSetup();
}

void loop() { delay(10); }
