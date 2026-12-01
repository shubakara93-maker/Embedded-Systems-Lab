# Experiment 5: Automatic Lamp Controller Using LDR and Timer

## Aim
To design an automatic lamp controller using an LDR sensor and Arduino UNO.

## Components Required
- Arduino UNO
- LDR (Light Dependent Resistor)
- LED
- Resistor
- Breadboard
- Jumper wires

## Working Principle
The LDR senses the surrounding light intensity and provides an analog value to the Arduino.

- When the LDR reading is below the threshold value, the LED turns ON.
- When the reading is equal to or above the threshold, the LED turns OFF.
- The `millis()` function checks the sensor at regular 500 ms intervals.

## Pin Connections
| Component | Arduino Pin |
|---|---|
| LDR analog output | A0 |
| LED | 8 |

## Program Code

```cpp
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
```

## Concepts Learned
- LDR sensor interfacing
- Analog input using `analogRead()`
- Digital output control
- Timer-based execution using `millis()`
- Automatic lighting control

## Result
An automatic lamp controller was designed using an LDR sensor and Arduino UNO. The LED switches according to the detected light intensity.
