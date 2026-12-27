// Function declaration to initialize the LCD
void LCD_Init(void);

// Function declaration to send a command instruction to the LCD
void LCD_Command(unsigned char cmd);

// Function declaration to display a single character on the LCD
void LCD_Data(unsigned char data);

// Function declaration to display a complete string on the LCD
void LCD_string(char *str);

// Function declaration to shift the LCD display
void shiftlcd(void);

// Function declaration to clear the LCD display
void LCD_Clear(void);

// Function declaration to set the LCD cursor position
// row specifies the LCD row and col specifies the column
void LCD_Goto(unsigned char row, unsigned char col);

