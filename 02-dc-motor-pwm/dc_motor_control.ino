// L298N Motor Driver Connections
const int IN1 = 8;
const int IN2 = 9;
const int ENA = 10;

void setup()
{
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
}

void loop()
{
  // Forward direction at full speed
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 255);
  delay(3000);

  // Stop the motor
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  delay(2000);

  // Reverse direction at full speed
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, 255);
  delay(3000);

  // Stop the motor
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  delay(2000);

  // Forward direction with different speeds
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  analogWrite(ENA, 64);
  delay(3000);

  analogWrite(ENA, 128);
  delay(3000);

  analogWrite(ENA, 192);
  delay(3000);

  analogWrite(ENA, 255);
  delay(3000);

  // Stop the motor
  analogWrite(ENA, 0);
  delay(3000);
}
