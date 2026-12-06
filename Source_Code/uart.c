/* UART0 driver: configures serial communication and
provides character/string transmission. */
#include<LPC21xx.h>
#include "uart.h"

/* Select UART0 pins and configure baud rate,
8-bit data, one stop bit, and FIFO. */
void UART0_Init(void)
{
PINSEL0|=0x00000005;
U0LCR=0x83;
U0DLL=98;
U0DLM=0;
//U0FDR=0x10;
U0LCR=0x03;
U0FCR=0x07;
}

/* Wait until the transmit holding register is ready, 
then send one character. */
void UART0_TxChar(char ch)
{
while((U0LSR&0x20)==0);
U0THR=ch;
}

/* Send a complete null-terminated string by 
transmitting it one character at a time. */
void UART0_TxString(char *str)
{
while(*str)
{
UART0_TxChar(*str);
str++;
}
}
