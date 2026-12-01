
void setup()
{
  pinMode(13, OUTPUT);
}

void loop()
{
  // Normal blinking
  digitalWrite(13, HIGH);
  delay(500);

  digitalWrite(13, LOW);
  delay(500);

  // Fast blinking
  digitalWrite(13, HIGH);
  delay(100);

  digitalWrite(13, LOW);
  delay(100);
}
