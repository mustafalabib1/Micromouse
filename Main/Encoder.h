#include <Arduino.h>
volatile long leftTicks = 0;
volatile long rightTicks = 0;

void IRAM_ATTR leftEncoderISR()
{
    leftTicks++;
}
void IRAM_ATTR rightEncoderISR()
{
    rightTicks++;
}
void EncoderInit()
{
    pinMode(34, INPUT_PULLUP); // Left encoder signal
    pinMode(35, INPUT_PULLUP); // Right encoder signal
    attachInterrupt(digitalPinToInterrupt(34), leftEncoderISR, RISING);
    attachInterrupt(digitalPinToInterrupt(35), rightEncoderISR, RISING);
}
