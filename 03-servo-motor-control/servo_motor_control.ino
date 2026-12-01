#include <Servo.h>

Servo myServo;

void setup()
{
  myServo.attach(9);
  Serial.begin(9600);
}

void loop()
{
  myServo.write(0);
  Serial.println("Servo Position: 0 Degree");
  delay(2000);

  myServo.write(90);
  Serial.println("Servo Position: 90 Degree");
  delay(2000);

  myServo.write(180);
  Serial.println("Servo Position: 180 Degree");
  delay(2000);
}
