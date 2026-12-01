#include <Stepper.h>

const int stepsPerRevolution = 2048;

// Connect IN1, IN3, IN2, IN4 to Arduino pins 8, 10, 9, 11
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

void setup()
{
  Serial.begin(9600);
  myStepper.setSpeed(10);
}

void loop()
{
  Serial.println("Direction: Clockwise");
  Serial.println("Speed: 10 RPM");

  myStepper.step(stepsPerRevolution);
  delay(1000);

  Serial.println("Direction: Anticlockwise");
  Serial.println("Speed: 10 RPM");

  myStepper.step(-stepsPerRevolution);
  delay(1000);
}
