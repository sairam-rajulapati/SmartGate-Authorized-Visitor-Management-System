// Structure to store date and time information from the RTC
typedef struct
{
    unsigned int sec;    // Stores seconds (0–59)
    unsigned int min;    // Stores minutes (0–59)
    unsigned int hour;   // Stores hours (0–23)
    unsigned int day;    // Stores day of the month (1–31)
    unsigned int month;  // Stores month (1–12)
    unsigned int year;   // Stores the four-digit year
    unsigned int dow;    // Stores day of the week (0–6)
} RTC_TIME;

// Function declaration to initialize the Real-Time Clock
void RTC_Init(void);

// Function declaration to read date and time from the RTC
// RTC_TIME pointer receives the current RTC values
void RTC_Read(RTC_TIME *t);

// Function declaration to set date and time in the RTC
// RTC_TIME pointer provides the new date and time values
void RTC_Set(RTC_TIME *t);

// Function declaration to validate the date and time values
// Returns 1 if the values are valid, otherwise returns 0
int RTC_Valid(RTC_TIME *t);

