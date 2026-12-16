#include"math.h"
#include"BMP180.h"
#include"UART.h"

int16_t AC1,AC2,AC3;
uint16_t AC4,AC5,AC6;
int16_t B1,B2,MB,MC,MD;

int32_t B5;
#define BMP180_ADDR  0x77

void BMP180_Init(void)
{

	AC1 = (I2C_ReadByte(0x77,0xAA)<<8) | I2C_ReadByte(0x77,0xAB);
	AC2 = (I2C_ReadByte(0x77,0xAC)<<8) | I2C_ReadByte(0x77,0xAD);
	AC3 = (I2C_ReadByte(0x77,0xAE)<<8) | I2C_ReadByte(0x77,0xAF);

	AC4 = (I2C_ReadByte(0x77,0xB0)<<8) | I2C_ReadByte(0x77,0xB1);
	AC5 = (I2C_ReadByte(0x77,0xB2)<<8) | I2C_ReadByte(0x77,0xB3);
	AC6 = (I2C_ReadByte(0x77,0xB4)<<8) | I2C_ReadByte(0x77,0xB5);

	B1  = (I2C_ReadByte(0x77,0xB6)<<8) | I2C_ReadByte(0x77,0xB7);
	B2  = (I2C_ReadByte(0x77,0xB8)<<8) | I2C_ReadByte(0x77,0xB9);

	MB  = (I2C_ReadByte(0x77,0xBA)<<8) | I2C_ReadByte(0x77,0xBB);
	MC  = (I2C_ReadByte(0x77,0xBC)<<8) | I2C_ReadByte(0x77,0xBD);
	MD  = (I2C_ReadByte(0x77,0xBE)<<8) | I2C_ReadByte(0x77,0xBF);



}
float BMP180_GetTemperature(void)
{
    int32_t UT;
    int32_t X1,X2;

    I2C_WriteByte(BMP180_ADDR,0xF4,0x2E); // Start temp

    delay_ms(5);


    UT = (I2C_ReadByte(BMP180_ADDR,0xF6)<<8) |I2C_ReadByte(BMP180_ADDR,0xF7);

    X1 = ((UT-AC6)*AC5)>>15;

    X2 = (MC<<11)/(X1+MD);

    B5 = X1 + X2;

    return ((B5+8)>>4)/10.0;
}
uint32_t BMP180_GetPressure(void)
{
    int32_t X1,X2,X3;
    int32_t B3,B6;

    uint32_t B4,B7;
    uint32_t P;

    int32_t UP;

    BMP180_GetTemperature();   // Updates B5

    I2C_WriteByte(BMP180_ADDR,0xF4,0x34); // Start pressure

    delay_ms(5);

    UP = (I2C_ReadByte(BMP180_ADDR,0xF6)<<8) |  I2C_ReadByte(BMP180_ADDR,0xF7);


    B6 = B5 - 4000;

    X1 = (B2*((B6*B6)>>12))>>11;
    X2 = (AC2*B6)>>11;

    X3 = X1 + X2;

    B3 = (((AC1*4)+X3)+2)>>2;

    X1 = (AC3*B6)>>13;
    X2 = (B1*((B6*B6)>>12))>>16;

    X3 = ((X1+X2)+2)>>2;

    B4 = (AC4*(uint32_t)(X3+32768))>>15;

    B7 = ((uint32_t)(UP-B3))*50000;

    P = (B7<<1)/B4;

    X1 = (P>>8)*(P>>8);

    X1 = (X1*3038)>>16;

    X2 = (-7357*(int32_t)P)>>16;

    P = P + ((X1+X2+3791)>>4);

    return P;
}
