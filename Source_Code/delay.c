#include "delay.h"      // Include the delay function header file

// Function to generate a delay in milliseconds
void delay_ms(unsigned int ms)
{
    unsigned int i, j;  // Loop counters

    // Outer loop controls the delay duration in milliseconds
    for(i = 0; i < ms; i++)
    {
        // Inner loop generates a small time delay
        for(j = 0; j < 6000; j++);
    }
}

