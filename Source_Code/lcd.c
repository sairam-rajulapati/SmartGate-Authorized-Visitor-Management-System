	#include<LPC21xx.h>       // Includes LPC2148 microcontroller register definitions

#include "config.h"       // Includes LCD pin configuration macros
#include "delay.h"        // Includes delay functions
#include "lcd.h"          // Includes LCD function declarations
#include "uart.h"         // Includes UART communication functions


// Sends a command instruction to the LCD
void LCD_Command(unsigned char cmd)
{
    IOCLR0=LCD_DATA|LCD_RS;          // Clears LCD data pins and RS pin to select command mode

    IOSET0=((unsigned int)cmd<<8);   // Places the command byte on LCD data pins P0.8-P0.15

    IOSET0=LCD_EN;                   // Generates HIGH pulse on Enable pin

    delay_ms(2);                     // Provides delay for LCD to process the command

    IOCLR0=LCD_EN;                   // Generates LOW pulse on Enable pin

    delay_ms(2);                     // Waits before sending the next command
}


// Sends a character or data byte to the LCD
void LCD_Data(unsigned char data)
{
    //UART0_TxChar(data);             // Optional: Sends the same character through UART

    IOCLR0=LCD_DATA;                 // Clears the LCD data pins before sending new data

    IOSET0=((unsigned int)data<<8);  // Places the character data on LCD data pins

    IOSET0=LCD_RS;                   // Sets RS HIGH to select data mode

    IOSET0=LCD_EN;                   // Generates HIGH pulse on Enable pin

    delay_ms(2);                     // Provides time for LCD to process the data

    IOCLR0=LCD_EN;                   // Generates LOW pulse on Enable pin

    delay_ms(2);                     // Waits before sending the next character
}


// Initializes the LCD module
void LCD_Init(void)
{
    IODIR0|=LCD_DATA|LCD_RS|LCD_EN;  // Configures LCD data, RS and EN pins as outputs

    delay_ms(20);                    // Waits for LCD power-on initialization

    LCD_Command(0x38);               // Configures LCD in 8-bit mode with 2 display lines

    LCD_Command(0x0C);               // Turns ON display and turns OFF cursor

    LCD_Command(0x06);               // Moves cursor automatically to the next position

    LCD_Command(0x01);               // Clears the LCD display

    delay_ms(5);                     // Waits for clear display operation to complete
}


// Displays a complete string on the LCD
void LCD_string(char *str)
{
    // Continues until the null character indicates the end of the string
    while(*str)
    {
        LCD_Data(*str);              // Displays the current character on LCD

        str++;                       // Moves the pointer to the next character
    }
}


// Clears the LCD display
void LCD_Clear(void)
{
    //UART0_TxString("\r\n");         // Optional: Sends a new line through UART

    LCD_Command(0x01);               // Sends clear display command

    delay_ms(500);                   // Waits for the LCD clearing operation
}


// Positions the LCD cursor at the specified row and column
void LCD_Goto(unsigned char row,unsigned char col)
{
    //UART0_TxString("\r\n");         // Optional: Sends a new line through UART

    if(row==0)
        LCD_Command(0x80+col);       // Selects the first row and specified column

    else
        LCD_Command(0xC0+col);       // Selects the second row and specified column
}

