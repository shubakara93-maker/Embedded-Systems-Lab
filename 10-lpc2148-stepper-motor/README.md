# Experiment 10: Stepper Motor Control Using LPC2148

## Aim
To interface and control a stepper motor using the LPC2148 microcontroller through register-level programming.

## Components Required
- LPC2148 development board
- Stepper motor
- Motor driver circuit
- Connecting wires
- Power supply

## Working Principle
A stepper motor rotates in discrete angular steps when electrical pulses are applied to its windings in a particular sequence.

In this experiment:
- LPC2148 GPIO pins are configured as outputs.
- A stepping sequence is generated through GPIO registers.
- The sequence controls the motor's direction.
- Delay loops control the stepping speed.
- Clockwise and anticlockwise rotation are demonstrated.

## Important Registers Used

| Register | Purpose |
|---|---|
| IODIR0 | Configures Port 0 pins as input or output |
| IODIR1 | Configures Port 1 pins as input or output |
| IOPIN1 | Reads or writes Port 1 pin values |
| IOSET0 | Sets selected Port 0 pins HIGH |
| IOCLR0 | Clears selected Port 0 pins LOW |

## Program Structure
The program follows these steps:

1. Include the LPC2148 header file.
2. Configure the required GPIO pins.
3. Initialize the I/O ports.
4. Generate the stepping sequence for clockwise rotation.
5. Generate the stepping sequence in reverse for anticlockwise rotation.
6. Introduce delays between steps to control motor speed.

## Code Reference
The original laboratory record contains a register-level C program using:

#include <LPC214x.h>

#define MOTOR_MASK (0x0F << 16)

// Full-step sequence
unsigned int stepSequence[4] = {
    0x09,
    0x0C,
    0x06,
    0x03
};

void delay(void)
{
    unsigned int i;

    for (i = 0; i < 50000; i++);
}

void rotateClockwise(void)
{
    int i;

    for (i = 0; i < 4; i++)
    {
        IOCLR1 = MOTOR_MASK;
        IOSET1 = (stepSequence[i] << 16);
        delay();
    }
}

void rotateAnticlockwise(void)
{
    int i;

    for (i = 3; i >= 0; i--)
    {
        IOCLR1 = MOTOR_MASK;
        IOSET1 = (stepSequence[i] << 16);
        delay();
    }
}

int main(void)
{
    // Configure P1.16 to P1.19 as output
    IODIR1 |= MOTOR_MASK;

    while (1)
    {
        // Clockwise rotation
        for (int j = 0; j < 200; j++)
        {
            rotateClockwise();
        }

        // Anticlockwise rotation
        for (int j = 0; j < 200; j++)
        {
            rotateAnticlockwise();
        }

        // Stop motor
        IOCLR1 = MOTOR_MASK;
    }
}

The source-code image in the supplied record is not sufficiently clear to reproduce every statement reliably. The exact program should be added after checking the original source or laboratory implementation rather than publishing an unverified transcription.

## Concepts Learned
- LPC2148 microcontroller architecture
- GPIO register configuration
- Register-level embedded C programming
- Stepper motor interfacing
- Clockwise and anticlockwise rotation
- Stepping sequence and delay control

## Result
Stepper motor control using LPC2148 GPIO registers was studied, including the generation of stepping sequences for clockwise and anticlockwise rotation.
