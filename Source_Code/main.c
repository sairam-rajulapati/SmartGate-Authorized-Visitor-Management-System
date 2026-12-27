	#include<LPC21xx.h>       // Includes LPC2148 microcontroller register definitions

#include "delay.h"        // Includes delay functions
#include "lcd.h"          // Includes LCD display functions
#include "keypad.h"       // Includes keypad functions
#include "gpio.h"         // Includes GPIO functions
#include "rtc.h"          // Includes RTC date and time functions
#include "uart.h"         // Includes UART communication functions
#include "database.h"     // Includes visitor ID database functions
#include "visitor.h"      // Includes visitor entry and exit functions
#include "interrupt.h"    // Includes external interrupt functions
#include "admin.h"        // Includes administrator menu functions


// Stores the names of the seven days of the week
const char *days[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};


// Reads the visitor ID entered through the keypad
int Get_Visitor_ID(char *id)
{
    int i = 0;             // Maintains the current visitor ID position
    char ch;               // Stores the key pressed by the user

    LCD_Goto(1, 0);        // Moves the LCD cursor to the second row

    while(1)
    {
        // Checks whether an administrator interrupt request has occurred
        if(admin_request)
            return 0;      // Returns 0 to exit visitor ID entry

        ch = Keypad_GetKey();  // Reads the key pressed on the keypad

        // Accepts only numeric characters and limits the ID to 3 digits
        if(ch >= '0' && ch <= '9' && i < 3)
        {
            id[i] = ch;        // Stores the entered digit in the ID array

            LCD_Data(ch);      // Displays the entered digit on LCD

            i++;               // Moves to the next ID position
        }

        // Handles the backspace operation using the '*' key
        else if(ch == '*' && i > 0)
        {
            i--;               // Moves back to the previous ID position

            LCD_Goto(1, i);    // Moves the cursor to the previous position

            LCD_Data(' ');     // Clears the previously entered digit

            LCD_Goto(1, i);    // Places the cursor at the cleared position
        }

        // Accepts the visitor ID when '#' is pressed after entering 3 digits
        else if(ch == '#' && i == 3)
        {
            id[3] = '\0';      // Adds null character to terminate the ID string

            return 1;          // Returns 1 indicating successful ID entry
        }
    }
}


// Main function - Execution starts from here
int main(void)
{
    char id[4];                // Stores a 3-digit visitor ID and null character

    int mode = 0;              // 0 = Idle, 1 = Entry mode, 2 = Exit mode

    unsigned int last_sec = 99; // Stores the previously displayed RTC second

    int sec_count = 0;         // Counts the number of RTC second updates

    int toggle_row1 = 0;       // Controls alternate information on LCD second row

    RTC_TIME t;                // Structure variable to store RTC date and time


    // Initializes all hardware and software modules
    LCD_Init();                // Initializes LCD
    UART0_Init();              // Initializes UART0 communication
    GPIO_Init();               // Initializes GPIO pins
    Keypad_Init();             // Initializes keypad
    RTC_Init();                // Initializes Real Time Clock
    Visitor_Init();            // Initializes visitor records
    EINT1_Init();               // Initializes external interrupt 1


    // Displays system startup message
    LCD_Clear();

    LCD_string("SMARTGATE READY");

    UART0_TxString("SMARTGATE READY\r\n");

    delay_ms(1000);            // Waits for 1 second

    LCD_Clear();


    // Infinite loop - Continuously monitors the Smart Gate system
    while(1)
    {

        // Checks whether an administrator interrupt request has occurred
        if(admin_request == 1)
        {
            admin_request = 0;  // Clears the administrator request flag

            Admin_Menu();       // Opens the administrator menu

            LCD_Clear();

            last_sec = 99;      // Resets the previous second value

            sec_count = 0;      // Resets the LCD information counter

            toggle_row1 = 0;    // Resets the second-row display mode
        }


        RTC_Read(&t);           // Reads the current date and time from RTC


        // Updates the LCD only when the RTC seconds value changes
        if(t.sec != last_sec)
        {
            last_sec = t.sec;   // Updates the previously displayed second

            LCD_Goto(0, 0);     // Moves the cursor to the first row


            // Displays current time in HH:MM:SS format
            LCD_Data('0' + t.hour / 10);
            LCD_Data('0' + t.hour % 10);

            LCD_Data(':');

            LCD_Data('0' + t.min / 10);
            LCD_Data('0' + t.min % 10);

            LCD_Data(':');

            LCD_Data('0' + t.sec / 10);
            LCD_Data('0' + t.sec % 10);

            LCD_string(" ");


            // Displays the current day of the week
            if(t.dow < 7)
                LCD_string((char *)days[t.dow]);
            else
                LCD_string("SUN");


            LCD_Goto(1, 0);     // Moves the cursor to the second row


            // Displays date and visitor occupancy information
            if(toggle_row1 == 0)
            {
                // Displays date in DD/MM/YYYY format
                LCD_Data('0' + t.day / 10);
                LCD_Data('0' + t.day % 10);

                LCD_Data('/');

                LCD_Data('0' + t.month / 10);
                LCD_Data('0' + t.month % 10);

                LCD_Data('/');

                // Displays the year as four digits
                LCD_Data('0' + (t.year / 1000) % 10);
                LCD_Data('0' + (t.year / 100) % 10);
                LCD_Data('0' + (t.year / 10) % 10);
                LCD_Data('0' + t.year % 10);

                LCD_string(" V:");  // Displays visitor occupancy label

                // Displays the current visitor count
                LCD_Data('0' + Get_Occupancy() / 10);
                LCD_Data('0' + Get_Occupancy() % 10);
            }


            // Displays switch operation instructions
            else
            {
                LCD_string("SW1:IN  SW2:OUT");

                //UART0_TxString("SW1:IN  SW2:OUT\r\n");
            }


            // Counts each RTC second update
            sec_count++;

            // Changes the second-row information after 3 updates
            if(sec_count >= 3)
            {
                sec_count = 0;          // Resets the counter

                toggle_row1 = !toggle_row1; // Toggles the display mode
            }
        }


        mode = 0;               // Resets the visitor operation mode


        // Checks whether the visitor entry switch is pressed
        if(EntryPressed())
        {
            delay_ms(30);       // Provides debounce delay

            while(EntryPressed()); // Waits until the entry switch is released

            mode = 1;           // Selects visitor entry mode

            LCD_Clear();

            LCD_string("ENTER VISITOR ID");

            // Sends entry instruction to the serial terminal
            UART0_TxString("SW1:ENTER VISITOR ID\r\n");
        }


        // Checks whether the visitor exit switch is pressed
        else if(ExitPressed())
        {
            delay_ms(30);       // Provides debounce delay

            while(ExitPressed()); // Waits until the exit switch is released

            mode = 2;           // Selects visitor exit mode

            LCD_Clear();

            LCD_string("SW2:ENTER EXIT ID");

            // Sends exit instruction to the serial terminal
            UART0_TxString("SW2:EXIT ID\r\n");
        }


        // Executes visitor operations when entry or exit mode is selected
        if(mode != 0)
        {
            // Reads the visitor ID from the keypad
            if(!Get_Visitor_ID(id))
            {
                LCD_Clear();

                last_sec = 99;      // Resets the previous second value

                sec_count = 0;      // Resets the display counter

                toggle_row1 = 0;    // Resets the display mode

                continue;           // Restarts the main loop
            }


            // Checks whether the entered visitor ID exists in the database
            if(Check_ID(id) == 0)
            {
                LCD_Clear();

                LCD_string("INVALID ID");   // Displays invalid ID message

                LCD_Goto(1, 0);

                LCD_string("ACCESS DENIED"); // Displays access denied message

                // Sends unauthorized visitor information through UART
                UART0_TxString("UNAUTHORIZED ID=");

                UART0_TxString(id);

                UART0_TxString("\r\n");
            }


            // Executes the requested visitor operation for a valid ID
            else
            {
                // Handles visitor entry operation
                if(mode == 1)
                    Visitor_Entry(id);

                // Handles visitor exit operation
                else if(mode == 2)
                    Visitor_Exit(id);
            }


            delay_ms(1500);     // Waits for 1.5 seconds to display the result

            LCD_Clear();

            last_sec = 99;      // Resets the previous second value

            sec_count = 0;      // Resets the display counter

            toggle_row1 = 0;    // Resets the display mode
        }

    }
}

