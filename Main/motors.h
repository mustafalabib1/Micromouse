#include <Arduino.h>
// === Motor Driver Pins (L298N) ===
#define ENA 15
#define IN1 16
#define IN2 17
#define IN3 4
#define IN4 2
#define ENB 5

#define baseSpeed 127 // Base speed for both motors

void MotorsInit()
{
    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(ENB, OUTPUT);

    // Stop motors initially
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
}

void moveCar(int leftSpeed, int rightSpeed)
{
    digitalWrite(IN3, leftSpeed > 0);
    digitalWrite(IN4, leftSpeed < 0);
    analogWrite(ENB, abs(leftSpeed));

    digitalWrite(IN1, rightSpeed > 0);
    digitalWrite(IN2, rightSpeed < 0);
    analogWrite(ENA, abs(rightSpeed));
}
