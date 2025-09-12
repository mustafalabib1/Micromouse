#include <Arduino.h>
#include "Encoder.h"
#include "motors.h"

#define DegreesToTicks(degrees) ((degrees) / 18)

//== PID Constants ==
#define KP 1.0
#define KI 0.1
#define KD 0.01

//== PID State Variables ==
float integral = 0;
float prevError = 0;

void AngleControllerInit()
{
    EncoderInit();
    MotorsInit();
}
void resetAngleController()
{
    leftTicks = 0;
    rightTicks = 0;
    integral = 0;
    prevError = 0;
}

void rotateDegrees(float degrees, int speed)
{

    float targetTicks = DegreesToTicks(abs(degrees));
    int direction = (degrees > 0) ? 1 : -1; // 1 for right, -1 for left
    // Reset encoders
    leftTicks = 0;
    rightTicks = 0;
    // Start rotation
    moveCar(-speed * direction, speed * direction);
    // Keep rotating until both wheels reach target ticks
    while ((leftTicks + rightTicks) / 2 < targetTicks)
    {
        // Optionally add PID correction here to keep wheels balanced
    }
    SerialBT.println((leftTicks + rightTicks) / 2);
    // Stop the robot
    moveCar(0, 0);
}