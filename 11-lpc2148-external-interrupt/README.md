# Experiment 11: External Interrupt Handling Using LPC2148

## Aim
To implement external interrupt handling using the LPC2148 microcontroller and demonstrate an up/down counter.

## Components Required
- LPC2148 development board
- External push buttons
- LEDs
- Connecting wires
- Power supply

## Working Principle
An external interrupt allows a microcontroller to respond immediately to an external event without continuously checking the input pin.

In this experiment:
- INT0 is configured to increase the counter.
- INT2 is configured to decrease the counter.
- The Vector Interrupt Controller (VIC) manages the interrupts.
- The Interrupt Service Routine (ISR) updates the counter.
- LEDs display the counter value.

## Interrupt Configuration

| Interrupt | Operation |
|---|---|
| INT0 | Increment counter |
| INT2 | Decrement counter |

## Important Registers Used

| Register | Purpose |
|---|---|
| PINSEL0 | Selects pin functions |
| EXTMODE | Selects edge or level triggering |
| EXTINT | Clears external interrupt flags |
| VICIntEnable | Enables interrupt sources |
| VICVectAddr | Stores the interrupt vector address |
| IOSET1 | Sets output pins HIGH |
| IOCLR1 | Clears output pins LOW |

## Program Structure

The program follows these steps:

1. Include the LPC2148 header file.
2. Configure GPIO pins.
3. Initialize external interrupts INT0 and INT2.
4. Configure the Vector Interrupt Controller.
5. Define the interrupt service routines.
6. Increment the counter when INT0 occurs.
7. Decrement the counter when INT2 occurs.
8. Display the counter value using LEDs.

## Code Reference

The original laboratory record contains register-level C code using:

#include <LPC214x.h>

volatile unsigned char Counter = 0;

// Function declarations
__irq void irq_INT0(void);
__irq void irq_INT2(void);

void InitializeInterrupt(void)
{
    // Configure P0.1 as EINT0
    // Configure P0.7 as EINT2
    PINSEL0 &= ~((3U << 2) | (3U << 14));
    PINSEL0 |=  (1U << 2) | (2U << 14);

    // Configure external interrupts as edge-sensitive
    EXTMODE |= (1U << 0) | (1U << 2);

    // Select falling-edge triggering
    EXTPOLAR &= ~((1U << 0) | (1U << 2));

    // Configure EINT0 and EINT2 in VIC
    VICIntSelect &= ~((1U << 14) | (1U << 16));

    VICVectAddr0 = (unsigned)irq_INT0;
    VICVectCntl0 = 0x20 | 14;

    VICVectAddr1 = (unsigned)irq_INT2;
    VICVectCntl1 = 0x20 | 16;

    // Enable EINT0 and EINT2
    VICIntEnable = (1U << 14) | (1U << 16);
}

// INT0: Increment counter
__irq void irq_INT0(void)
{
    Counter++;

    // Display counter on P1.16 to P1.23
    IOCLR1 = (0xFFU << 16);
    IOSET1 = ((unsigned int)Counter << 16);

    // Clear external interrupt flag
    EXTINT = (1U << 0);

    // End interrupt
    VICVectAddr = 0;
}

// INT2: Decrement counter
__irq void irq_INT2(void)
{
    Counter--;

    // Display counter on P1.16 to P1.23
    IOCLR1 = (0xFFU << 16);
    IOSET1 = ((unsigned int)Counter << 16);

    // Clear external interrupt flag
    EXTINT = (1U << 2);

    // End interrupt
    VICVectAddr = 0;
}

int main(void)
{
    // Configure P1.16 to P1.23 as outputs
    IODIR1 |= (0xFFU << 16);

    // Clear LED output initially
    IOCLR1 = (0xFFU << 16);

    // Initialize interrupts
    InitializeInterrupt();

    while (1)
    {
        // Main program waits for interrupts
    }
}


The source code is provided as a photograph in the lab record. Verify the exact register values and pin configuration against your original program before publishing a complete source-code transcription.

## Concepts Learned
- External interrupts
- Interrupt Service Routine (ISR)
- LPC2148 Vector Interrupt Controller
- Interrupt vector configuration
- GPIO register programming
- Up/down counter implementation

## Result
External interrupt handling using the LPC2148 was studied. INT0 and INT2 were used to demonstrate incrementing and decrementing a counter through interrupt service routines.
