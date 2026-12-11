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

// ================= RF 2.0 TB6612FNG MOTOR PINOUT =================
#define PIN_PWMA 25   // Left motor PWM speed
#define PIN_AIN1 26   // Left motor direction 1
#define PIN_AIN2 27   // Left motor direction 2
#define PIN_STBY 14   // Driver standby (HIGH = active)
#define PIN_BIN1 12   // Right motor direction 1
#define PIN_BIN2 13   // Right motor direction 2
#define PIN_PWMB 33   // Right motor PWM speed

// FPV Brownout-Safe Speed Cap (0..255) — protects ESP32-CAM from motor spikes
#define FPV_MAX_SPEED   145
#define FPV_TURN_SPEED  125
#define FPV_PIVOT_SPEED 135

void initMotors() {
  pinMode(PIN_PWMA, OUTPUT);
  pinMode(PIN_AIN1, OUTPUT);
  pinMode(PIN_AIN2, OUTPUT);
  pinMode(PIN_STBY, OUTPUT);
  pinMode(PIN_BIN1, OUTPUT);
  pinMode(PIN_BIN2, OUTPUT);
  pinMode(PIN_PWMB, OUTPUT);
  digitalWrite(PIN_STBY, HIGH); // Enable TB6612FNG driver
}

void move(int leftSpeed, int rightSpeed) {
  leftSpeed  = constrain(leftSpeed,  -FPV_MAX_SPEED, FPV_MAX_SPEED);
  rightSpeed = constrain(rightSpeed, -FPV_MAX_SPEED, FPV_MAX_SPEED);

  // Left Motor (Channel A)
  if (leftSpeed > 0) {
    digitalWrite(PIN_AIN1, HIGH);
    digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, leftSpeed);
  } else if (leftSpeed < 0) {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, HIGH);
    analogWrite(PIN_PWMA, -leftSpeed);
  } else {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, 0);
  }

  // Right Motor (Channel B)
  if (rightSpeed > 0) {
    digitalWrite(PIN_BIN1, HIGH);
    digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, rightSpeed);
  } else if (rightSpeed < 0) {
    digitalWrite(PIN_BIN1, LOW);
    digitalWrite(PIN_BIN2, HIGH);
    analogWrite(PIN_PWMB, -rightSpeed);
  } else {
    digitalWrite(PIN_BIN1, LOW);
    digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, 0);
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
    monitor.println("Connected! FPV Safe Speed = 145/255.");
    _sendRemoteRaw("UNLOCK");
  }

  void onDisconnect(BLEServer *pServer) {
    isConnected = false;
    remote._setConnected(false);
    stopMotors(); // Safety failsafe: stop immediately if BLE drops
    Serial.println("<<< RBFesp Disconnected! Motors stopped. >>>");
    pServer->startAdvertising();
  }
};

class MyRxCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    if (isProgramRunning) return;

    String message = pCharacteristic->getValue().c_str();
    if (message.length() >= 2) {
      char action = message[0];
      char key = message[1];
      bool isPressed = (action == '+');
      remote._setKeyState(key, isPressed);

      if (isPressed && (key >= '1' && key <= '4')) {
        executeProgram(key);
        return;
      }
      if (!isPressed && (key >= '1' && key <= '4')) return;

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
