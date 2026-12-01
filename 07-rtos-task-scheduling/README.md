# Experiment 7: RTOS Task Scheduling with Different Priorities

## Aim
To create and schedule multiple tasks with different priorities using a Real-Time Operating System (RTOS).

## Components Required
- ESP32 development board
- LED (built-in LED on GPIO 2)
- USB cable
- Computer

## Working Principle
A Real-Time Operating System (RTOS) allows multiple tasks to execute seemingly at the same time by managing CPU time.

In this experiment, two tasks are created:

1. **LED Task:** Blinks the LED connected to GPIO 2 with a 1-second ON and 1-second OFF interval.
2. **Serial Task:** Prints a message to the Serial Monitor every 500 milliseconds.

The LED task has priority 2, while the Serial task has priority 1.

## Program Code

```cpp
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

TaskHandle_t LEDTask;
TaskHandle_t SerialTask;

// Task 1: Blink LED
void BlinkLED(void *pvParameters)
{
  pinMode(2, OUTPUT);

  while (true)
  {
    digitalWrite(2, HIGH);
    vTaskDelay(1000 / portTICK_PERIOD_MS);

    digitalWrite(2, LOW);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

// Task 2: Print message
void PrintSerial(void *pvParameters)
{
  while (true)
  {
    Serial.println("Task 2: Serial Monitor is Running");
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
}

void setup()
{
  Serial.begin(115200);

  xTaskCreate(
    BlinkLED,
    "LED Task",
    2048,
    NULL,
    2,
    &LEDTask
  );

  xTaskCreate(
    PrintSerial,
    "Serial Task",
    2048,
    NULL,
    1,
    &SerialTask
  );
}

void loop()
{
}
```

## Concepts Learned
- Real-Time Operating Systems (RTOS)
- Multitasking
- Task creation using `xTaskCreate()`
- Task priorities
- Task delays using `vTaskDelay()`
- Concurrent task execution

## Result
Two tasks were successfully created and scheduled using FreeRTOS. The LED blinked while messages were continuously printed to the Serial Monitor.
