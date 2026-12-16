#ifndef SYSCLK_H_
#define SYSCLK_H_

#include "stm32f103.h"

void system_clock_set(void);

uint32_t millis(void);
void delay_ms(uint32_t ms);
void delay_us(uint32_t us);

#endif
