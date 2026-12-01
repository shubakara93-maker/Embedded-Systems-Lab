# Experiment 9: IoT-Based LDR Monitoring Using MQTT

## Aim
To interface an LDR sensor with ESP32 and transmit light intensity readings to an MQTT broker using Wi-Fi.

## Components Required
- ESP32 development board
- LDR sensor
- Resistor
- Breadboard
- Jumper wires
- Wi-Fi connection

## Working Principle
The LDR senses the surrounding light intensity. The ESP32 reads the analog sensor value through GPIO 34.

The measured value is then:
1. Read using `analogRead()`.
2. Converted into a string.
3. Published to an MQTT broker.
4. Updated every 2 seconds.

## Pin Connections

| Component | ESP32 Pin |
|---|---|
| LDR voltage-divider output | GPIO 34 |
| Power | 3.3V |
| Ground | GND |

## Communication Details
- Protocol: MQTT
- Broker: broker.hivemq.com
- Port: 1883
- Topic: ece/esp32/ldr

## Program Code

```cpp
#include <WiFi.h>
#include <PubSubClient.h>

// Replace with your Wi-Fi details
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// MQTT Broker
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

// MQTT Topic
const char* mqtt_topic = "ece/esp32/ldr";

WiFiClient espClient;
PubSubClient client(espClient);

#define LDR_PIN 34

// Connect to Wi-Fi
void connectWiFi()
{
  Serial.print("Connecting to WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// Connect to MQTT Broker
void reconnectMQTT()
{
  while (!client.connected())
  {
    Serial.print("Connecting to MQTT Broker...");

    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str()))
    {
      Serial.println("Connected");
    }
    else
    {
      Serial.print("Failed, rc=");
      Serial.print(client.state());
      Serial.println(" Retrying in 2 seconds...");
      delay(2000);
    }
  }
}

void setup()
{
  Serial.begin(115200);

  connectWiFi();

  client.setServer(mqtt_server, mqtt_port);

  randomSeed(micros());
}

void loop()
{
  if (!client.connected())
  {
    reconnectMQTT();
  }

  client.loop();

  // Read LDR value
  int ldrValue = analogRead(LDR_PIN);

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  // Convert integer to string
  char msg[10];
  sprintf(msg, "%d", ldrValue);

  // Publish to MQTT
  if (client.publish(mqtt_topic, msg))
  {
    Serial.println("Published Successfully");
  }
  else
  {
    Serial.println("Publish Failed");
  }

  Serial.println("--------------------------");

  delay(2000);
}
```

## Concepts Learned
- LDR sensor interfacing
- ESP32 analog input
- Wi-Fi connectivity
- MQTT communication protocol
- MQTT broker and topics
- Publishing sensor data to the cloud
- IoT-based monitoring

## Result
The ESP32 successfully reads light intensity values from the LDR sensor and publishes the readings to an MQTT broker through Wi-Fi at regular intervals.
