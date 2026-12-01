#include <LPC214x.h>

volatile unsigned int interruptCount = 0;

void delay(void)
{
    unsigned int i;
    for (i = 0; i < 50000; i++);
}

// External Interrupt 0: Increment counter
void __irq EINT0_Handler(void)
{
    interruptCount++;

    EXTINT = 0x01;  // Clear EINT0 interrupt flag
    VICVectAddr = 0; // End of interrupt
}

// Initialize external interrupt
void initializeInterrupt(void)
{
    // Configure P0.1 as EINT0
    PINSEL0 |= (1 << 2);

    // Configure EINT0 for falling-edge triggering
    EXTMODE |= (1 << 0);
    EXTPOLAR &= ~(1 << 0);

    // Enable EINT0 interrupt in VIC
    VICIntSelect &= ~(1 << 14);
    VICIntEnable |= (1 << 14);

    // Configure VIC vector slot 0
    VICVectAddr0 = (unsigned long)EINT0_Handler;
    VICVectCntl0 = (1 << 5) | 14;

    VICIntEnable |= (1 << 14);
}

int main(void)
{
    initializeInterrupt();

    while (1)
    {
        // Main program continues running
        // Interrupt is handled separately
        delay();
    }
}
