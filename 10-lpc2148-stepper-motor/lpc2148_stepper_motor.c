#include <LPC214x.h>

#define STEPPER_MASK (0x0F << 16)

unsigned int stepSequence[4] =
{
    0x01,
    0x02,
    0x04,
    0x08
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
        IO1CLR = STEPPER_MASK;
        IO1SET = (stepSequence[i] << 16);
        delay();
    }
}

void rotateAnticlockwise(void)
{
    int i;

    for (i = 3; i >= 0; i--)
    {
        IO1CLR = STEPPER_MASK;
        IO1SET = (stepSequence[i] << 16);
        delay();
    }
}

int main(void)
{
    PINSEL2 = 0x00000000;
    IO1DIR |= STEPPER_MASK;

    while (1)
    {
        rotateClockwise();
        delay();

        rotateAnticlockwise();
        delay();
    }
}
