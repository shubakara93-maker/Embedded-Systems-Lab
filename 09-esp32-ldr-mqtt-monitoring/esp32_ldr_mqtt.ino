#include <WiFi.h>
#include <PubSubClient.h>

// Wi-Fi credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// MQTT broker details
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

const char* mqtt_topic = "yourname/esp32/ldr";

#define LDR_PIN 34

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi()
{
  delay(10);

  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

void reconnect()
{
  while (!client.connected())
  {
    Serial.print("Connecting to MQTT...");

    if (client.connect("ESP32_LDR_Client"))
    {
      Serial.println("Connected!");
    }
    else
    {
      Serial.print("Failed, state: ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup()
{
  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
}

void loop()
{
  if (!client.connected())
  {
    reconnect();
  }

  client.loop();

  int ldrValue = analogRead(LDR_PIN);

  char message[10];
  snprintf(message, sizeof(message), "%d", ldrValue);

  client.publish(mqtt_topic, message);

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  delay(2000);
}
