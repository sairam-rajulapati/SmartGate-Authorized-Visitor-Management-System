#include <LPC21xx.h>

//Define LCD data pins connected to P0.8 to P0.15 
#define LCD_DATA 0X0000FF00

//Define LCD Register Select pin as P0.16 
#define LCD_RS (1<<16)

// Define LCD Enable pin as P0.17 
#define LCD_EN (1<<17)

//Define SW1 entry switch pin as P0.18 
#define SW1 (1<<18)

// Define SW2 exit switch pin as P0.19 
#define SW2 (1<<19)

//Define keypad row pins as P1.16 to P1.19
#define ROW_MASK (0x0F<<16)

//Define keypad column pins as P1.20 to P1.23
#define COL_MASK (0x0F<<20)

//Define the maximum number of visitors allowed inside the gate
#define MAX_VISITORS 10
