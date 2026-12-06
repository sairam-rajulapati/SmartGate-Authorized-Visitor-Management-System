//GPIO driver: configures and reads the physical entry and exit push buttons
#include<LPC21xx.h>
#include "config.h"
#include "gpio.h"

//Configure the entry and exit switch pins as inputs
void GPIO_Init(void)
{
IODIR0&=~(SW1|SW2);
}

//Return 1 when active-low entry switch is pressed; otherwise return 0. 
int EntryPressed(void)
{
if((IOPIN0&SW1)==0)
{
return 1;
}			
return 0;
}

//Return 1 when active-low exit switch is pressed; otherwise return 0
int ExitPressed(void)
{
if((IOPIN0&SW2)==0)
{
return 1;
}
return 0;
}
