#include "DHT11.h"
#include "sysclk.h"


#define DHT11_PIN 1      // PA1

static void DHT11_Output(void)
{
    GPIOA->CRL &= ~(0xF << (DHT11_PIN * 4));
    GPIOA->CRL |=  (0x3 << (DHT11_PIN * 4));   // Push-pull output
}

static void DHT11_Input(void)
{
    GPIOA->CRL &= ~(0xF << (DHT11_PIN * 4));
    GPIOA->CRL |=  (0x4 << (DHT11_PIN * 4));   // Floating input
}

static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, data = 0;

    for(i = 0; i < 8; i++)
    {
        while(!(GPIOA->IDR & (1 << DHT11_PIN)));

        delay_us(30);

        if(GPIOA->IDR & (1 << DHT11_PIN))
            data |= (1 << (7 - i));

        while(GPIOA->IDR & (1 << DHT11_PIN));
    }

    return data;
}

uint8_t DHT11_ReadHumidity(void)
{
    uint8_t hum_int;
    uint8_t hum_dec;
    uint8_t temp_int;
    uint8_t temp_dec;
    uint8_t checksum;

    DHT11_Output();

    GPIOA->ODR &= ~(1 << DHT11_PIN);
    delay_ms(20);

    GPIOA->ODR |= (1 << DHT11_PIN);
    delay_us(40);

    DHT11_Input();

    while(GPIOA->IDR & (1 << DHT11_PIN));
    while(!(GPIOA->IDR & (1 << DHT11_PIN)));
    while(GPIOA->IDR & (1 << DHT11_PIN));

    hum_int  = DHT11_ReadByte();
    hum_dec  = DHT11_ReadByte();
    temp_int = DHT11_ReadByte();
    temp_dec = DHT11_ReadByte();
    checksum = DHT11_ReadByte();
    if(checksum == (hum_int + hum_dec + temp_int + temp_dec))
    {
        return hum_int;
    }

    return 0;
}
