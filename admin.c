/* Admin module: handles password-protected access to date/time configuration. */
#include "admin.h"
#include "keypad.h"
#include "lcd.h"
#include "database.h"
#include "rtc.h"
#include "visitor.h"
#include "delay.h"
#include "uart.h"
#include "interrupt.h"

/* Read a fixed number of keypad digits; optionally 
mask them, # confirms, and D or * cancels. */
static int Read_Number(char *buf,int len,int masked)
{
int i=0;
char ch;
while(1)
{
ch=Keypad_GetKey();
if(ch==0)
continue;
if(ch=='D'||ch=='*')
return 0;
if(ch>='0'&&ch<='9'&&i<len)
{
buf[i++]=ch;
if(masked)
LCD_Data('*');
else
LCD_Data(ch);
}
if(ch=='#'&&i==len)
{
buf[i]='\0';
return 1;
}
}
}

/* Convert a null-terminated decimal digit string into an unsigned integer. */
static unsigned int Convert(char *s)
{
unsigned int n=0;
while(*s)
{
n=n*10+(*s-'0');
s++;
}
return n;
}

/* Admin workflow: verify password, lock out after three
failed attempts, then allow date/time updates. */
void Admin_Menu(void)
{
char pass[5];
char data[9];
char ch;
int attempts=0;
RTC_TIME t;
LCD_Clear();
LCD_string("ENTER PASSWORD");
LCD_Goto(1,0);
while(attempts<3)
{
if(!Read_Number(pass,4,1))
{
admin_request=0;
return;
}
if(Check_Password(pass))
break;
attempts++;
LCD_Clear();
LCD_string("WRONG PASSWORD");
delay_ms(1000);
LCD_Clear();
LCD_string("ENTER PASSWORD");
LCD_Goto(1,0);
}

/* After three incorrect password attempts, 
display lockout and pause before leaving admin mode. */
if(attempts==3)
{
LCD_Clear();
LCD_string("ACCESS LOCKED");
UART0_TxString("ADMIN LOCKOUT\r\n");
delay_ms(30000);
admin_request=0;
return;
}
UART0_TxString("ADMIN AUTH SUCCESS\r\n");
while(1)
{
LCD_Clear();
LCD_string("1=DATE 2=TIME");
LCD_Goto(1,0);
LCD_string("D=EXIT");
do{
ch=Keypad_GetKey();
}while(ch==0);
if(ch=='D')
break;

/* Date setting: read DDMMYYYY, split it into 
day/month/year, validate, and update the RTC. */
if(ch=='1')
{
LCD_Clear();
LCD_string("DD/MM/YYYY");
LCD_Goto(1,0);
if(!Read_Number(data,8,0))
continue;
RTC_Read(&t);
t.year=Convert(data+4);
data[4]='\0';
t.month=Convert(data+2);
data[2]='\0';
t.day=Convert(data);
if(RTC_Valid(&t))
{
RTC_Set(&t);
LCD_Clear();
LCD_string("DATA UPDATED");
UART0_TxString("RTC DATE UPDATED\r\n");
}
else
{
LCD_Clear();
LCD_string("INVALID DATE");
}
delay_ms(1500);
}

/* Time setting: read HHMMSS, split it into 
hour/minute/second, validate, and update the RTC. */
if(ch=='2')
{
LCD_Clear();
LCD_string("HH/MM/SS");
LCD_Goto(1,0);
if(!Read_Number(data,6,0))
continue;
RTC_Read(&t);
t.sec=Convert(data+4);
data[4]='\0';
t.min=Convert(data+2);
data[2]='\0';
t.hour=Convert(data);
if(RTC_Valid(&t))
{
RTC_Set(&t);
LCD_Clear();
LCD_string("TIME UPDATED");
UART0_TxString("RTC TIME UPDATED\r\n");
}
else
{
LCD_Clear();
LCD_string("INVALID TIME");
} 
delay_ms(1500);
}
}
admin_request=0;
UART0_TxString("ADMIN SESSION CLOSED\r\n");
}


