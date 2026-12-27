#include<LPC21xx.h>       // Includes LPC2148 microcontroller register definitions
#include "rtc.h"          // Includes RTC structure and function declarations


// Initializes the Real Time Clock module
void RTC_Init(void)
{
    CCR=0X00;             // Disables the RTC and stops clock counting

    CCR=(1<<4);           // Resets the RTC clock divider

    //PREINT=456;         // Optional: Sets the integer part of the prescaler
    //PREFRAC=25024;      // Optional: Sets the fractional part of the prescaler

    CCR=(1<<4)|1;         // Resets the divider and enables RTC operation
}


// Reads the current date and time from RTC registers
void RTC_Read(RTC_TIME*t)
{
    t->sec=SEC;           // Reads seconds from RTC
    t->min=MIN;           // Reads minutes from RTC
    t->hour=HOUR;         // Reads hours from RTC
    t->day=DOM;           // Reads day of the month
    t->month=MONTH;       // Reads the current month
    t->year=YEAR;         // Reads the current year
    t->dow=DOW;           // Reads the day of the week
}


// Sets the date and time in RTC registers
void RTC_Set(RTC_TIME *t)
{
    CCR=(1<<4);           // Resets the RTC divider and disables counting

    SEC=t->sec;           // Sets seconds
    MIN=t->min;           // Sets minutes
    HOUR=t->hour;         // Sets hours
    DOM=t->day;           // Sets day of the month
    MONTH=t->month;       // Sets the month
    YEAR=t->year;         // Sets the year
    DOW=t->dow;           // Sets the day of the week

    CCR=(1<<4)|1;         // Resets the divider and enables RTC counting
}


// Validates the given date and time values
int RTC_Valid(RTC_TIME*t)
{
    // Checks whether seconds or minutes exceed their valid range
    if(t->sec>59||t->min>59)
        return 0;         // Returns 0 if invalid

    // Checks whether the hour is within 0-23
    if(t->hour>23)
        return 0;

    // Checks whether the month is within 1-12
    if(t->month<1||t->month>12)
        return 0;

    // Checks whether the day is within 1-31
    if(t->day<1||t->day>31)
        return 0;

    // Checks whether the year is within 2000-2099
    if(t->year<2000||t->year>2099)
        return 0;

    return 1;             // Returns 1 if all checked values are valid
}
