/* This visitor module manages visitor records 
like entry & exit status and current occupancy*/
#include<string.h>
#include "visitor.h"
#include "rtc.h"
#include "lcd.h"
#include "uart.h"

//maximum visitor records stored.
#define MAX 11

//stores visitor id,and whether visitor is inside and entry time.
typedef struct
{
char id[4];
int inside;
RTC_TIME entry;
}VISITOR;
VISITOR v[MAX];
int occupancy=0;

//initialise all records as empty &reset the cuurent occupancy count
void Visitor_Init(void)
{
int i;
occupancy=0;
for(i=0;i<MAX;i++)
{
v[i].id[0]='\0';
v[i].inside=0;
}
}

//Search the matching ID if found return its array index,otherwise -1. 
int Find_Visitor(char *id)
{
int i;
for(i=0;i<MAX;i++)
{
if(strcmp(v[i].id,id)==0)
return i;
}
return -1;
}

//Check the given visitor ID currently has an active inside status.
int Is_Inside(char *id)
{
int i=Find_Visitor(id);
if(i>=0&&v[i].inside==1)
{
return 1;
}
return 0;
}

//Return the number of visitors currently inside. 
int Get_Occupancy(void)
{
return occupancy;
}

/*Process a visitor entry like find/create a record,
reject if full or duplicate records, 
if valid save entry time, and update occupancy. */
void Visitor_Entry(char *id)
{
int i;
RTC_TIME t;
i=Find_Visitor(id);
if(i==-1)
{
for(i=0;i<MAX;i++)
{
if(v[i].id[0]=='\0')
break;
}
}
if(i==MAX)
{
LCD_Clear();
LCD_string("RECORD FULL");
return;
}
if(v[i].inside==1)
{
LCD_Clear();
LCD_string("DUPLICATE ENTRY");
return;
}
strcpy(v[i].id,id);
RTC_Read(&t);
v[i].entry=t;
v[i].inside=1;
occupancy++;
LCD_Clear();																		
LCD_string("ENTRY SUCCESS");
UART0_TxString("ENTRY ID =");
UART0_TxString(id);
UART0_TxString("\r\n");
}


/* Process a visitor exit: validate the active record,
calculate the visit duration, and update occupancy and output. */
void Visitor_Exit(char *id)
{
int i;
RTC_TIME t;
long entry_sec,exit_sec,diff;
unsigned int dur_h,dur_m,dur_s;
LCD_Clear();
i=Find_Visitor(id);
if(i==-1||v[i].inside==0)
{
LCD_Clear();
LCD_string("INVALID EXIT");
return;
}
RTC_Read(&t);
v[i].inside=0;
if(occupancy>0)
	occupancy--;
entry_sec=(long)v[i].entry.hour*3600+(long)v[i].entry.min*60+v[i].entry.sec;
exit_sec=(long)t.hour*3600+(long)t.min*60+t.sec;
diff=exit_sec-entry_sec;
if(diff<0)
 	diff+=86400;
dur_h=diff/3600;
dur_m=(diff%3600)/60;
dur_s=diff%60;
LCD_Clear();
LCD_string("EXIT SUCCESS");
LCD_Goto(1,0);
LCD_string("DUR:   ");
LCD_Data('0'+dur_h/10);
LCD_Data('0'+dur_h%10);
LCD_Data(':');
LCD_Data('0'+dur_m/10);
LCD_Data('0'+dur_m%10);
LCD_Data(':');
LCD_Data('0'+dur_s/10);
LCD_Data('0'+dur_s%10);
UART0_TxString("EXIT ID =");
UART0_TxString(id);
UART0_TxString("\r\n");
}
