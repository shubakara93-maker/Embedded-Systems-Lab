#define TX_PIN 17
#define RX_PIN 16

void setup()
{
  Serial.begin(9600);
  Serial2.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);
}

void loop()
{
  Serial2.println("Hello from ESP32!");
  Serial.println("Message sent");

  delay(1000);
}


#define RX_PIN 16
#define TX_PIN 17

void setup()
{
  Serial.begin(9600);
  Serial2.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);
}

void loop()
{
  if (Serial2.available())
  {
    String receivedData = Serial2.readStringUntil('\n');

    Serial.print("Received: ");
    Serial.println(receivedData);
  }
}
