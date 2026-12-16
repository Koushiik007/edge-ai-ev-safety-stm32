/*
 * BMP180.h
 *
 *  Created on: 01-Sept-2026
 *      Author: NarenTech
 */

#ifndef BMP180_H_
#define BMP180_H_
#include"I2C.h"
#include <stdint.h>


void BMP180_Init(void);

float BMP180_GetTemperature(void);

uint32_t BMP180_GetPressure(void);

float BMP180_GetAltitude(void);

#endif /* BMP180_H_ */
