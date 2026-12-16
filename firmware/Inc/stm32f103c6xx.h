/*****************************************************************************
 * stm32f103c6xx.h
 *
 * Fully self-contained register-level header for STM32F103C6T6
 * (Low-density line: 32KB Flash, 10KB SRAM, Cortex-M3)
 * NO CMSIS, NO HAL dependency. Direct register manipulation style:
 *      RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
 *
 * Covers: Core (NVIC/SCB/SysTick), RCC, GPIO(CRL/CRH), AFIO, EXTI,
 *         DMA1, TIM1/2/3, ADC1/2, SPI1, I2C1, USART1/2,
 *         PWR, BKP, RTC, IWDG/WWDG, FLASH interface, CRC
 *
 * NOTE: Low-density devices (x6/x4) do NOT have: TIM4/TIM5, SPI2,
 *       I2C2, USART3, DMA2, GPIOE. Those are left out on purpose.
 *****************************************************************************/

#ifndef __STM32F103C6XX_H
#define __STM32F103C6XX_H

#include <stdint.h>

/*****************************************************************************
 *                              GENERIC MACROS
 *****************************************************************************/
#define __IO volatile
#define __I  volatile const
#define __O  volatile

#define SET_BIT(REG, BIT)     ((REG) |=  (BIT))
#define CLR_BIT(REG, BIT)     ((REG) &= ~(BIT))
#define READ_BIT(REG, BIT)    ((REG) &   (BIT))
#define TOGGLE_BIT(REG, BIT)  ((REG) ^=  (BIT))

/*****************************************************************************
 *                    CORTEX-M3 CORE PERIPHERAL BASE ADDRESSES
 *****************************************************************************/
#define SCS_BASE            0xE000E000UL
#define SysTick_BASE         (SCS_BASE + 0x0010UL)
#define NVIC_BASE             (SCS_BASE + 0x0100UL)
#define SCB_BASE              (SCS_BASE + 0x0D00UL)

typedef struct
{
    __IO uint32_t CTRL;
    __IO uint32_t LOAD;
    __IO uint32_t VAL;
    __I  uint32_t CALIB;
} SysTick_Type;

typedef struct
{
    __IO uint32_t ISER[8];
    uint32_t RESERVED0[24];
    __IO uint32_t ICER[8];
    uint32_t RESERVED1[24];
    __IO uint32_t ISPR[8];
    uint32_t RESERVED2[24];
    __IO uint32_t ICPR[8];
    uint32_t RESERVED3[24];
    __IO uint32_t IABR[8];
    uint32_t RESERVED4[56];
    __IO uint8_t  IP[240];
    uint32_t RESERVED5[644];
    __O  uint32_t STIR;
} NVIC_Type;

typedef struct
{
    __I  uint32_t CPUID;
    __IO uint32_t ICSR;
    __IO uint32_t VTOR;
    __IO uint32_t AIRCR;
    __IO uint32_t SCR;
    __IO uint32_t CCR;
    __IO uint8_t  SHP[12];
    __IO uint32_t SHCSR;
    __IO uint32_t CFSR;
    __IO uint32_t HFSR;
    __IO uint32_t DFSR;
    __IO uint32_t MMFAR;
    __IO uint32_t BFAR;
    __IO uint32_t AFSR;
} SCB_Type;

#define SysTick    ((SysTick_Type *) SysTick_BASE)
#define NVIC       ((NVIC_Type    *) NVIC_BASE)
#define SCB        ((SCB_Type     *) SCB_BASE)

#define SysTick_CTRL_ENABLE     (1UL << 0)
#define SysTick_CTRL_TICKINT    (1UL << 1)
#define SysTick_CTRL_CLKSOURCE  (1UL << 2)
#define SysTick_CTRL_COUNTFLAG  (1UL << 16)

#define NVIC_EnableIRQ(IRQn)   (NVIC->ISER[(IRQn) >> 5] = (1UL << ((IRQn) & 0x1F)))
#define NVIC_DisableIRQ(IRQn)  (NVIC->ICER[(IRQn) >> 5] = (1UL << ((IRQn) & 0x1F)))
#define NVIC_ClearPending(IRQn) (NVIC->ICPR[(IRQn) >> 5] = (1UL << ((IRQn) & 0x1F)))

/*****************************************************************************
 *                          MEMORY / BUS BASE ADDRESSES
 *****************************************************************************/
#define FLASH_BASE          0x08000000UL
#define SRAM_BASE           0x20000000UL

#define PERIPH_BASE         0x40000000UL
#define APB1PERIPH_BASE     (PERIPH_BASE)
#define APB2PERIPH_BASE     (PERIPH_BASE + 0x00010000UL)
#define AHBPERIPH_BASE      (PERIPH_BASE + 0x00020000UL)

/*****************************************************************************
 *                       APB1 PERIPHERAL BASE ADDRESSES
 *****************************************************************************/
#define TIM2_BASE           (APB1PERIPH_BASE + 0x0000UL)
#define TIM3_BASE           (APB1PERIPH_BASE + 0x0400UL)
#define RTC_BASE            (APB1PERIPH_BASE + 0x2800UL)
#define WWDG_BASE           (APB1PERIPH_BASE + 0x2C00UL)
#define IWDG_BASE           (APB1PERIPH_BASE + 0x3000UL)
#define USART2_BASE         (APB1PERIPH_BASE + 0x4400UL)
#define I2C1_BASE           (APB1PERIPH_BASE + 0x5400UL)
#define BKP_BASE            (APB1PERIPH_BASE + 0x6C00UL)
#define PWR_BASE            (APB1PERIPH_BASE + 0x7000UL)

/*****************************************************************************
 *                       APB2 PERIPHERAL BASE ADDRESSES
 *****************************************************************************/
#define AFIO_BASE           (APB2PERIPH_BASE + 0x0000UL)
#define EXTI_BASE           (APB2PERIPH_BASE + 0x0400UL)
#define GPIOA_BASE          (APB2PERIPH_BASE + 0x0800UL)
#define GPIOB_BASE          (APB2PERIPH_BASE + 0x0C00UL)
#define GPIOC_BASE          (APB2PERIPH_BASE + 0x1000UL)
#define GPIOD_BASE          (APB2PERIPH_BASE + 0x1400UL)   /* partial: only PD0/PD1 bonded */
#define ADC1_BASE           (APB2PERIPH_BASE + 0x2400UL)
#define ADC2_BASE           (APB2PERIPH_BASE + 0x2800UL)
#define TIM1_BASE           (APB2PERIPH_BASE + 0x2C00UL)
#define SPI1_BASE           (APB2PERIPH_BASE + 0x3000UL)
#define USART1_BASE         (APB2PERIPH_BASE + 0x3800UL)

/*****************************************************************************
 *                       AHB PERIPHERAL BASE ADDRESSES
 *****************************************************************************/
#define DMA1_BASE           (AHBPERIPH_BASE + 0x0000UL)
#define DMA1_Channel1_BASE  (DMA1_BASE + 0x008UL)
#define DMA1_Channel2_BASE  (DMA1_BASE + 0x01CUL)
#define DMA1_Channel3_BASE  (DMA1_BASE + 0x030UL)
#define DMA1_Channel4_BASE  (DMA1_BASE + 0x044UL)
#define DMA1_Channel5_BASE  (DMA1_BASE + 0x058UL)
#define DMA1_Channel6_BASE  (DMA1_BASE + 0x06CUL)
#define DMA1_Channel7_BASE  (DMA1_BASE + 0x080UL)
#define RCC_BASE            (AHBPERIPH_BASE + 0x1000UL)
#define FLASH_R_BASE        (AHBPERIPH_BASE + 0x2000UL)
#define CRC_BASE            (AHBPERIPH_BASE + 0x3000UL)

/*****************************************************************************
 *                              RCC
 *****************************************************************************/
typedef struct
{
    __IO uint32_t CR;
    __IO uint32_t CFGR;
    __IO uint32_t CIR;
    __IO uint32_t APB2RSTR;
    __IO uint32_t APB1RSTR;
    __IO uint32_t AHBENR;
    __IO uint32_t APB2ENR;
    __IO uint32_t APB1ENR;
    __IO uint32_t BDCR;
    __IO uint32_t CSR;
} RCC_TypeDef;

#define RCC     ((RCC_TypeDef *) RCC_BASE)

/* RCC_CR */
#define RCC_CR_HSION            (1UL << 0)
#define RCC_CR_HSIRDY            (1UL << 1)
#define RCC_CR_HSEON            (1UL << 16)
#define RCC_CR_HSERDY            (1UL << 17)
#define RCC_CR_HSEBYP            (1UL << 18)
#define RCC_CR_CSSON            (1UL << 19)
#define RCC_CR_PLLON            (1UL << 24)
#define RCC_CR_PLLRDY            (1UL << 25)

/* RCC_CFGR */
#define RCC_CFGR_SW              (3UL << 0)
#define RCC_CFGR_SW_HSI          (0UL << 0)
#define RCC_CFGR_SW_HSE          (1UL << 0)
#define RCC_CFGR_SW_PLL          (2UL << 0)
#define RCC_CFGR_SWS             (3UL << 2)
#define RCC_CFGR_SWS_HSI         (0UL << 2)
#define RCC_CFGR_SWS_HSE         (1UL << 2)
#define RCC_CFGR_SWS_PLL         (2UL << 2)
#define RCC_CFGR_HPRE            (0xFUL << 4)
#define RCC_CFGR_PPRE1           (0x7UL << 8)
#define RCC_CFGR_PPRE2           (0x7UL << 11)
#define RCC_CFGR_ADCPRE          (0x3UL << 14)
#define RCC_CFGR_PLLSRC          (1UL << 16)
#define RCC_CFGR_PLLXTPRE        (1UL << 17)
#define RCC_CFGR_PLLMULL         (0xFUL << 18)

/* RCC_AHBENR */
#define RCC_AHBENR_DMA1EN        (1UL << 0)
#define RCC_AHBENR_SRAMEN        (1UL << 2)
#define RCC_AHBENR_FLITFEN       (1UL << 4)
#define RCC_AHBENR_CRCEN         (1UL << 6)

/* RCC_APB2ENR */
#define RCC_APB2ENR_AFIOEN       (1UL << 0)
#define RCC_APB2ENR_IOPAEN       (1UL << 2)
#define RCC_APB2ENR_IOPBEN       (1UL << 3)
#define RCC_APB2ENR_IOPCEN       (1UL << 4)
#define RCC_APB2ENR_IOPDEN       (1UL << 5)
#define RCC_APB2ENR_ADC1EN       (1UL << 9)
#define RCC_APB2ENR_ADC2EN       (1UL << 10)
#define RCC_APB2ENR_TIM1EN       (1UL << 11)
#define RCC_APB2ENR_SPI1EN       (1UL << 12)
#define RCC_APB2ENR_USART1EN     (1UL << 14)

/* RCC_APB1ENR */
#define RCC_APB1ENR_TIM2EN       (1UL << 0)
#define RCC_APB1ENR_TIM3EN       (1UL << 1)
#define RCC_APB1ENR_WWDGEN       (1UL << 11)
#define RCC_APB1ENR_USART2EN     (1UL << 17)
#define RCC_APB1ENR_I2C1EN       (1UL << 21)
#define RCC_APB1ENR_BKPEN        (1UL << 27)
#define RCC_APB1ENR_PWREN        (1UL << 28)

/*****************************************************************************
 *                              GPIO  (F1 style: CRL/CRH, no MODER/AFR)
 *****************************************************************************/
typedef struct
{
    __IO uint32_t CRL;
    __IO uint32_t CRH;
    __IO uint32_t IDR;
    __IO uint32_t ODR;
    __IO uint32_t BSRR;
    __IO uint32_t BRR;
    __IO uint32_t LCKR;
} GPIO_TypeDef;

#define GPIOA   ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB   ((GPIO_TypeDef *) GPIOB_BASE)
#define GPIOC   ((GPIO_TypeDef *) GPIOC_BASE)
#define GPIOD   ((GPIO_TypeDef *) GPIOD_BASE)   /* only PD0, PD1 bonded out on LQFP48 */

/* CRL/CRH: each pin gets 4 bits = MODE[1:0] + CNF[1:0]
 *   MODE bits (pin's 2 LSBs of its nibble): input=00, output 10MHz=01,
 *                                           output 2MHz=10, output 50MHz=11
 *   CNF bits when MODE=00 (input): 00=analog,01=floating,10=pull-up/down
 *   CNF bits when MODE!=00 (output): 00=push-pull,01=open-drain,
 *                                    10=AF push-pull,11=AF open-drain
 * Example: set PA5 as AF push-pull 50MHz ->
 *   GPIOA->CRL &= ~(0xF << (5*4));
 *   GPIOA->CRL |=  (0xB << (5*4));   // MODE=11, CNF=10
 */
#define GPIO_MODE_INPUT         0x0UL
#define GPIO_MODE_OUTPUT_10MHZ  0x1UL
#define GPIO_MODE_OUTPUT_2MHZ   0x2UL
#define GPIO_MODE_OUTPUT_50MHZ  0x3UL

#define GPIO_CNF_IN_ANALOG      0x0UL
#define GPIO_CNF_IN_FLOATING    0x1UL
#define GPIO_CNF_IN_PUPD        0x2UL

#define GPIO_CNF_OUT_PP         0x0UL
#define GPIO_CNF_OUT_OD         0x1UL
#define GPIO_CNF_OUT_AF_PP      0x2UL
#define GPIO_CNF_OUT_AF_OD      0x3UL

#define GPIO_BSRR_SET(pin)      (1UL << (pin))
#define GPIO_BSRR_RESET(pin)    (1UL << ((pin) + 16))
#define GPIO_BRR_RESET(pin)     (1UL << (pin))

/*****************************************************************************
 *                              AFIO
 *****************************************************************************/
typedef struct
{
    __IO uint32_t EVCR;
    __IO uint32_t MAPR;
    __IO uint32_t EXTICR[4];
    uint32_t      RESERVED0;
    __IO uint32_t MAPR2;
} AFIO_TypeDef;

#define AFIO    ((AFIO_TypeDef *) AFIO_BASE)

/* AFIO_EXTICR port codes (write into EXTICR[x] nibble) */
#define AFIO_EXTICR_PA      0x0UL
#define AFIO_EXTICR_PB      0x1UL
#define AFIO_EXTICR_PC      0x2UL
#define AFIO_EXTICR_PD      0x3UL

/*****************************************************************************
 *                              EXTI
 *****************************************************************************/
typedef struct
{
    __IO uint32_t IMR;
    __IO uint32_t EMR;
    __IO uint32_t RTSR;
    __IO uint32_t FTSR;
    __IO uint32_t SWIER;
    __IO uint32_t PR;
} EXTI_TypeDef;

#define EXTI    ((EXTI_TypeDef *) EXTI_BASE)

/*****************************************************************************
 *                              USART
 *****************************************************************************/
typedef struct
{
    __IO uint32_t SR;
    __IO uint32_t DR;
    __IO uint32_t BRR;
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t CR3;
    __IO uint32_t GTPR;
} USART_TypeDef;

#define USART1  ((USART_TypeDef *) USART1_BASE)
#define USART2  ((USART_TypeDef *) USART2_BASE)

#define USART_SR_PE         (1UL << 0)
#define USART_SR_FE         (1UL << 1)
#define USART_SR_NE         (1UL << 2)
#define USART_SR_ORE        (1UL << 3)
#define USART_SR_IDLE       (1UL << 4)
#define USART_SR_RXNE       (1UL << 5)
#define USART_SR_TC         (1UL << 6)
#define USART_SR_TXE        (1UL << 7)

#define USART_CR1_SBK       (1UL << 0)
#define USART_CR1_RWU       (1UL << 1)
#define USART_CR1_RE        (1UL << 2)
#define USART_CR1_TE        (1UL << 3)
#define USART_CR1_IDLEIE    (1UL << 4)
#define USART_CR1_RXNEIE    (1UL << 5)
#define USART_CR1_TCIE      (1UL << 6)
#define USART_CR1_TXEIE     (1UL << 7)
#define USART_CR1_PEIE      (1UL << 8)
#define USART_CR1_PS        (1UL << 9)
#define USART_CR1_PCE       (1UL << 10)
#define USART_CR1_M         (1UL << 12)
#define USART_CR1_UE        (1UL << 13)

#define USART_CR2_STOP      (3UL << 12)

/*****************************************************************************
 *                              SPI
 *****************************************************************************/
typedef struct
{
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t SR;
    __IO uint32_t DR;
    __IO uint32_t CRCPR;
    __IO uint32_t RXCRCR;
    __IO uint32_t TXCRCR;
    __IO uint32_t I2SCFGR;
    __IO uint32_t I2SPR;
} SPI_TypeDef;

#define SPI1    ((SPI_TypeDef *) SPI1_BASE)

#define SPI_CR1_CPHA        (1UL << 0)
#define SPI_CR1_CPOL        (1UL << 1)
#define SPI_CR1_MSTR        (1UL << 2)
#define SPI_CR1_BR          (7UL << 3)
#define SPI_CR1_SPE         (1UL << 6)
#define SPI_CR1_LSBFIRST    (1UL << 7)
#define SPI_CR1_SSI         (1UL << 8)
#define SPI_CR1_SSM         (1UL << 9)
#define SPI_CR1_RXONLY      (1UL << 10)
#define SPI_CR1_DFF         (1UL << 11)
#define SPI_CR1_CRCNEXT     (1UL << 12)
#define SPI_CR1_CRCEN       (1UL << 13)
#define SPI_CR1_BIDIOE      (1UL << 14)
#define SPI_CR1_BIDIMODE    (1UL << 15)

#define SPI_SR_RXNE         (1UL << 0)
#define SPI_SR_TXE          (1UL << 1)
#define SPI_SR_CHSIDE       (1UL << 2)
#define SPI_SR_UDR          (1UL << 3)
#define SPI_SR_CRCERR       (1UL << 4)
#define SPI_SR_MODF         (1UL << 5)
#define SPI_SR_OVR          (1UL << 6)
#define SPI_SR_BSY          (1UL << 7)

/*****************************************************************************
 *                              I2C
 *****************************************************************************/
typedef struct
{
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t OAR1;
    __IO uint32_t OAR2;
    __IO uint32_t DR;
    __IO uint32_t SR1;
    __IO uint32_t SR2;
    __IO uint32_t CCR;
    __IO uint32_t TRISE;
} I2C_TypeDef;

#define I2C1    ((I2C_TypeDef *) I2C1_BASE)

#define I2C_CR1_PE          (1UL << 0)
#define I2C_CR1_START       (1UL << 8)
#define I2C_CR1_STOP        (1UL << 9)
#define I2C_CR1_ACK         (1UL << 10)
#define I2C_CR1_SWRST       (1UL << 15)

#define I2C_SR1_SB          (1UL << 0)
#define I2C_SR1_ADDR        (1UL << 1)
#define I2C_SR1_BTF         (1UL << 2)
#define I2C_SR1_RXNE        (1UL << 6)
#define I2C_SR1_TXE         (1UL << 7)
#define I2C_SR1_AF          (1UL << 10)

#define I2C_SR2_MSL         (1UL << 0)
#define I2C_SR2_BUSY        (1UL << 1)
#define I2C_SR2_TRA         (1UL << 2)

/*****************************************************************************
 *                          TIMERS (TIM1 advanced, TIM2/TIM3 general-purpose)
 *
 * NOTE: For TIM2/TIM3, RCR and BDTR are reserved (not implemented in
 * silicon) but the offsets are kept identical to TIM1 for a single
 * unified struct, same as the manufacturer's own memory map gaps.
 *****************************************************************************/
typedef struct
{
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t SMCR;
    __IO uint32_t DIER;
    __IO uint32_t SR;
    __IO uint32_t EGR;
    __IO uint32_t CCMR1;
    __IO uint32_t CCMR2;
    __IO uint32_t CCER;
    __IO uint32_t CNT;
    __IO uint32_t PSC;
    __IO uint32_t ARR;
    __IO uint32_t RCR;      /* TIM1 only; reserved on TIM2/TIM3 */
    __IO uint32_t CCR1;
    __IO uint32_t CCR2;
    __IO uint32_t CCR3;
    __IO uint32_t CCR4;
    __IO uint32_t BDTR;     /* TIM1 only; reserved on TIM2/TIM3 */
    __IO uint32_t DCR;
    __IO uint32_t DMAR;
} TIM_TypeDef;

#define TIM1    ((TIM_TypeDef *) TIM1_BASE)
#define TIM2    ((TIM_TypeDef *) TIM2_BASE)
#define TIM3    ((TIM_TypeDef *) TIM3_BASE)

#define TIM_CR1_CEN         (1UL << 0)
#define TIM_CR1_UDIS        (1UL << 1)
#define TIM_CR1_URS         (1UL << 2)
#define TIM_CR1_ARPE        (1UL << 7)

#define TIM_SR_UIF          (1UL << 0)
#define TIM_SR_CC1IF        (1UL << 1)
#define TIM_SR_CC2IF        (1UL << 2)
#define TIM_SR_CC3IF        (1UL << 3)
#define TIM_SR_CC4IF        (1UL << 4)

#define TIM_DIER_UIE        (1UL << 0)
#define TIM_DIER_CC1IE      (1UL << 1)
#define TIM_DIER_CC2IE      (1UL << 2)
#define TIM_DIER_CC3IE      (1UL << 3)
#define TIM_DIER_CC4IE      (1UL << 4)

#define TIM_CCER_CC1E       (1UL << 0)
#define TIM_CCER_CC1P       (1UL << 1)

#define TIM_BDTR_MOE        (1UL << 15)  /* TIM1 only */

/*****************************************************************************
 *                              ADC
 *****************************************************************************/
typedef struct
{
    __IO uint32_t SR;
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t SMPR1;
    __IO uint32_t SMPR2;
    __IO uint32_t JOFR1;
    __IO uint32_t JOFR2;
    __IO uint32_t JOFR3;
    __IO uint32_t JOFR4;
    __IO uint32_t HTR;
    __IO uint32_t LTR;
    __IO uint32_t SQR1;
    __IO uint32_t SQR2;
    __IO uint32_t SQR3;
    __IO uint32_t JSQR;
    __IO uint32_t JDR1;
    __IO uint32_t JDR2;
    __IO uint32_t JDR3;
    __IO uint32_t JDR4;
    __IO uint32_t DR;
} ADC_TypeDef;

#define ADC1    ((ADC_TypeDef *) ADC1_BASE)
#define ADC2    ((ADC_TypeDef *) ADC2_BASE)

#define ADC_SR_AWD          (1UL << 0)
#define ADC_SR_EOC          (1UL << 1)
#define ADC_SR_JEOC         (1UL << 2)
#define ADC_SR_JSTRT        (1UL << 3)
#define ADC_SR_STRT         (1UL << 4)

#define ADC_CR2_ADON        (1UL << 0)
#define ADC_CR2_CONT        (1UL << 1)
#define ADC_CR2_CAL         (1UL << 2)
#define ADC_CR2_RSTCAL      (1UL << 3)
#define ADC_CR2_EXTTRIG     (1UL << 20)
#define ADC_CR2_SWSTART     (1UL << 22)

/*****************************************************************************
 *                              DMA (DMA1, 7 channels)
 *****************************************************************************/
typedef struct
{
    __IO uint32_t CCR;
    __IO uint32_t CNDTR;
    __IO uint32_t CPAR;
    __IO uint32_t CMAR;
} DMA_Channel_TypeDef;

typedef struct
{
    __IO uint32_t ISR;
    __IO uint32_t IFCR;
} DMA_TypeDef;

#define DMA1            ((DMA_TypeDef *) DMA1_BASE)
#define DMA1_Channel1   ((DMA_Channel_TypeDef *) DMA1_Channel1_BASE)
#define DMA1_Channel2   ((DMA_Channel_TypeDef *) DMA1_Channel2_BASE)
#define DMA1_Channel3   ((DMA_Channel_TypeDef *) DMA1_Channel3_BASE)
#define DMA1_Channel4   ((DMA_Channel_TypeDef *) DMA1_Channel4_BASE)
#define DMA1_Channel5   ((DMA_Channel_TypeDef *) DMA1_Channel5_BASE)
#define DMA1_Channel6   ((DMA_Channel_TypeDef *) DMA1_Channel6_BASE)
#define DMA1_Channel7   ((DMA_Channel_TypeDef *) DMA1_Channel7_BASE)

#define DMA_CCR_EN          (1UL << 0)
#define DMA_CCR_TCIE        (1UL << 1)
#define DMA_CCR_HTIE        (1UL << 2)
#define DMA_CCR_TEIE        (1UL << 3)
#define DMA_CCR_DIR         (1UL << 4)
#define DMA_CCR_CIRC        (1UL << 5)
#define DMA_CCR_PINC        (1UL << 6)
#define DMA_CCR_MINC        (1UL << 7)
#define DMA_CCR_PSIZE       (3UL << 8)
#define DMA_CCR_MSIZE       (3UL << 10)
#define DMA_CCR_PL          (3UL << 12)
#define DMA_CCR_MEM2MEM     (1UL << 14)

/*****************************************************************************
 *                              PWR
 *****************************************************************************/
typedef struct
{
    __IO uint32_t CR;
    __IO uint32_t CSR;
} PWR_TypeDef;

#define PWR     ((PWR_TypeDef *) PWR_BASE)

#define PWR_CR_LPDS         (1UL << 0)
#define PWR_CR_PDDS         (1UL << 1)
#define PWR_CR_PVDE         (1UL << 4)

/*****************************************************************************
 *                              BKP (Backup registers)
 *****************************************************************************/
typedef struct
{
    uint32_t      RESERVED0;
    __IO uint32_t DR1;
    __IO uint32_t DR2;
    __IO uint32_t DR3;
    __IO uint32_t DR4;
    __IO uint32_t DR5;
    __IO uint32_t DR6;
    __IO uint32_t DR7;
    __IO uint32_t DR8;
    __IO uint32_t DR9;
    __IO uint32_t DR10;
    __IO uint32_t RTCCR;
    __IO uint32_t CR;
    __IO uint32_t CSR;
} BKP_TypeDef;

#define BKP     ((BKP_TypeDef *) BKP_BASE)

/*****************************************************************************
 *                              RTC
 *****************************************************************************/
typedef struct
{
    __IO uint32_t CRH;
    __IO uint32_t CRL;
    __IO uint32_t PRLH;
    __IO uint32_t PRLL;
    __IO uint32_t DIVH;
    __IO uint32_t DIVL;
    __IO uint32_t CNTH;
    __IO uint32_t CNTL;
    __IO uint32_t ALRH;
    __IO uint32_t ALRL;
} RTC_TypeDef;

#define RTC     ((RTC_TypeDef *) RTC_BASE)

/*****************************************************************************
 *                          IWDG / WWDG
 *****************************************************************************/
typedef struct
{
    __IO uint32_t KR;
    __IO uint32_t PR;
    __IO uint32_t RLR;
    __IO uint32_t SR;
} IWDG_TypeDef;

typedef struct
{
    __IO uint32_t CR;
    __IO uint32_t CFR;
    __IO uint32_t SR;
} WWDG_TypeDef;

#define IWDG    ((IWDG_TypeDef *) IWDG_BASE)
#define WWDG    ((WWDG_TypeDef *) WWDG_BASE)

/*****************************************************************************
 *                          FLASH INTERFACE
 *****************************************************************************/
typedef struct
{
    __IO uint32_t ACR;
    __IO uint32_t KEYR;
    __IO uint32_t OPTKEYR;
    __IO uint32_t SR;
    __IO uint32_t CR;
    __IO uint32_t AR;
    uint32_t      RESERVED0;
    __IO uint32_t OBR;
    __IO uint32_t WRPR;
} FLASH_TypeDef;

#define FLASH   ((FLASH_TypeDef *) FLASH_R_BASE)

#define FLASH_ACR_LATENCY   (0x7UL << 0)
#define FLASH_ACR_PRFTBE    (1UL << 4)

/*****************************************************************************
 *                              CRC
 *****************************************************************************/
typedef struct
{
    __IO uint32_t DR;
    __IO uint32_t IDR;
    __IO uint32_t CR;
} CRC_TypeDef;

#define CRC     ((CRC_TypeDef *) CRC_BASE)

/*****************************************************************************
 *                          IRQ NUMBERS (for NVIC) - low-density subset
 *****************************************************************************/
typedef enum
{
    WWDG_IRQn            = 0,
    PVD_IRQn             = 1,
    TAMPER_IRQn          = 2,
    RTC_IRQn             = 3,
    FLASH_IRQn           = 4,
    RCC_IRQn             = 5,
    EXTI0_IRQn           = 6,
    EXTI1_IRQn           = 7,
    EXTI2_IRQn           = 8,
    EXTI3_IRQn           = 9,
    EXTI4_IRQn           = 10,
    DMA1_Channel1_IRQn   = 11,
    DMA1_Channel2_IRQn   = 12,
    DMA1_Channel3_IRQn   = 13,
    DMA1_Channel4_IRQn   = 14,
    DMA1_Channel5_IRQn   = 15,
    DMA1_Channel6_IRQn   = 16,
    DMA1_Channel7_IRQn   = 17,
    ADC1_2_IRQn          = 18,
    EXTI9_5_IRQn         = 23,
    TIM1_BRK_IRQn        = 24,
    TIM1_UP_IRQn         = 25,
    TIM1_TRG_COM_IRQn    = 26,
    TIM1_CC_IRQn         = 27,
    TIM2_IRQn            = 28,
    TIM3_IRQn            = 29,
    I2C1_EV_IRQn         = 31,
    I2C1_ER_IRQn         = 32,
    SPI1_IRQn            = 35,
    USART1_IRQn          = 37,
    USART2_IRQn          = 38,
    EXTI15_10_IRQn       = 40,
    RTC_Alarm_IRQn       = 41
} IRQn_Type;

#endif /* __STM32F103C6XX_H */
