#include <LPC21xx.h>       // Include LPC2148 register definitions

// LCD pin configuration
#define LCD_DATA 0X0000FF00    // LCD data pins connected to P0.8–P0.15
#define LCD_RS (1<<16)         // LCD Register Select pin connected to P0.16
#define LCD_EN (1<<17)         // LCD Enable pin connected to P0.17

// Switch pin configuration
#define SW1 (1<<18)            // Entry switch connected to P0.18
#define SW2 (1<<19)            // Exit switch connected to P0.19

// Matrix keypad pin configuration
#define ROW_MASK (0x0F<<16)    // Keypad row pins connected to P1.16–P1.19
#define COL_MASK (0x0F<<20)    // Keypad column pins connected to P1.20–P1.23

// Maximum number of visitor records supported by the system
#define MAX_VISITORS 10
