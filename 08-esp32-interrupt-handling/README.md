# Experiment 8: Interrupt Handling Using ESP32

## Aim
To implement interrupt handling in an embedded system using the ESP32 microcontroller.

## Components Required
- ESP32 development board
- USB cable
- Computer

## Working Principle
An interrupt is a signal that temporarily stops the normal program execution and allows the processor to handle an important event.

In this experiment:
- The ESP32 BOOT button is used to generate an interrupt.
- The interrupt is triggered on a falling edge.
- An Interrupt Service Routine (ISR) is executed whenever the button is pressed.
- The interrupt counter is incremented.
- The updated count is displayed on the Serial Monitor.

## Pin Configuration
| Component | ESP32 Pin |
|---|---|
| BOOT button | GPIO 0 |

## Program Code

```cpp
#define BUTTON_PIN 0

volatile int interruptCount = 0;
volatile bool interruptFlag = false;

// Interrupt Service Routine
void IRAM_ATTR buttonISR()
{
  interruptCount++;
  interruptFlag = true;
}

void setup()
{
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  attachInterrupt(
    digitalPinToInterrupt(BUTTON_PIN),
    buttonISR,
    FALLING
  );

  Serial.println("Interrupt Example");
  Serial.println("Press the BOOT button...");
}

void loop()
{
  if (interruptFlag)
  {
    interruptFlag = false;

    Serial.print("Interrupt Count = ");
    Serial.println(interruptCount);
  }
}
```

## Concepts Learned
- Hardware interrupts
- Interrupt Service Routine (ISR)
- `attachInterrupt()`
- Falling-edge triggering
- `volatile` variables
- GPIO input configuration

## Result
Interrupt handling was implemented successfully using ESP32. Each detected BOOT button press triggered the ISR and updated the interrupt counter displayed on the Serial Monitor.
