#include "ADC.h"
#include "sysclk.h"

// ACS712-5A
#define ACS712_SENSITIVITY   0.185f

static uint16_t ADC_Read_Channel(uint8_t channel);

void ADC_configure(void)
{
    RCC->APB2ENR |= (1 << 2);   // GPIOAEN
    RCC->APB2ENR |= (1 << 9);   // ADC1EN

    RCC->CFGR &= ~(3 << 14);
    RCC->CFGR |=  (2 << 14);    // PCLK2/6

    // PA0 Analog
    GPIOA->CRL &= ~(0xF << 0);

    // PA4 Analog
    GPIOA->CRL &= ~(0xF << 16);

    ADC1->CR2 |= (1 << 20);
    ADC1->CR2 |= (7 << 17);

    ADC1->SMPR2 |= (7 << 0);     // CH0
    ADC1->SMPR2 |= (7 << 12);    // CH4

    ADC1->CR2 |= (1 << 0);

    delay_ms(100);

    ADC1->CR2 |= (1 << 3);
    while(ADC1->CR2 & (1 << 3));

    ADC1->CR2 |= (1 << 2);
    while(ADC1->CR2 & (1 << 2));
}

static uint16_t ADC_Read_Channel(uint8_t channel)
{
    ADC1->SQR3 = channel;

    ADC1->SR &= ~(1 << 1);

    ADC1->CR2 |= (1 << 22);

    while(!(ADC1->SR & (1 << 1)));

    return ADC1->DR;
}

/* ---------- GAS SENSOR (PA0) ---------- */
float Get_Gas(void)
{
    uint32_t sum = 0;

    for(int i = 0; i < 50; i++)
    {
        sum += ADC_Read_Channel(0);
    }

    float adc_avg = sum / 50.0f;

    return adc_avg;
}

/* ---------- ACS712 CURRENT SENSOR (PA4) ---------- */
float ACS712_GetCurrent(void)
{
    uint32_t sum = 0;

    for(int i = 0; i < 100; i++)
    {
        sum += ADC_Read_Channel(4);
    }

    float adc_avg = sum / 100.0f;

    float voltage =  (adc_avg * 3.3) / 4095.0f;


    float current = (voltage - 2.5f)  / ACS712_SENSITIVITY;

    if(current < 0.06f && current > -0.05f)
        current = 0.0f;

    return current;
}
