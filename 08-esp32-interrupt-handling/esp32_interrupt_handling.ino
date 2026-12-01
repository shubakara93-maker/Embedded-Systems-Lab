#define BUTTON_PIN 0

volatile int interruptCount = 0;
volatile bool buttonPressed = false;

// Interrupt Service Routine
void IRAM_ATTR handleInterrupt()
{
  interruptCount++;
  buttonPressed = true;
}

void setup()
{
  Serial.begin(9600);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  attachInterrupt(
    digitalPinToInterrupt(BUTTON_PIN),
    handleInterrupt,
    FALLING
  );

  Serial.println("ESP32 Interrupt Started");
}

void loop()
{
  if (buttonPressed)
  {
    noInterrupts();
    int count = interruptCount;
    buttonPressed = false;
    interrupts();

    Serial.print("Interrupt Count: ");
    Serial.println(count);
  }
}
