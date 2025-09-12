#include <Arduino.h>
#include "BluetoothSerial.h"
// #include "motors.h"
#include "AngleController.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

BluetoothSerial SerialBT;

void setup() {
  Serial.begin(9600);
  SerialBT.begin("Micromouse");  // Bluetooth device name
  Serial.println("The device started, now you can pair it with bluetooth!");
  AngleControllerInit();
}

void loop() {
  if (SerialBT.available()) {
    String command = SerialBT.readString();
    int angale = command.toInt();
    rotateDegrees(angale, baseSpeed);
  }
}
