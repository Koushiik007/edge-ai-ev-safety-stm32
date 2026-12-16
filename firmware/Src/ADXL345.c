#include "ADXL345.h"
#include <math.h>

#define ADXL345_ADDR  0x53

void ADXL345_Init(void)
{
    I2C_WriteByte(ADXL345_ADDR, 0x2D, 0x08); // Measurement mode

    I2C_WriteByte(ADXL345_ADDR, 0x31, 0x01); // ±4g range

    I2C_WriteByte(ADXL345_ADDR, 0x2C, 0x0D); // 800Hz output rate
}

float ADXL345_GetTotalAccel(void)
{
    int16_t ax, ay, az;

    float xg, yg, zg;

    uint8_t xl, xh;
    uint8_t yl, yh;
    uint8_t zl, zh;

    xl = I2C_ReadByte(ADXL345_ADDR, 0x32);
    xh = I2C_ReadByte(ADXL345_ADDR, 0x33);

    yl = I2C_ReadByte(ADXL345_ADDR, 0x34);
    yh = I2C_ReadByte(ADXL345_ADDR, 0x35);

    zl = I2C_ReadByte(ADXL345_ADDR, 0x36);
    zh = I2C_ReadByte(ADXL345_ADDR, 0x37);

    ax = (int16_t)((xh << 8) | xl);
    ay = (int16_t)((yh << 8) | yl);
    az = (int16_t)((zh << 8) | zl);

    xg = ax * 0.0078f;   // ±4g
    yg = ay * 0.0078f;
    zg = az * 0.0078f;

    return sqrtf((xg*xg) + (yg*yg) + (zg*zg));
}
