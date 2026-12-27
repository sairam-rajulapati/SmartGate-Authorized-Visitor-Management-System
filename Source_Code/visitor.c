#include<string.h>       // Provides string functions like strcmp() and strcpy()

#include "visitor.h"    // Includes visitor function declarations
#include "rtc.h"        // Includes RTC time-related functions
#include "lcd.h"        // Includes LCD display functions
#include "uart.h"       // Includes UART communication functions
#include "delay.h"      // Includes delay functions

#define MAX 10          // Defines the maximum number of visitors that can be stored

// Structure to store individual visitor information
typedef struct
{
    char id[4];         // Stores the visitor ID (maximum 3 characters + null character)
    int inside;         // Indicates whether the visitor is inside (1) or outside (0)
    RTC_TIME entry;     // Stores the visitor's entry time
}VISITOR;

// Creates an array to store records of maximum 10 visitors
VISITOR v[MAX];

// Global variable to maintain the current number of visitors inside
int occupancy=0;


// Initializes all visitor records
void Visitor_Init(void)
{
    int i;

    occupancy=0;        // Resets the current occupancy count

    for(i=0;i<MAX;i++)
    {
        v[i].id[0]='\0';    // Marks the visitor record as empty
        v[i].inside=0;      // Sets the visitor status to outside
    }
}


// Searches for a visitor using the given ID
int Find_Visitor(char *id)
{
    int i;

    for(i=0;i<MAX;i++)
    {
        // Compares the given ID with the stored visitor ID
        if(strcmp(v[i].id,id)==0)
            return i;       // Returns the array index if ID matches
    }

    return -1;              // Returns -1 if visitor ID is not found
}


// Checks whether the specified visitor is currently inside
int Is_Inside(char *id)
{
    int i=Find_Visitor(id); // Finds the visitor's record

    // Checks whether the visitor exists and is inside
    if(i>=0&&v[i].inside==1)
    {
        return 1;           // Returns 1 if visitor is inside
    }

    return 0;               // Returns 0 if visitor is outside or not found
}


// Returns the current number of visitors inside
int Get_Occupancy(void)
{
    return occupancy;
}


// Handles visitor entry
void Visitor_Entry(char *id)
{
    int i;
    RTC_TIME t;             // Variable to store the current RTC time

    i=Find_Visitor(id);     // Checks whether the visitor ID already exists

    if(i==-1)
    {
        // Searches for an empty record if the visitor is new
        for(i=0;i<MAX;i++)
        {
            if(v[i].id[0]=='\0')
                break;      // Stops when an empty record is found
        }
    }

    // Checks whether all visitor records are occupied
    if(i==MAX)
    {
        LCD_Clear();
        LCD_string("RECORD FULL");          // Displays error on LCD
        UART0_TxString("RECORD FULL\r\n");  // Sends error message through UART

        return;             // Exits the function
    }

    // Prevents the same visitor from entering again
    if(v[i].inside==1)
    {
        LCD_Clear();
        LCD_string("DUPLICATE ENTRY");
        UART0_TxString("DUPLICATE ENTRY\r\n");

        return;
    }

    strcpy(v[i].id,id);     // Stores the visitor ID in the record

    RTC_Read(&t);           // Reads the current time from RTC

    v[i].entry=t;           // Stores the visitor's entry time

    v[i].inside=1;          // Marks the visitor as inside

    occupancy++;            // Increments the current occupancy count

    LCD_Clear();
    LCD_string("ENTRY SUCCESS");    // Displays successful entry message

    UART0_TxString("\r\n");
    UART0_TxString("ENTRY ID =");   // Sends visitor ID label through UART
    UART0_TxString(id);             // Sends the visitor ID

    UART0_TxString("TIME=");        // Sends time label

    // Converts hour into two ASCII digits and transmits through UART
    UART0_TxChar('0'+t.hour/10);
    UART0_TxChar('0'+t.hour%10);

    UART0_TxChar(':');              // Sends colon separator

    // Converts minutes into two ASCII digits
    UART0_TxChar('0'+t.min/10);
    UART0_TxChar('0'+t.min%10);

    UART0_TxChar(':');              // Sends colon separator

    // Converts seconds into two ASCII digits
    UART0_TxChar('0'+t.sec/10);
    UART0_TxChar('0'+t.sec%10);

    UART0_TxString("\r\n");         // Moves to the next line
}


// Handles visitor exit
void Visitor_Exit(char *id)
{
    int i;
    RTC_TIME t;                     // Stores the current exit time

    long entry_sec,exit_sec,diff;   // Variables to calculate duration in seconds

    unsigned int dur_h,dur_m,dur_s; // Stores duration in hours, minutes and seconds

    LCD_Clear();

    i=Find_Visitor(id);             // Searches for the visitor record

    // Checks whether the visitor exists and is currently inside
    if(i==-1||v[i].inside==0)
    {
        LCD_Clear();
        LCD_string("INVALID EXIT"); // Displays invalid exit message

        return;
    }

    RTC_Read(&t);                   // Reads the current exit time from RTC

    v[i].inside=0;                  // Marks the visitor as outside

    // Decreases occupancy count after successful exit
    if(occupancy>0)
        occupancy--;

    // Converts entry time into total seconds
    entry_sec=(long)v[i].entry.hour*3600+
              (long)v[i].entry.min*60+
              v[i].entry.sec;

    // Converts exit time into total seconds
    exit_sec=(long)t.hour*3600+
             (long)t.min*60+
             t.sec;

    // Calculates the total time spent inside
    diff=exit_sec-entry_sec;

    // Handles duration calculation when exit occurs after midnight
    if(diff<0)
        diff+=86400;                // Adds 24 hours in seconds

    // Converts total duration seconds into hours
    dur_h=diff/3600;

    // Calculates remaining minutes
    dur_m=(diff%3600)/60;

    // Calculates remaining seconds
    dur_s=diff%60;

    LCD_Clear();

    LCD_string("EXIT SUCCESS");    // Displays successful exit message

    LCD_Goto(1,0);                 // Moves LCD cursor to second row, first column

    LCD_string("DUR: ");           // Displays duration label

    // Displays duration hours on LCD
    LCD_Data('0'+dur_h/10);
    LCD_Data('0'+dur_h%10);

    LCD_Data(':');

    // Displays duration minutes on LCD
    LCD_Data('0'+dur_m/10);
    LCD_Data('0'+dur_m%10);

    LCD_Data(':');

    // Displays duration seconds on LCD
    LCD_Data('0'+dur_s/10);
    LCD_Data('0'+dur_s%10);

    // Sends visitor exit information through UART
    UART0_TxString("EXIT ID =");
    UART0_TxString(id);

    UART0_TxString("TIME=");

    // Transmits exit hour
    UART0_TxChar('0'+t.hour/10);
    UART0_TxChar('0'+t.hour%10);

    UART0_TxChar(':');

    // Transmits exit minutes
    UART0_TxChar('0'+t.min/10);
    UART0_TxChar('0'+t.min%10);

    UART0_TxChar(':');

    // Transmits exit seconds
    UART0_TxChar('0'+t.sec/10);
    UART0_TxChar('0'+t.sec%10);

    UART0_TxString("\r\n");

    // Sends total visitor duration through UART
    UART0_TxString("DURATION=");

    // Transmits duration hours
    UART0_TxChar('0'+dur_h/10);
    UART0_TxChar('0'+dur_h%10);

    UART0_TxChar(':');

    // Transmits duration minutes
    UART0_TxChar('0'+dur_m/10);
    UART0_TxChar('0'+dur_m%10);

    UART0_TxChar(':');

    // Transmits duration seconds
    UART0_TxChar('0'+dur_s/10);
    UART0_TxChar('0'+dur_s%10);

    UART0_TxString("\r\n");

    delay_ms(3000);                // Waits for 3 seconds before continuing
}

