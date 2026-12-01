const int ldrPin = A0;
const int ledPin = 8;

int threshold = 500;

unsigned long previousMillis = 0;
const long interval = 500;

void setup()
{
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval)
  {
    previousMillis = currentMillis;

    int ldrValue = analogRead(ldrPin);

    Serial.print("LDR Value: ");
    Serial.print(ldrValue);

    if (ldrValue < threshold)
    {
      digitalWrite(ledPin, HIGH);
      Serial.println(" --> Lamp ON");
    }
    else
    {
      digitalWrite(ledPin, LOW);
      Serial.println(" --> Lamp OFF");
    }
  }
}
