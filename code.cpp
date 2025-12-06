#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define in1 25
#define in2 26
#define in3 33
#define in4 32
#define ena 14
#define enb 12

BLECharacteristic *cc;
String prev = "";

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(ena, OUTPUT);
  pinMode(enb, OUTPUT);

  analogWrite(ena, 0);
  analogWrite(enb, 0);

  BLEDevice::init("esp32-car");

  BLEServer *sv = BLEDevice::createServer();
  BLEService *svc = sv->createService("6E400001-B5A3-F393-E0A9-E50E24DCCA9E");

  cc = svc->createCharacteristic(
        "6E400002-B5A3-F393-E0A9-E50E24DCCA9E",
        BLECharacteristic::PROPERTY_WRITE
      );

  svc->start();
  BLEDevice::getAdvertising()->start();
}

void loop() {
  String temp = cc->getValue().c_str();

  if (temp != "" && temp != prev) {
    prev = temp;
    char mv = temp[0];

    if (mv == 'F') {
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
      digitalWrite(in3, HIGH);
      digitalWrite(in4, LOW);
      analogWrite(ena, 220);
      analogWrite(enb, 220);
    }

    else if (mv == 'B') {
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      digitalWrite(in3, LOW);
      digitalWrite(in4, HIGH);
      analogWrite(ena, 220);
      analogWrite(enb, 220);
    }

    else if (mv == 'L') {
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      digitalWrite(in3, HIGH);
      digitalWrite(in4, LOW);
      analogWrite(ena, 200);
      analogWrite(enb, 200);
    }

    else if (mv == 'R') {
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
      digitalWrite(in3, LOW);
      digitalWrite(in4, HIGH);
      analogWrite(ena, 200);
      analogWrite(enb, 200);
    }

    else if (mv == 'S') {
      analogWrite(ena, 0);
      analogWrite(enb, 0);
      digitalWrite(in1, LOW);
      digitalWrite(in2, LOW);
      digitalWrite(in3, LOW);
      digitalWrite(in4, LOW);
    }
  }
}
