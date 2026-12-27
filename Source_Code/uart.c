#include<LPC21xx.h>       // Includes LPC2148 microcontroller register definitions
#include "uart.h"         // Includes UART function declarations

// Initializes UART0 communication
void UART0_Init(void)
{
    PINSEL0|=0x00000005;  // Configures P0.0 as TXD0 and P0.1 as RXD0

    U0LCR=0x83;           // Enables DLAB to configure baud rate and selects 8-bit data

    U0DLL=98;             // Loads the lower byte of the baud rate divisor
    U0DLM=0;              // Loads the upper byte of the baud rate divisor

    //U0FDR=0x10;          // Optional fractional divider configuration (currently disabled)

    U0LCR=0x03;           // Disables DLAB and selects 8-bit data, 1 stop bit and no parity

    U0FCR=0x07;           // Enables UART FIFO and resets both RX and TX FIFOs
}


// Transmits a single character through UART0
void UART0_TxChar(char ch)
{
    // Waits until the Transmitter Holding Register is empty
    while((U0LSR&0x20)==0);

    U0THR=ch;             // Loads the character into the UART Transmitter Holding Register
}


// Transmits a complete string through UART0
void UART0_TxString(char *str)
{
    // Continues until the null character indicates the end of the string
    while(*str)
    {
        UART0_TxChar(*str);  // Transmits the current character

        str++;               // Moves the pointer to the next character
    }
}
