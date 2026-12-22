/****************************************************************
 *  ==============================================================
 *   RBFesp - ESP32 Remote Controller Core (Lecția 17)
 *   Control Servomotor 0° / 90° pe 2 Butoane + Tracțiune TB6612FNG
 *  ==============================================================
 *   Hardware:
 *   - Servomotor SG90 / MG90S -> GPIO 13 (alimentare 5V + GND)
 *   - La pornire (boot): Servo merge automat la 0°
 *   - Control BLE: Tasta 'R' (sau P1) -> 0° | Tasta 'F' (sau P2) -> 90°
 *   - Butoane fizice opționale (la GND, INPUT_PULLUP):
 *       GPIO 16 -> 0° | GPIO 17 -> 90°
 *  ==============================================================
 ****************************************************************/

#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <ESP32Servo.h>

#include "RemoteCore.h"

void _sendRemotePacket(const String &text);
void _sendRemoteRaw(const String &packet);

RemoteMonitor monitor;
RemoteController remote;

// ================= STUDENT CONFIGURATION =================
#define BLUETOOTH_NAME "RF2_Servo_Bot"
// =========================================================

#define SERVICE_UUID           "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHARACTERISTIC_UUID_RX "6e400002-b5a3-f393-e0a9-e50e24dcca9e"
#define CHARACTERISTIC_UUID_TX "6e400003-b5a3-f393-e0a9-e50e24dcca9e"

BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic = NULL;
bool isConnected = false;
bool isProgramRunning = false;
volatile char pendingProgram = '\0';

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
  _sendRemoteRaw("LOCK:P" + String(programKey));
  monitor.println(">>> RUNNING P", String(programKey) + " <<<");
  delay(50);

  if (programKey == '1') p1();
  else if (programKey == '2') p2();
  else if (programKey == '3') p3();
  else if (programKey == '4') p4();

  monitor.println(">>> P", String(programKey) + " Done! Ready.");
  _sendRemoteRaw("UNLOCK");
  isProgramRunning = false;
}

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    isConnected = true;
    remote._setConnected(true);
    Serial.println(">>> RBFesp Connected! (Lesson 17 - Servo 0/90) <<<");
    monitor.println("Connected! R / P1 = Servo 0 deg | F / P2 = Servo 90 deg");
    _sendRemoteRaw("UNLOCK");
  }

  void onDisconnect(BLEServer *pServer) {
    isConnected = false;
    remote._setConnected(false);
    stopMotors();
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
        pendingProgram = key;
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
  Serial.println("Starting RBFesp Lesson 17 (2-Button Servo 0/90 Control)...");

  // Inițializare motoare, servo (poziție 0° la boot) și butoane fizice
  userSetup();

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

  Serial.println("RBFesp Ready! Servo at 0 deg. Open web-controller/index.html.");
}

void loop() {
  // Verificare butoane fizice opționale (GPIO 16 -> 0°, GPIO 17 -> 90°)
  checkPhysicalServoButtons();

  // Execută programele P1-P4 pe loop()
  if (pendingProgram != '\0') {
    char prog = pendingProgram;
    pendingProgram = '\0';
    executeProgram(prog);
  }

  delay(10);
}
