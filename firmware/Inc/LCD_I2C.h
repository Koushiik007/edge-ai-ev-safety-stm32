#ifndef LCD_I2C_H_
#define LCD_I2C_H_

#include "stm32f103.h"
#include "I2C.h"

#define LCD_ADDR  0x27

void LCD_Init(void);
void LCD_Command(uint8_t cmd);
void LCD_Data(uint8_t data);
void LCD_String(char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Clear(void);

#endif
