# DC Motor Direction and Speed Control Using PWM

## Objective
To control the direction and speed of a DC motor using Arduino UNO, an L298N motor driver, and PWM signals.

## Components Required
- Arduino UNO
- DC Motor
- L298N Motor Driver
- External motor power supply
- Jumper wires

## Pin Connections

| L298N | Arduino UNO |
|---|---|
| IN1 | Digital Pin 8 |
| IN2 | Digital Pin 9 |
| ENA | PWM Pin 10 |

## Concepts Covered
- DC motor interfacing
- Motor direction control
- Pulse Width Modulation (PWM)
- Digital output control
- Speed control using analogWrite()

## Working Principle

**Direction Control:**
The motor direction is controlled by changing the logic levels of IN1 and IN2 on the L298N driver.

- IN1 HIGH, IN2 LOW: Forward
- IN1 LOW, IN2 HIGH: Reverse
- IN1 LOW, IN2 LOW: Stop

**Speed Control:**
PWM signals are applied to the ENA pin using analogWrite().

The experiment tests different PWM values:
- 64 – 25% speed setting
- 128 – 50% speed setting
- 192 – 75% speed setting
- 255 – 100% PWM duty cycle

## Source Code


/*
  Experiment 2A:
  DC Motor Direction Control using L298N
*/

// L298N Motor Driver Connections
const int IN1 = 8;
const int IN2 = 9;
const int ENA = 10;

void setup() {
  // Configure motor driver pins as OUTPUT
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  // Set motor speed to maximum
  analogWrite(ENA, 255);
}

void loop() {

  // Forward Direction
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  delay(3000);

  // Stop Motor
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  delay(2000);

  // Reverse Direction
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  delay(3000);

  // Stop Motor
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  delay(2000);

}

/*
  Experiment 2B:
  DC Motor Speed Control using PWM
  L298N Motor Driver
*/

// L298N Motor Driver Connections
const int ENA = 10;
const int IN1 = 8;
const int IN2 = 9;

void setup() {
  // Configure motor driver pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // Set motor direction to forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void loop() {

  // 25% Speed
  analogWrite(ENA, 64);
  delay(3000);

  // 50% Speed
  analogWrite(ENA, 128);
  delay(3000);

  // 75% Speed
  analogWrite(ENA, 192);
  delay(3000);

  // 100% Speed
  analogWrite(ENA, 255);
  delay(3000);

  // Stop Motor
  analogWrite(ENA, 0);
  delay(3000);

}


## Result
The experiment demonstrates DC motor direction and speed control using an L298N motor driver and PWM signals.
