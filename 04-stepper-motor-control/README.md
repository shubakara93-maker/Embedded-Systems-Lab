# Stepper Motor Direction and Speed Control

## Objective
To control the direction and speed of a stepper motor using Arduino UNO.

## Components Required
- Arduino UNO
- Stepper motor
- Motor driver
- Jumper wires
- External power supply (if required by the motor)

## Pin Connections

The Arduino Stepper library is configured with these pins:

- IN1: Digital Pin 8
- IN3: Digital Pin 10
- IN2: Digital Pin 9
- IN4: Digital Pin 11

## Concepts Covered
- Stepper motor interfacing
- Direction control
- Speed control
- Stepper motor library
- Serial Monitor

## Working Principle

The Arduino controls the stepper motor by sending a sequence of signals to its driver.

The experiment uses:
- Steps per revolution: 2048
- Speed setting: 10 RPM
- Clockwise rotation: Positive steps
- Anticlockwise rotation: Negative steps

The motor completes one revolution in each direction, with a one-second delay between movements.

## Arduino Library
Stepper.h

## Source Code

/*
  Experiment 4:
  Stepper Motor Direction and Speed Control
  Arduino UNO with ULN2003 Driver
*/

#include <Stepper.h>

// Number of steps per revolution
const int stepsPerRevolution = 2048;

// Initialize stepper motor
// Pin sequence: IN1, IN3, IN2, IN4
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);

  // Set motor speed to 10 RPM
  myStepper.setSpeed(10);
}

void loop() {

  // Clockwise Rotation
  Serial.println("Direction: Clockwise");
  Serial.println("Speed: 10 RPM");

  myStepper.step(stepsPerRevolution);
  delay(1000);

  // Anticlockwise Rotation
  Serial.println("Direction: Anticlockwise");
  Serial.println("Speed: 10 RPM");

  myStepper.step(-stepsPerRevolution);
  delay(1000);

}


## Result
The experiment demonstrates clockwise and anticlockwise rotation of a stepper motor at a configured speed of 10 RPM.
