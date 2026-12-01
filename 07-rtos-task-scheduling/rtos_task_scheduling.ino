#define LED_PIN 2

// Task 1: Blink LED
void ledTask(void *parameter)
{
  pinMode(LED_PIN, OUTPUT);

  while (1)
  {
    digitalWrite(LED_PIN, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));

    digitalWrite(LED_PIN, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

// Task 2: Print message
void serialTask(void *parameter)
{
  while (1)
  {
    Serial.println("RTOS: Serial Task Running");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void setup()
{
  Serial.begin(9600);

  xTaskCreate(
    ledTask,
    "LED Task",
    2048,
    NULL,
    2,
    NULL
  );

  xTaskCreate(
    serialTask,
    "Serial Task",
    2048,
    NULL,
    1,
    NULL
  );
}

void loop()
{
  // Tasks are managed by FreeRTOS
}
