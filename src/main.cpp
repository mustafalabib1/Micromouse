#include <Arduino.h>
#include "BluetoothSerial.h"
// #include "motors.h"
#include "DistanceController.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

BluetoothSerial SerialBT;

void setup() {
  Serial.begin(9600);
  SerialBT.begin("Micromouse");  // Bluetooth device name
  Serial.println("The device started, now you can pair it with bluetooth!");
  DistanceControllerInit();
}

void loop() {
  if (SerialBT.available()) {
    char command = SerialBT.read();
    executeCommand(command);
    SerialBT.println("Left endcoder Ticks" + String(leftTicks) + "\tRgith encoer ticks " + String(rightTicks));
    // String command = SerialBT.readString();
    // if (command.startsWith("KP")) {
    //   KP = command.substring(2).toFloat();
    //   SerialBT.print("KP set to: ");
    //   SerialBT.println(KP);
    //   return;
    // } else if (command.startsWith("KI")) {
    //   KI = command.substring(2).toFloat();
    //   SerialBT.print("KI set to: ");
    //   SerialBT.println(KI);
    //   return;
    // } else if (command.startsWith("KD")) {
    //   KD = command.substring(2).toFloat();
    //   SerialBT.print("KD set to: ");
    //   SerialBT.println(KD);
    //   return;
    // } else {
    //   float distance = command.toFloat();
    //   moveDistance(distance, baseSpeed);
    // }
  }
}
#define FORWARD 'F'
#define BACKWARD 'B'
#define LEFT 'L'
#define RIGHT 'R'
#define CIRCLE 'C'
#define CROSS 'X'
#define TRIANGLE 'T'
#define SQUARE 'S'
#define START 'A'
#define PAUSE 'P'


void executeCommand(char command) {
  switch (command) {
    case FORWARD:
      // moveCar(baseSpeed, baseSpeed);
      StepForward();
      break;
    case BACKWARD:
      // moveCar(-baseSpeed, -baseSpeed);
      UTurn();
      // Perform action for moving backward
      break;
    case LEFT:
      // moveCar(-baseSpeed, baseSpeed);
      Left90();
      // Perform action for turning left
      break;
    case RIGHT:
      // moveCar(baseSpeed, -baseSpeed);
      Right90();
      // Perform action for turning right
      break;
    case CIRCLE:
      // Perform action for circle
      break;
    case CROSS:
      // Perform action for immediate stop or crossing
      break;
    case TRIANGLE:
      // Perform action for toggling a state (e.g., LED on/off)
      break;
    case SQUARE:
      moveCar(0, 0);
      // Perform action for retrieving and sending status information
      break;
    case START:
      // Perform action for starting a process or operation
      break;
    case PAUSE:
      // Perform action for pausing a process or operation
      break;
    default:
      // Invalid command received
      break;
  }
}
