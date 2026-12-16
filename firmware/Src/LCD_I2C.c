#include "LCD_I2C.h"

#define LCD_BL  0x08   // Backlight ON

static void LCD_WriteNibble(uint8_t nibble, uint8_t rs);
static void LCD_WriteByte(uint8_t data, uint8_t rs);

static void LCD_WriteNibble(uint8_t nibble, uint8_t rs)
{
    uint8_t temp;

    temp = (nibble & 0xF0) | LCD_BL;

    if(rs)
        temp |= 0x01;      // RS

    temp |= 0x04;          // EN = 1
    I2C_WriteByte(LCD_ADDR, 0x00, temp);

    delay_ms(1);

    temp &= ~0x04;         // EN = 0
    I2C_WriteByte(LCD_ADDR, 0x00, temp);

    delay_ms(1);
}

static void LCD_WriteByte(uint8_t data, uint8_t rs)
{
    LCD_WriteNibble(data & 0xF0, rs);
    LCD_WriteNibble((data << 4) & 0xF0, rs);
}

void LCD_Command(uint8_t cmd)
{
    LCD_WriteByte(cmd,0);

    if(cmd == 0x01 || cmd == 0x02)
        delay_ms(5);
    else
        delay_ms(1);
}

void LCD_Data(uint8_t data)
{
    LCD_WriteByte(data,1);
}

void LCD_Clear(void)
{
    LCD_Command(0x01);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    LCD_Command((row==0) ? (0x80+col) : (0xC0+col));
}

void LCD_String(char *str)
{
    while(*str)
    {
        LCD_Data(*str++);
    }
}

void LCD_Init(void)
{
    delay_ms(50);

    LCD_WriteNibble(0x30,0);
    delay_ms(5);

    LCD_WriteNibble(0x30,0);
    delay_ms(5);

    LCD_WriteNibble(0x30,0);
    delay_ms(5);

    LCD_WriteNibble(0x20,0);
    delay_ms(5);

    LCD_Command(0x28);   // 4-bit, 2-line
    LCD_Command(0x0C);   // Display ON
    LCD_Command(0x06);   // Entry mode
    LCD_Command(0x01);   // Clear

    delay_ms(10);
}
