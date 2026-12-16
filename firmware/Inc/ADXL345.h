#ifndef ADXL345_H_
#define ADXL345_H_

#include "stm32f103.h"
#include "I2C.h"

void ADXL345_Init(void);
float ADXL345_GetTotalAccel(void);

#endif
