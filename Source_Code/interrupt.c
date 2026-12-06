/* External interrupt driver: sets a flag when the admin interrupt input is activated. */
#include<LPC21xx.h>
#include "interrupt.h"

/*Shared flag between the interrupt routine and main program; 
volatile prevents stale compiler-cached reads. */
volatile int admin_request=0;

/* This interrupt service routine is executed when the admin button is pressed.
It sets the admin_request flag to 1 to request admin mode,
clears the external interrupt flag, and informs the VIC
that the interrupt service is completed. */
void EINT1_ISR(void)__irq
{
admin_request=1;
EXTINT=(1<<1);
VICVectAddr=0;
}

/* Configure the EINT1 pin, edge/level behavior, 
interrupt polarity, and VIC vector/enable settings. */
void EINT1_Init(void)
{
PINSEL0&=~(3<<6);
PINSEL0|=(3<<6);
EXTMODE|=(1<<1);
EXTPOLAR&=~(1<<1);
EXTINT=(1<<1);
VICIntSelect&=~(1<<15);
VICVectAddr0=(unsigned int )EINT1_ISR;
VICVectCntl0=(1<<5)|15;
VICIntEnable=(1<<15);
}
