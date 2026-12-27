#include<LPC21xx.h>       // Includes LPC2148 microcontroller register definitions

#include "interrupt.h"    // Includes external interrupt function declarations


// Global flag used to indicate an administrator interrupt request
volatile int admin_request=0;


// Interrupt Service Routine (ISR) for External Interrupt 1
void EINT1_ISR(void)__irq
{
    admin_request=1;       // Sets the administrator request flag

    EXTINT=(1<<1);         // Clears the EINT1 interrupt flag

    VICVectAddr=0;         // Notifies the VIC that the interrupt service is completed
}


// Initializes External Interrupt 1
void EINT1_Init(void)
{
    // Configures P0.3 as the EINT1 external interrupt pin
    PINSEL0&=~(3<<6);      // Clears the function selection bits for P0.3

    PINSEL0|=(3<<6);       // Selects EINT1 function for P0.3

    EXTMODE|=(1<<1);       // Configures EINT1 as edge-sensitive interrupt

    EXTPOLAR&=~(1<<1);     // Configures EINT1 for falling-edge detection

    EXTINT=(1<<1);         // Clears any pending EINT1 interrupt flag

    VICIntSelect&=~(1<<15); // Configures EINT1 as an IRQ interrupt

    VICVectAddr0=(unsigned int )EINT1_ISR; // Assigns the ISR address to VIC vector slot 0

    VICVectCntl0=(1<<5)|15; // Enables vector slot 0 and selects interrupt source 15 (EINT1)

    VICIntEnable=(1<<15);  // Enables EINT1 interrupt in the VIC
}