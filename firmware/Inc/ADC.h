#ifndef ADC_H_
#define ADC_H_

#include "stm32f103.h"
#include <stdint.h>

void ADC_configure(void);

float Get_Gas(void);
float ACS712_GetCurrent(void);

#endif
