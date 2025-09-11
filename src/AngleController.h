#include <Arduino.h>
#include "Encoder.h"
#include "motors.h"

//== Constants ===
#define TICKS_TO_METERS (WHEEL_CIRCUMFERENCE / TICKS_PER_REVOLUTION)
#define METERS_TO_TICKS (TICKS_PER_REVOLUTION / WHEEL_CIRCUMFERENCE)
#define RADIANS_TO_DEGREES (180.0 / PI)
#define DEGREES_TO_RADIANS (PI / 180.0)
#define WHEEL_CIRCUMFERENCE 0.065 // in meters
#define TICKS_PER_REVOLUTION 20.0 // Number of encoder ticks per wheel revolution
#define WHEEL_BASE 0.131          // Distance between the two wheels in meters
#define PI 3.14159265358979323846

//== PID Constants ==
#define KP 1.0
#define KI 0.1
#define KD 0.01

//== PID State Variables ==
float integral = 0;
float prevError = 0;

void AngleControllerInit() {
    EncoderInit();
    MotorsInit();
}
void resetAngleController() {
    leftTicks = 0;
    rightTicks = 0;
    integral = 0;
    prevError = 0;
}

void correctAngle(float targetAngle) {
    float distanceLeft = leftTicks * TICKS_TO_METERS;
    float distanceRight = rightTicks * TICKS_TO_METERS;

    float currentAngle = (distanceRight - distanceLeft) / WHEEL_BASE; // in radians
    currentAngle = currentAngle * RADIANS_TO_DEGREES; // convert to degrees

    float error = targetAngle - currentAngle;

    integral += error;

    float derivative = error - prevError;
    prevError = error;

    float correction = KP * error + KI * integral + KD * derivative;

    int leftSpeed = baseSpeed - correction;
    int rightSpeed = baseSpeed + correction;

    moveCar(leftSpeed, rightSpeed);
}

void rotateDegrees(float degrees, int speed) {
    resetAngleController();

    float targetAngle = degrees;
    int direction = (degrees > 0) ? 1 : -1; // 1 for right, -1 for left

    // Start turning
    moveCar(-speed * direction, speed * direction);

    float currentAngle = 0;
    while (abs(currentAngle) < abs(targetAngle)) {
        float distanceLeft = leftTicks * TICKS_TO_METERS;
        float distanceRight = rightTicks * TICKS_TO_METERS;
        currentAngle = (distanceRight - distanceLeft) / WHEEL_BASE * RADIANS_TO_DEGREES;
        delay(5); // Small delay
    }

    // Stop the robot
    moveCar(0, 0);
}