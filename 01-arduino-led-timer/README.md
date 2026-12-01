# Arduino LED Blinking and Timer Delay

## Objective
To understand basic digital output control and timing using Arduino UNO.

## Components Required
- Arduino UNO
- LED
- Resistor
- Breadboard
- Jumper wires

## Concepts Covered
- Digital output
- GPIO
- LED interfacing
- Delay and timing functions

## Working Principle
The Arduino controls the LED by switching its output pin between HIGH and LOW states with a time delay.

## Source Code

void setup() {
  // Configure digital pin 13 as OUTPUT
  pinMode(13, OUTPUT);
}

void loop() {
  // Slow blinking
  digitalWrite(13, HIGH);  // LED ON
  delay(500);              // Wait 500 milliseconds

  digitalWrite(13, LOW);   // LED OFF
  delay(500);              // Wait 500 milliseconds

  // Fast blinking
  digitalWrite(13, HIGH);  // LED ON
  delay(100);              // Wait 100 milliseconds

  digitalWrite(13, LOW);   // LED OFF
  delay(100);              // Wait 100 milliseconds
}

## Result
The LED blinking experiment demonstrates basic GPIO output control and timing using Arduino.
