#include<LPC21xx.h>       // Includes LPC2148 microcontroller register definitions

#include "config.h"       // Includes keypad row and column pin configurations
#include "delay.h"        // Includes delay functions
#include "keypad.h"       // Includes keypad function declarations


// Defines the characters assigned to each keypad button
char key[4][4]=
{
    {'1','2','3','A'},    // First row of keypad
    {'4','5','6','B'},    // Second row of keypad
    {'7','8','9','C'},    // Third row of keypad
    {'*','0','#','D'}     // Fourth row of keypad
};


// Initializes the 4×4 matrix keypad
void Keypad_Init(void)
{
    IODIR1|=ROW_MASK;          // Configures keypad row pins as output pins

    IODIR1&= ~(COL_MASK);      // Configures keypad column pins as input pins

    IOSET1=ROW_MASK;           // Sets all row pins HIGH initially
}


// Scans the keypad and returns the pressed key
char Keypad_GetKey(void)
{
    int row,col;               // Variables used to scan keypad rows and columns

    unsigned int value;        // Stores the current column input values

    // Scans all four keypad rows one by one
    for(row=0;row<4;row++)
    {
        IOSET1=ROW_MASK;       // Sets all rows HIGH before scanning the next row

        IOCLR1=(1<<(16+row));  // Makes the selected row LOW

        delay_ms(2);           // Provides settling time for the keypad signals

        // Reads the column pin values and shifts them to the lower four bits
        value=(IOPIN1&COL_MASK)>>20;

        // Checks each column of the selected row
        for(col=0;col<4;col++)
        {
            // Checks whether the selected column is LOW
            if((value&(1<<col))==0)
            {
                delay_ms(20);  // Provides debounce delay to avoid false key detection

                // Checks again to confirm that the key is actually pressed
                if(((IOPIN1&COL_MASK)>>20&(1<<col))==0)
                {
                    // Waits until the pressed key is released
                    while(((IOPIN1&COL_MASK)>>20&(1<<col))==0);

                    return key[row][col];  // Returns the corresponding keypad character
                }
            }
        }
    }

    return 0;                  // Returns 0 when no key is detected
}



