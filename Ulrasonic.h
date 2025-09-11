#include <Arduino.h>
#define FRONT_ULTRASONIC_ECHO_PIN 10
#define FRONT_ULTRASONIC_TRIG_PIN 9
#define RIGHT_ULTRASONIC_ECHO_PIN 4
#define RIGHT_ULTRASONIC_TRIG_PIN 5
#define LEFT_ULTRASONIC_ECHO_PIN 4
#define LEFT_ULTRASONIC_TRIG_PIN 5

void UltrasonicInit()
{
    pinMode(FRONT_ULTRASONIC_ECHO_PIN, INPUT);
    pinMode(FRONT_ULTRASONIC_TRIG_PIN, OUTPUT);
    pinMode(RIGHT_ULTRASONIC_ECHO_PIN, INPUT);
    pinMode(RIGHT_ULTRASONIC_TRIG_PIN, OUTPUT);
    pinMode(LEFT_ULTRASONIC_ECHO_PIN, INPUT);
    pinMode(LEFT_ULTRASONIC_TRIG_PIN, OUTPUT);
}
float getFrontDistance()
{
    return readUltrasonic(FRONT_ULTRASONIC_TRIG_PIN,FRONT_ULTRASONIC_TRIG_PIN );
}
float getRightDistance()
{
    return readUltrasonic(RIGHT_ULTRASONIC_ECHO_PIN, RIGHT_ULTRASONIC_TRIG_PIN);
}
float getLEFTDistance()
{
    return readUltrasonic(LEFT_ULTRASONIC_ECHO_PIN, LEFT_ULTRASONIC_TRIG_PIN);
}
double readUltrasonic(int TRIG_PIN,int ECHO_PIN)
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
