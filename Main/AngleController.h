#include "esp32-hal.h"
#include <Arduino.h>
#include "Encoder.h"
#include "motors.h"

#define DegreesToTicks(degrees) ((degrees) / (360 / 20))

//== PID State Variables ==
float integral = 0;
float prevError = 0;

void AngleControllerInit() {
  EncoderInit();
  MotorsInit();
}
void rotateDegrees(float degrees, int speed) {
  float targetTicks = DegreesToTicks(abs(degrees));
  int direction = (degrees > 0) ? 1 : -1;  // 1 for right, -1 for left
  // Reset encoders
  leftTicks = 0;
  rightTicks = 0;
  // Start rotation
  // Keep rotating until both wheels reach target ticks
  while (abs(leftTicks) < targetTicks || abs(rightTicks) < targetTicks) {
    if (abs(leftTicks) < targetTicks && abs(rightTicks) < targetTicks)
      moveCar(-speed * direction, speed * direction);
    else if (abs(leftTicks) < targetTicks && !abs(rightTicks) < targetTicks)
      moveCar(0, speed * direction);
    else if (abs(rightTicks) < targetTicks && !abs(leftTicks) < targetTicks)
      moveCar(-speed * direction, 0);
  }
  // Stop the robot
  moveCar(0, 0);
}
void Right90() {
  rotateDegrees(-90, baseSpeed);
  moveCar(-baseSpeed, baseSpeed);
  delay(4);
  moveCar(0, 0);
}
void Left90() {
  rotateDegrees(90, baseSpeed);
  moveCar(-baseSpeed, baseSpeed);
  delay(4);
  moveCar(0, 0);
}
void UTurn() {
  Left90();
  Left90();
}