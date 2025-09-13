#include <Arduino.h>
#include "AngleController.h"

#define DistanceToTicks(cm) ((cm) * 20 / (6.5 * PI)) // Assuming wheel diameter is 6.5  cm

void DistanceControllerInit()
{
    AngleControllerInit();
}

// PID constants (tune these values experimentally)
// #define KP 1.0
// #define KI 0.0
// #define KD 0.0
float KP = 10.0;
float KI = 0.0;
float KD = 2.0;

float pidIntegral = 0;
float pidPrevError = 0;

void resetDistanceController()
{
    leftTicks = 0;
    rightTicks = 0;
    pidIntegral = 0;
    pidPrevError = 0;
}

void moveDistance(float cm, int speed)
{
    resetDistanceController();
    float targetTicks = DistanceToTicks(abs(cm));
    int direction = (cm > 0) ? 1 : -1; // forward or backward

    // Reset encoders
    leftTicks = 0;
    rightTicks = 0;

    pidIntegral = 0;
    pidPrevError = 0;

    while (((leftTicks + rightTicks) / 2.0) < targetTicks)
    {
        // --- PID on tick difference ---
        float error = leftTicks - rightTicks; // if >0 → left ahead
        pidIntegral += error;
        float derivative = error - pidPrevError;
        pidPrevError = error;

        float correction = KP * error + KI * pidIntegral + KD * derivative;

        // Adjust motor speeds
        int leftSpeed = (speed * direction) - correction;
        int rightSpeed = (speed * direction) + correction;

        moveCar(leftSpeed, rightSpeed);
    }

    // Stop the robot
    moveCar(0, 0);
}
