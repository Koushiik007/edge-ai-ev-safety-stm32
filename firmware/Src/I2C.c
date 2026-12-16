#include "I2C.h"
#include "UART.h"
#include "sysclk.h"
#include <stdio.h>

void I2C_Bus_Clear(void)
{
    // 1. Disable I2C1
    I2C1->CR1 &= ~(1 << 0);

    // 2. Configure PB6 (SCL) and PB7 (SDA) as standard GPIO Open-Drain outputs
    GPIOB->CRL &= ~((0xF << 24) | (0xF << 28));
    GPIOB->CRL |=  ((0x7 << 24) | (0x7 << 28)); // General Purpose Output Open-Drain 50MHz

    GPIOB->ODR |= (1 << 6) | (1 << 7); // Pull both HIGH
    delay_us(10);

    // 3. Toggle SCL 9 times to free any slave holding SDA LOW
    for(int k = 0; k < 9; k++)
    {
        GPIOB->ODR &= ~(1 << 6); // SCL LOW
        delay_us(5);
        GPIOB->ODR |=  (1 << 6); // SCL HIGH
        delay_us(5);
    }

    // 4. Manual STOP condition: SDA LOW -> HIGH while SCL is HIGH
    GPIOB->ODR &= ~(1 << 7); // SDA LOW
    delay_us(5);
    GPIOB->ODR |=  (1 << 6); // SCL HIGH
    delay_us(5);
    GPIOB->ODR |=  (1 << 7); // SDA HIGH
    delay_us(5);

    // 5. Restore PB6 and PB7 to Alternate Function Open-Drain 50MHz (0xF)
    GPIOB->CRL &= ~((0xF << 24) | (0xF << 28));
    GPIOB->CRL |=  ((0xF << 24) | (0xF << 28));
}

static void I2C_Recovery(void)
{
    // Full recovery sequence
    I2C_Bus_Clear();

    // Reset I2C1 peripheral
    I2C1->CR1 |= (1 << 15);  // SWRST
    delay_us(10);
    I2C1->CR1 &= ~(1 << 15);

    I2C1_Init();
}

void I2C1_Init(void)
{
    RCC->APB2ENR |= (1 << 3);   // GPIOB Clock Enable
    RCC->APB1ENR |= (1 << 21);  // I2C1 Clock Enable

    // PB6, PB7: Alternate Function Open-Drain 50MHz
    GPIOB->CRL &= ~((0xF << 24) | (0xF << 28));
    GPIOB->CRL |=  ((0xF << 24) | (0xF << 28));

    // Reset I2C1
    I2C1->CR1 |= (1 << 15);
    delay_us(5);
    I2C1->CR1 &= ~(1 << 15);

    // Timing config for 72MHz APB1 (PCLK1 = 36MHz)
    I2C1->CR2   = 36;          // 36 MHz
    I2C1->CCR   = 180;         // 100 kHz Standard Mode
    I2C1->TRISE = 37;          // Maximum rise time

    // Enable I2C and enable ACK
    I2C1->CR1 |= (1 << 10);    // ACK = 1
    I2C1->CR1 |= (1 << 0);     // PE = 1
}

void I2C_Scan(void)
{
    char scan_buf[64];
    String_print(UART2, "\r\n================ I2C BUS SCANNER ================\r\n");
    String_print(UART2, "Scanning addresses 0x01 to 0x7F on PB6(SCL) / PB7(SDA)...\r\n");
    uint8_t count = 0;

    for(uint8_t addr = 1; addr < 128; addr++)
    {
        uint32_t to = 10000;

        // Generate START
        I2C1->CR1 |= (1 << 8);
        while(!(I2C1->SR1 & (1 << 0)))
        {
            if(--to == 0) break;
        }

        if(to == 0)
        {
            I2C_Recovery();
            continue;
        }

        // Send address (Write)
        I2C1->DR = (addr << 1);

        to = 10000;
        while(1)
        {
            if(I2C1->SR1 & (1 << 1)) // ADDR set -> Device ACKed!
            {
                (void)I2C1->SR1;
                (void)I2C1->SR2;
                I2C1->CR1 |= (1 << 9); // STOP
                count++;

                const char *dev_name = "";
                if(addr == 0x27) dev_name = " (Likely LCD PCF8574T)";
                else if(addr == 0x3F) dev_name = " (Likely LCD PCF8574AT)";
                else if(addr == 0x53) dev_name = " (ADXL345 SDO=GND)";
                else if(addr == 0x1D) dev_name = " (ADXL345 SDO=VCC)";
                else if(addr == 0x77) dev_name = " (BMP180)";

                sprintf(scan_buf, "  [FOUND] Device at 0x%02X%s\r\n", addr, dev_name);
                String_print(UART2, scan_buf);
                delay_ms(2);
                break;
            }
            if(I2C1->SR1 & (1 << 10)) // AF set -> NACK (no device)
            {
                I2C1->SR1 &= ~(1 << 10); // Clear AF
                I2C1->CR1 |= (1 << 9);   // STOP
                break;
            }
            if(--to == 0)
            {
                I2C1->CR1 |= (1 << 9);   // STOP
                break;
            }
        }
        delay_us(100);
    }

    if(count == 0)
    {
        String_print(UART2, "  [ERROR] No I2C devices detected on the bus!\r\n");
        String_print(UART2, "  Check: 1. PB6->SCL, PB7->SDA  2. Sensor VCC & GND  3. 4.7k Pull-up resistors!\r\n");
    }
    else
    {
        sprintf(scan_buf, "Scan complete: %d device(s) found.\r\n", count);
        String_print(UART2, scan_buf);
    }
    String_print(UART2, "=================================================\r\n\r\n");
}

void I2C_WriteByte(uint8_t devAddr, uint8_t regAddr, uint8_t data)
{
    uint32_t timeout = 50000;

    // START
    I2C1->CR1 |= (1 << 8);

    while(!(I2C1->SR1 & (1 << 0)))
    {
        if(I2C1->SR1 & (1 << 10)) { I2C1->SR1 &= ~(1 << 10); goto error; }
        if(--timeout == 0) goto error;
    }

    // Slave Address + Write
    I2C1->DR = (devAddr << 1);

    timeout = 50000;
    while(!(I2C1->SR1 & (1 << 1)))
    {
        if(I2C1->SR1 & (1 << 10)) { I2C1->SR1 &= ~(1 << 10); goto error; }
        if(--timeout == 0) goto error;
    }

    (void)I2C1->SR1;
    (void)I2C1->SR2;

    // Register Address
    I2C1->DR = regAddr;

    timeout = 50000;
    while(!(I2C1->SR1 & (1 << 7)))
    {
        if(I2C1->SR1 & (1 << 10)) { I2C1->SR1 &= ~(1 << 10); goto error; }
        if(--timeout == 0) goto error;
    }

    // Data
    I2C1->DR = data;

    timeout = 50000;
    while(!(I2C1->SR1 & (1 << 2)))
    {
        if(I2C1->SR1 & (1 << 10)) { I2C1->SR1 &= ~(1 << 10); goto error; }
        if(--timeout == 0) goto error;
    }

    // STOP
    I2C1->CR1 |= (1 << 9);
    return;

error:
    I2C1->CR1 |= (1 << 9); // Release bus with STOP
    I2C1->SR1 &= ~((1 << 10) | (1 << 9) | (1 << 8)); // Clear error flags
    I2C_Recovery();
}

uint8_t I2C_ReadByte(uint8_t devAddr, uint8_t regAddr)
{
    uint8_t data = 0xFF;
    uint32_t timeout = 50000;

    // START
    I2C1->CR1 |= (1 << 8);

    while(!(I2C1->SR1 & (1 << 0)))
    {
        if(I2C1->SR1 & (1 << 10)) { I2C1->SR1 &= ~(1 << 10); goto error; }
        if(--timeout == 0) goto error;
    }

    // Slave Address + Write
    I2C1->DR = (devAddr << 1);

    timeout = 50000;
    while(!(I2C1->SR1 & (1 << 1)))
    {
        if(I2C1->SR1 & (1 << 10)) { I2C1->SR1 &= ~(1 << 10); goto error; }
        if(--timeout == 0) goto error;
    }

    (void)I2C1->SR1;
    (void)I2C1->SR2;

    // Register Address
    I2C1->DR = regAddr;

    timeout = 50000;
    while(!(I2C1->SR1 & (1 << 7)))   // TXE
    {
        if(I2C1->SR1 & (1 << 10)) { I2C1->SR1 &= ~(1 << 10); goto error; }
        if(--timeout == 0) goto error;
    }

    // Repeated START
    I2C1->CR1 |= (1 << 8);

    timeout = 50000;
    while(!(I2C1->SR1 & (1 << 0)))
    {
        if(I2C1->SR1 & (1 << 10)) { I2C1->SR1 &= ~(1 << 10); goto error; }
        if(--timeout == 0) goto error;
    }

    // Slave Address + Read
    I2C1->DR = (devAddr << 1) | 1;

    timeout = 50000;
    while(!(I2C1->SR1 & (1 << 1)))
    {
        if(I2C1->SR1 & (1 << 10)) { I2C1->SR1 &= ~(1 << 10); goto error; }
        if(--timeout == 0) goto error;
    }

    // Single byte read procedure:
    I2C1->CR1 &= ~(1 << 10);     // Clear ACK
    (void)I2C1->SR1;
    (void)I2C1->SR2;
    I2C1->CR1 |= (1 << 9);       // Generate STOP

    timeout = 50000;
    while(!(I2C1->SR1 & (1 << 6)))   // RXNE
    {
        if(--timeout == 0) goto error;
    }

    data = I2C1->DR;
    I2C1->CR1 |= (1 << 10);      // Re-enable ACK for next transfer
    return data;

error:
    I2C1->CR1 |= (1 << 9);       // Generate STOP
    I2C1->CR1 |= (1 << 10);      // Enable ACK
    I2C1->SR1 &= ~((1 << 10) | (1 << 9) | (1 << 8)); // Clear error flags
    I2C_Recovery();
    return 0xFF;
}
