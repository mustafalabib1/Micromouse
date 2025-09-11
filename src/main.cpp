#include <Arduino.h>
#include "AngleController.h"
#include "Encoder.h"
#include "motors.h"
#include "Ultrasonic.h"

void setup() {
  // Initialize Serial communication
  Serial.begin(9600);

  // Initialize encoders & motors 
  AngleControllerInit();

  // Initialize ultrasonic sensors
  UltrasonicInit();

  // Reset angle controller
  resetAngleController();
}

void loop() {
  // Read sensor values
  float frontDist = getFrontDistance();
  float rightDist = getRightDistance();
  float leftDist = getLeftDistance();

  // Print sensor values
  Serial.print("Front: ");
  Serial.print(frontDist);
  Serial.print(" cm, ");
  Serial.print("Right: ");
  Serial.print(rightDist);
  Serial.print(" cm, ");
  Serial.print("Left: ");
  Serial.print(leftDist);
  Serial.println(" cm");

  // User's existing code
  rotateDegrees(90,150);

  delay(500); // Delay to make serial output readable
}