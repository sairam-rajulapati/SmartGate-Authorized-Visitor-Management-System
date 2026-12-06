void LCD_Init(void);
void LCD_Command(unsigned char cmd);
void LCD_Data(unsigned char data);
void LCD_string(char *str);
void shiftlcd(void);
void LCD_Clear(void);
void LCD_Goto(unsigned char row,unsigned char col);
