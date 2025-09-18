#include <Arduino.h>
#ifndef enWalls
#include "WallsEnum.h"

#endif

#define FRONT_ULTRASONIC_ECHO_PIN 14
#define FRONT_ULTRASONIC_TRIG_PIN 12
#define RIGHT_ULTRASONIC_ECHO_PIN 33
#define RIGHT_ULTRASONIC_TRIG_PIN 25
#define LEFT_ULTRASONIC_ECHO_PIN 26
#define LEFT_ULTRASONIC_TRIG_PIN 27
void UltrasonicInit()
{
  pinMode(FRONT_ULTRASONIC_ECHO_PIN, INPUT);
  pinMode(FRONT_ULTRASONIC_TRIG_PIN, OUTPUT);
  pinMode(RIGHT_ULTRASONIC_ECHO_PIN, INPUT);
  pinMode(RIGHT_ULTRASONIC_TRIG_PIN, OUTPUT);
  pinMode(LEFT_ULTRASONIC_ECHO_PIN, INPUT);
  pinMode(LEFT_ULTRASONIC_TRIG_PIN, OUTPUT);
}
double readUltrasonic(int TRIG_PIN, int ECHO_PIN)
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 20000); // timeout for safety
  if (duration == 0)
    return 999; // if no echo
  return duration * 0.034 / 2.0;
}

float getFrontDistance()
{
  return readUltrasonic(FRONT_ULTRASONIC_TRIG_PIN, FRONT_ULTRASONIC_TRIG_PIN);
}
float getRightDistance()
{
  return readUltrasonic(RIGHT_ULTRASONIC_ECHO_PIN, RIGHT_ULTRASONIC_TRIG_PIN);
}
float getLEFTDistance()
{
  return readUltrasonic(LEFT_ULTRASONIC_ECHO_PIN, LEFT_ULTRASONIC_TRIG_PIN);
}

enWalls checkWalls(float frontThreshold = 4.0, float sideThreshold = 4.0)
{
  enWalls walls = enWalls::None;
  if (getFrontDistance() < frontThreshold)
    walls |= enWalls::Top;
  if (getRightDistance() < sideThreshold)
    walls |= enWalls::Right;
  if (getLEFTDistance() < sideThreshold)
    walls |= enWalls::Left;
  return walls;
}