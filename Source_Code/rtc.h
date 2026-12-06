typedef struct
{
unsigned int sec;
unsigned int min;
unsigned int hour;
unsigned int day;
unsigned int month;
unsigned int year;
}RTC_TIME;
void RTC_Init(void);
void RTC_Read(RTC_TIME *t);
void RTC_Set(RTC_TIME *t);
int RTC_Valid(RTC_TIME *t);
