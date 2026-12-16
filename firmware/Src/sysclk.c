#include "sysclk.h"

volatile uint32_t ms_ticks = 0;

void system_clock_set(void)
{
    RCC->CFGR = 0;

    RCC->CR |= (1 << 16);              // HSE ON
    while(!(RCC->CR & (1 << 17)));

    FLASH_ACR |= (1 << 4);             // Prefetch
    FLASH_ACR |= (2 << 0);             // 2WS

    RCC->CFGR |= (4 << 8);             // APB1 = /2

    RCC->CFGR |= (1 << 16);            // PLLSRC = HSE
    RCC->CFGR |= (7 << 18);            // x9

    RCC->CR |= (1 << 24);              // PLL ON
    while(!(RCC->CR & (1 << 25)));

    RCC->CFGR |= (2 << 0);             // SYSCLK = PLL
    while(((RCC->CFGR >> 2) & 0x3) != 0x2);

    // SysTick 1ms interrupt
    SysTick->LOAD = 72000 - 1;
    SysTick->VAL  = 0;
    SysTick->CTRL = (1<<2) | (1<<1) | (1<<0);
}

void SysTick_Handler(void)
{
    ms_ticks++;
}

uint32_t millis(void)
{
    return ms_ticks;
}

void delay_ms(uint32_t ms)
{
    uint32_t start = millis();

    while((millis() - start) < ms);
}

void delay_us(uint32_t us)
{
    uint32_t ticks;

    while(us--)
    {
        ticks = SysTick->VAL;

        while((ticks - SysTick->VAL) < 72);
    }
}
