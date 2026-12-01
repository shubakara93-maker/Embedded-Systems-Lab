# Experiment 6: UART Communication Between Two Microcontrollers

## Aim
To establish serial communication between two microcontrollers using the UART communication protocol.

## Components Required
- Two ESP32 development boards
- Jumper wires
- USB cables
- Computer

## Working Principle
UART (Universal Asynchronous Receiver Transmitter) is a serial communication protocol used to exchange data between electronic devices.

In this experiment:
- The transmitter sends the message "Hello Receiver".
- The receiver reads the incoming message.
- The received message is displayed on the Serial Monitor.

## Pin Connections

| Transmitter ESP32 | Receiver ESP32 |
|---|---|
| TX2 (GPIO 17) | RX2 (GPIO 16) |
| RX2 (GPIO 16) | TX2 (GPIO 17) |
| GND | GND |

**Note:** Connect the transmitter's TX pin to the receiver's RX pin, and connect both boards' grounds together.

## Program Code

### 1. Transmitter Code

```cpp
HardwareSerial UART(2);

void setup()
{
  Serial.begin(115200);
  UART.begin(9600, SERIAL_8N1, 16, 17);
}

void loop()
{
  UART.println("Hello Receiver");
  Serial.println("Message Sent");
  delay(1000);
}
```

### 2. Receiver Code

```cpp
HardwareSerial UART(2);

void setup()
{
  Serial.begin(115200);
  UART.begin(9600, SERIAL_8N1, 16, 17);
}

void loop()
{
  if (UART.available())
  {
    String message = UART.readStringUntil('\n');
    Serial.print("Received: ");
    Serial.println(message);
  }
}
```

## Concepts Learned
- UART serial communication
- Transmitter and receiver operation
- Serial data transmission
- TX and RX pin configuration
- Baud rate configuration
- ESP32 HardwareSerial library

## Result
UART communication was established between two microcontrollers. The transmitter successfully sent messages, and the receiver displayed the received data on the Serial Monitor.
