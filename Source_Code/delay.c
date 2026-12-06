/* Delay utility: provides a simple software millisecond delay using nested loops. */
#include "delay.h"

/* Repeat an inner loop for each requested millisecond; the exact 
delay depends on CPU clock and compiler settings. */
void delay_ms(unsigned int ms)
{
unsigned int i,j;
for(i=0;i<ms;i++)
{
for(j=0;j<6000;j++);
}
}
