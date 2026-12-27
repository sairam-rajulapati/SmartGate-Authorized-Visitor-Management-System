#include "admin.h"       // Include administrator function declarations
#include "keypad.h"      // Include keypad functions
#include "lcd.h"         // Include LCD functions
#include "database.h"    // Include password verification function
#include "rtc.h"         // Include RTC functions
#include "visitor.h"     // Include visitor management functions
#include "delay.h"       // Include delay function
#include "uart.h"        // Include UART communication functions
#include "interrupt.h"   // Include external interrupt flag

// Function to read a fixed number of digits from the keypad
// masked = 1 displays '*' instead of the entered digits
// masked = 0 displays the actual entered digits
// Returns 1 on successful input and 0 when cancelled
static int Read_Number(char *buf, int len, int masked)
{
    int i = 0;
    char ch;

    while(1)
    {
        // Read a key from the keypad
        ch = Keypad_GetKey();

        // Continue waiting if no key is pressed
        if(ch == 0)
            continue;

        // Cancel the current input when D is pressed
        if(ch == 'D')
            return 0;

        // Handle backspace when * is pressed
        if(ch == '*' && i > 0)
        {
            i--;

            // Move LCD cursor to the previous character position
            LCD_Goto(1, i);

            // Clear the previous character
            LCD_Data(' ');

            // Move cursor back to the cleared position
            LCD_Goto(1, i);

            continue;
        }

        // Accept numeric digits until the required length is reached
        if(ch >= '0' && ch <= '9' && i < len)
        {
            buf[i++] = ch;

            // Display '*' for password input
            if(masked)
                LCD_Data('*');
            else
                LCD_Data(ch);
        }

        // Finish input when # is pressed after entering the required digits
        if(ch == '#' && i == len)
        {
            buf[i] = '\0';    // Add null terminator to form a string
            return 1;
        }
    }
}

// Function to convert a numeric string into an unsigned integer
static unsigned int Convert(char *s)
{
    unsigned int n = 0;

    // Process each digit until the null terminator is reached
    while(*s)
    {
        // Convert ASCII digit into its numeric value
        n = n * 10 + (*s - '0');

        s++;    // Move to the next character
    }

    return n;
}

// Function to calculate the day of the week
// Returns 0 for Sunday, 1 for Monday, and so on
static unsigned int Calculate_DOW(unsigned int d, unsigned int m, unsigned int y)
{
    // Lookup table used in the day-of-week calculation
    static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};

    // Adjust the year for January and February
    if (m < 3)
        y -= 1;

    // Calculate and return the day of the week
    return (y + y/4 - y/100 + y/400 + t[m-1] + d) % 7;
}

// Function to transmit the date through UART in DD/MM/YYYY format
static void UART_PrintDate(RTC_TIME *t)
{
    // Transmit day
    UART0_TxChar('0' + t->day / 10);
    UART0_TxChar('0' + t->day % 10);
    UART0_TxChar('/');

    // Transmit month
    UART0_TxChar('0' + t->month / 10);
    UART0_TxChar('0' + t->month % 10);
    UART0_TxChar('/');

    // Transmit four-digit year
    UART0_TxChar('0' + (t->year / 1000) % 10);
    UART0_TxChar('0' + (t->year / 100) % 10);
    UART0_TxChar('0' + (t->year / 10) % 10);
    UART0_TxChar('0' + t->year % 10);
}

// Function to transmit the time through UART in HH:MM:SS format
static void UART_PrintTime(RTC_TIME *t)
{
    // Transmit hours
    UART0_TxChar('0' + t->hour / 10);
    UART0_TxChar('0' + t->hour % 10);
    UART0_TxChar(':');

    // Transmit minutes
    UART0_TxChar('0' + t->min / 10);
    UART0_TxChar('0' + t->min % 10);
    UART0_TxChar(':');

    // Transmit seconds
    UART0_TxChar('0' + t->sec / 10);
    UART0_TxChar('0' + t->sec % 10);
}

// Main administrator menu function
void Admin_Menu(void)
{
    char pass[5];        // Stores the four-digit administrator password
    char data[9];        // Stores date or time input
    char ch;             // Stores the selected menu option
    int attempts = 0;    // Counts incorrect password attempts

    RTC_TIME t, old_t;   // Structures for new and previous RTC values

    // Clear LCD and request administrator password
    LCD_Clear();
    LCD_string("ENTER PASSWORD");

    UART0_TxString("ADMIN: ENTER PASSWORD\r\n");

    LCD_Goto(1, 0);

    // Allow a maximum of three password attempts
    while(attempts < 3)
    {
        // Read the four-digit password with masked display
        if(!Read_Number(pass, 4, 1))
        {
            admin_request = 0;  // Clear administrator request flag
            return;             // Exit if input is cancelled
        }

        // Verify the entered password
        if(Check_Password(pass))
            break;

        // Increment the incorrect password attempt counter
        attempts++;

        // Display incorrect password message
        LCD_Clear();
        LCD_string("WRONG PASSWORD");

        UART0_TxString("WRONG PASSWORD\r\n");

        delay_ms(1000);

        // Ask for the password again
        LCD_Clear();
        LCD_string("ENTER PASSWORD");
        LCD_Goto(1, 0);
    }

    // Lock administrator access after three incorrect attempts
    if(attempts == 3)
    {
        int sec;

        LCD_Clear();
        LCD_string("ACCESS LOCKED");

        UART0_TxString("ADMIN LOCKOUT\r\n");

        // Display a 30-second lockout countdown
        for(sec = 30; sec > 0; sec--)
        {
            LCD_Goto(1, 0);
            LCD_string("WAIT: ");

            // Display the remaining seconds
            LCD_Data('0' + sec / 10);
            LCD_Data('0' + sec % 10);

            LCD_string("s ");

            delay_ms(1000);
        }

        UART0_TxString("TIME IS OVER\r\n");

        admin_request = 0;  // Clear administrator request
        return;
    }

    // Display successful authentication message
    UART0_TxString("ADMIN AUTH SUCCESS\r\n");

    // Continue displaying the administrator menu
    while(1)
    {
        // Display available administrator options
        LCD_Clear();
        LCD_string("1=DATE 2=TIME");

        LCD_Goto(1, 0);
        LCD_string("D=EXIT");

        UART0_TxString("ADMIN MENU: 1=DATE 2=TIME D=EXIT\r\n");

        // Wait until a valid keypad key is pressed
        do {
            ch = Keypad_GetKey();
        } while(ch == 0);

        // Exit the administrator menu when D is pressed
        if(ch == 'D')
            break;

        // Update RTC date when option 1 is selected
        if(ch == '1')
        {
            LCD_Clear();
            LCD_string("DDMMYYYY");

            LCD_Goto(1, 0);

            // Read eight digits in DDMMYYYY format
            if(!Read_Number(data, 8, 0))
                continue;

            // Store the current RTC values before updating
            RTC_Read(&old_t);

            // Copy existing RTC structure
            t = old_t;

            // Extract year from the input string
            t.year = Convert(data + 4);

            // Terminate the year portion
            data[4] = '\0';

            // Extract month
            t.month = Convert(data + 2);

            // Terminate the month portion
            data[2] = '\0';

            // Extract day
            t.day = Convert(data);

            // Validate the entered date before updating RTC
            if(RTC_Valid(&t))
            {
                // Calculate the day of the week
                t.dow = Calculate_DOW(t.day, t.month, t.year);

                // Update RTC with the new date
                RTC_Set(&t);

                LCD_Clear();
                LCD_string("DATE UPDATED");

                // Transmit previous date through UART
                UART0_TxString("OLD DATE: ");
                UART_PrintDate(&old_t);

                // Transmit updated date through UART
                UART0_TxString("\r\nNEW DATE: ");
                UART_PrintDate(&t);

                UART0_TxString(" - DATE UPDATED\r\n");
            }
            else
            {
                // Display an error for an invalid date
                LCD_Clear();
                LCD_string("INVALID DATE");

                UART0_TxString("INVALID DATE\r\n");
            }

            delay_ms(1500);
        }

        // Update RTC time when option 2 is selected
        if(ch == '2')
        {
            LCD_Clear();
            LCD_string("HHMMSS");

            LCD_Goto(1, 0);

            // Read six digits in HHMMSS format
            if(!Read_Number(data, 6, 0))
                continue;

            // Store the current RTC values before updating
            RTC_Read(&old_t);

            // Copy existing RTC structure
            t = old_t;

            // Extract seconds
            t.sec = Convert(data + 4);

            // Terminate the seconds portion
            data[4] = '\0';

            // Extract minutes
            t.min = Convert(data + 2);

            // Terminate the minutes portion
            data[2] = '\0';

            // Extract hours
            t.hour = Convert(data);

            // Validate the entered time
            if(RTC_Valid(&t))
            {
                // Update RTC with the new time
                RTC_Set(&t);

                LCD_Clear();
                LCD_string("TIME UPDATED");

                // Transmit previous time through UART
                UART0_TxString("OLD TIME: ");
                UART_PrintTime(&old_t);

                // Transmit updated time through UART
                UART0_TxString("\r\nNEW TIME: ");
                UART_PrintTime(&t);

                UART0_TxString(" - TIME UPDATED\r\n");
            }
            else
            {
                // Display an error for an invalid time
                LCD_Clear();
                LCD_string("INVALID TIME");

                UART0_TxString("INVALID TIME\r\n");
            }

            delay_ms(1500);
        }
    }

    // Clear administrator request flag after exiting the menu
    admin_request = 0;

    // Transmit administrator session closure message
    UART0_TxString("ADMIN SESSION CLOSED\r\n");
}

