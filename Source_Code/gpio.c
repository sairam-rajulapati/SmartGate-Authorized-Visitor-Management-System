#include<LPC21xx.h>       // Includes LPC2148 microcontroller register definitions

#include "config.h"       // Includes GPIO pin configuration macros
#include "gpio.h"         // Includes GPIO function declarations


// Initializes GPIO pins for switch operations
void GPIO_Init(void)
{
    IODIR0&=~(SW1|SW2);   // Configures SW1 and SW2 pins as input pins
}


// Checks whether the visitor entry switch is pressed
int EntryPressed(void)
{
    // Checks whether the SW1 pin is LOW
    if((IOPIN0&SW1)==0)
    {
        return 1;          // Returns 1 when the entry switch is pressed
    }

    return 0;              // Returns 0 when the entry switch is not pressed
}


// Checks whether the visitor exit switch is pressed
int ExitPressed(void)
{
    // Checks whether the SW2 pin is LOW
    if((IOPIN0&SW2)==0)
    {
        return 1;          // Returns 1 when the exit switch is pressed
    }

    return 0;              // Returns 0 when the exit switch is not pressed
}

