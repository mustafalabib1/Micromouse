#include <Arduino.h>
#include "AngleController.h"

#define DistanceToTicks(cm) ((cm)*20 / (6.5 * PI))  // Assuming wheel diameter is 6.5  cm

void DistanceControllerInit() {
  AngleControllerInit();
}


void moveDistance(float cm, int speed);

void StepForward() {
  moveDistance(13.3, baseSpeed);
}
void moveDistance(float cm, int speed) {
  float targetTicks = DistanceToTicks(abs(cm));
  int direction = (cm > 0) ? 1 : -1;  // forward or backward

  // Reset encoders
  leftTicks = 0;
  rightTicks = 0;


  while (abs(leftTicks) < targetTicks || abs(rightTicks) < targetTicks) {
    if (abs(leftTicks) < targetTicks && abs(rightTicks) < targetTicks)
      moveCar(baseSpeed, baseSpeed);
    else if (abs(leftTicks) < targetTicks && !abs(rightTicks) < targetTicks)
      moveCar(0, baseSpeed);
    else if (abs(rightTicks) < targetTicks && !abs(leftTicks) < targetTicks)
      moveCar(baseSpeed, 0);
  }

  // Stop the robot
  moveCar(0, 0);
}
