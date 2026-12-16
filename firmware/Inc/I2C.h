/*
 * I2C.h
 *
 *  Created on: 01-Sept-2026
 *      Author: NarenTech
 */

#ifndef I2C_H_
#define I2C_H_
#include"sysclk.h"
void I2C1_Init(void);
void I2C_Bus_Clear(void);
void I2C_Scan(void);
void I2C_WriteByte(uint8_t devAddr,uint8_t regAddr,uint8_t data);
uint8_t I2C_ReadByte(uint8_t devAddr,uint8_t regAddr);
void I2C_BurstRead(uint8_t devAddr, uint8_t regAddr, uint8_t *buf,uint8_t len);
void I2C_BurstWrite(uint8_t devAddr, uint8_t regAddr,uint8_t *buf,uint8_t len);

#endif /* I2C_H_ */
