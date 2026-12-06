//Keypad driver: scans a 4x4 matrix keypad and returns the key that is pressed. */
#include<LPC21xx.h>
#include "config.h"
#include "delay.h"
#include "keypad.h"

//Map each row/column pos to its corresponding keypad character. */
char key[4][4]=
{
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};

//Configure keypad row pins as outputs &column as inputs;
//set rows to idle high
void Keypad_Init(void)
{
IODIR1|=ROW_MASK;
IODIR1&= ~(COL_MASK);
IOSET1=ROW_MASK;
}

/* Scan one row at a time, read the columns, debounce a detected key, 
and return its mapped character. */
char Keypad_GetKey(void)
{
int row,col;
unsigned int value;
for(row=0;row<4;row++)
{
IOSET1=ROW_MASK;
IOCLR1=(1<<(16+row));
delay_ms(2);
value=(IOPIN1&COL_MASK)>>20;
for(col=0;col<4;col++)
{
if((value&(1<<col))==0)
{
delay_ms(20);
if(((IOPIN1&COL_MASK)>>20&(1<<col))==0)
{
while(((IOPIN1&COL_MASK)>>20&(1<<col))==0);
return key[row][col];
}
}
}
}
return 0;
}
