#ifndef STM32F103_H_
#define STM32F103_H_
#include"stdint.h"
#define GPIOA_BASE 0x40010800
#define GPIOB_BASE 0x40010C00
#define GPIOC_BASE 0x40011000
#define GPIOD_BASE 0x40011400
#define GPIOE_BASE 0x40011800
#define RCC_BASE 0x40021000
#define ADC1_BASE 0x40012400
#define ADC2_BASE 0x40012800
#define UART1_BASE 0x40013800
#define UART2_BASE 0x40004400
#define UART3_BASE 0x40004800
#define I2C1_BASE 0x40005400
#define I2C2_BASE 0x40005800
#define SPI1_BASE 0x40013000
#define SPI2_BASE 0x40003800
#define AFIO_BASE 0x40010000
#define EXTI_BASE 0x40010400
#define TIM1_BASE 0x40012C00
#define TIM2_BASE 0x40000000
#define TIM3_BASE 0x40000400
#define TIM4_BASE 0x40000800
#define DMA1_BASE 0x40020000
#define DMA1_CH1_BASE 0x40020008
#define DMA1_CH2_BASE 0x4002001C
#define DMA1_CH3_BASE 0x40020030
#define DMA1_CH4_BASE 0x40020044
#define DMA1_CH5_BASE 0x40020058
#define DMA1_CH6_BASE 0x4002006C
#define DMA1_CH7_BASE 0x40020080
#define PWR_BASE 0x40007000
#define IWDG_BASE 0x40003000
#define WWDG_BASE 0x40002C00
#define NVIC_BASE 0xE000E100
#define FLASH_ACR (*(volatile uint32_t*)0x40022000)

typedef struct
{
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
}SysTick_TypeDef;

#define SysTick ((SysTick_TypeDef*)0xE000E010)

//----------GPIO REGISTERS----------
typedef struct{
volatile uint32_t CRL;
volatile uint32_t CRH;
volatile uint32_t IDR;
volatile uint32_t ODR;
volatile uint32_t BSRR;   // added: atomic bit set/reset
volatile uint32_t BRR;    // added: atomic bit reset
volatile uint32_t LCKR;   // added: port config lock

}GPIO_Typedef;

//------------RCC REGISTERS--------
// NOTE: the old struct had a trailing "CRL" member which doesn't exist
// in the real RCC block - that was a bug. Real layout ends with BDCR/CSR.
typedef struct{
volatile uint32_t CR;
volatile uint32_t CFGR;
volatile uint32_t CIR;
volatile uint32_t APB2RSTR;
volatile uint32_t APB1RSTR;
volatile uint32_t AHBENR;
volatile uint32_t APB2ENR;
volatile uint32_t APB1ENR;
volatile uint32_t BDCR;   // added: backup domain control
volatile uint32_t CSR;    // added: control/status (reset flags)
}RCC_Typedef;


//-----------ADC REGISTERS------------
typedef struct{
volatile uint32_t SR;
volatile uint32_t CR1;
volatile uint32_t CR2;
volatile uint32_t SMPR1;
volatile uint32_t SMPR2;
volatile uint32_t JOFR1;
volatile uint32_t JOFR2;
volatile uint32_t JOFR3;
volatile uint32_t JOFR4;
volatile uint32_t HTR;
volatile uint32_t LTR;
volatile uint32_t SQR1;
volatile uint32_t SQR2;
volatile uint32_t SQR3;
volatile uint32_t JSQR;
volatile uint32_t JDR1;
volatile uint32_t JDR2;
volatile uint32_t JDR3;
volatile uint32_t JDR4;
volatile uint32_t DR;

}ADC_Typedef;

//--------UART REGISTERS---------
typedef struct{
volatile uint32_t SR;
volatile uint32_t DR;
volatile uint32_t BRR;
volatile uint32_t CR1;
volatile uint32_t CR2;
volatile uint32_t CR3;
volatile uint32_t GTPR;
}UART_Typedef;

//----------I2C REGISTERS---------
typedef struct{
volatile uint32_t CR1;
volatile uint32_t CR2;
volatile uint32_t OAR1;
volatile uint32_t OAR2;
volatile uint32_t DR;
volatile uint32_t SR1;
volatile uint32_t SR2;
volatile uint32_t CCR;
volatile uint32_t TRISE;
}I2C_Typedef;


//--------------SPI REGISTERS----------
typedef struct{
volatile uint32_t CR1;
volatile uint32_t CR2;
volatile uint32_t SR;
volatile uint32_t DR;
volatile uint32_t CRCPR;
volatile uint32_t RXCRCR;
volatile uint32_t TXCRCR;
volatile uint32_t I2SCFGR;
volatile uint32_t I2SPR;
}SPI_Typedef;

//------AFIO REGISTERS--------
typedef struct{
volatile uint32_t EVCR;
volatile uint32_t MAPR;
volatile uint32_t EXTICR1;
volatile uint32_t EXTICR2;
volatile uint32_t EXTICR3;
volatile uint32_t EXTICR4;
volatile uint32_t MAPR2;
}AFIO_Typedef;

//------EXTI REGISTERS (added)--------
typedef struct{
volatile uint32_t IMR;
volatile uint32_t EMR;
volatile uint32_t RTSR;
volatile uint32_t FTSR;
volatile uint32_t SWIER;
volatile uint32_t PR;
}EXTI_Typedef;

//------GENERAL PURPOSE TIMER REGISTERS (TIM2-TIM4) (added)--------
typedef struct{
volatile uint32_t CR1;
volatile uint32_t CR2;
volatile uint32_t SMCR;
volatile uint32_t DIER;
volatile uint32_t SR;
volatile uint32_t EGR;
volatile uint32_t CCMR1;
volatile uint32_t CCMR2;
volatile uint32_t CCER;
volatile uint32_t CNT;
volatile uint32_t PSC;
volatile uint32_t ARR;
volatile uint32_t RESERVED0;
volatile uint32_t CCR1;
volatile uint32_t CCR2;
volatile uint32_t CCR3;
volatile uint32_t CCR4;
volatile uint32_t RESERVED1;
volatile uint32_t DCR;
volatile uint32_t DMAR;
}TIM_Typedef;

//------ADVANCED TIMER TIM1 REGISTERS (added, has extra BDTR/repetition)--------
typedef struct{
volatile uint32_t CR1;
volatile uint32_t CR2;
volatile uint32_t SMCR;
volatile uint32_t DIER;
volatile uint32_t SR;
volatile uint32_t EGR;
volatile uint32_t CCMR1;
volatile uint32_t CCMR2;
volatile uint32_t CCER;
volatile uint32_t CNT;
volatile uint32_t PSC;
volatile uint32_t ARR;
volatile uint32_t RCR;
volatile uint32_t CCR1;
volatile uint32_t CCR2;
volatile uint32_t CCR3;
volatile uint32_t CCR4;
volatile uint32_t BDTR;
volatile uint32_t DCR;
volatile uint32_t DMAR;
}TIM1_Typedef;

//------DMA REGISTERS (added)--------
typedef struct{
volatile uint32_t ISR;
volatile uint32_t IFCR;
}DMA_Typedef;

typedef struct{
volatile uint32_t CCR;
volatile uint32_t CNDTR;
volatile uint32_t CPAR;
volatile uint32_t CMAR;
}DMA_Channel_Typedef;

//------PWR REGISTERS (added)--------
typedef struct{
volatile uint32_t CR;
volatile uint32_t CSR;
}PWR_Typedef;

//------IWDG REGISTERS (added)--------
typedef struct{
volatile uint32_t KR;
volatile uint32_t PR;
volatile uint32_t RLR;
volatile uint32_t SR;
}IWDG_Typedef;

//------WWDG REGISTERS (added)--------
typedef struct{
volatile uint32_t CR;
volatile uint32_t CFR;
volatile uint32_t SR;
}WWDG_Typedef;

//------NVIC REGISTERS (added, Cortex-M3 core peripheral)--------
typedef struct{
volatile uint32_t ISER[3];
uint32_t RESERVED0[29];
volatile uint32_t ICER[3];
uint32_t RESERVED1[29];
volatile uint32_t ISPR[3];
uint32_t RESERVED2[29];
volatile uint32_t ICPR[3];
uint32_t RESERVED3[29];
volatile uint32_t IABR[3];
uint32_t RESERVED4[61];
volatile uint8_t  IP[81];
uint32_t RESERVED5[684];
volatile uint32_t STIR;
}NVIC_Typedef;

#define GPIOA ((GPIO_Typedef*)GPIOA_BASE)
#define GPIOB ((GPIO_Typedef*)GPIOB_BASE)
#define GPIOC ((GPIO_Typedef*)GPIOC_BASE)
#define GPIOD ((GPIO_Typedef*)GPIOD_BASE)
#define GPIOE ((GPIO_Typedef*)GPIOE_BASE)
#define RCC ((RCC_Typedef*)RCC_BASE)
#define ADC1 ((ADC_Typedef*)ADC1_BASE)
#define ADC2 ((ADC_Typedef*)ADC2_BASE)
#define UART1 ((UART_Typedef*)UART1_BASE)
#define UART2 ((UART_Typedef*)UART2_BASE)
#define UART3 ((UART_Typedef*)UART3_BASE)
#define I2C1 ((I2C_Typedef*)I2C1_BASE)
#define I2C2 ((I2C_Typedef*)I2C2_BASE)
#define SPI1 ((SPI_Typedef*)SPI1_BASE)
#define SPI2 ((SPI_Typedef*)SPI2_BASE)
#define AFIO ((AFIO_Typedef*)AFIO_BASE)
#define EXTI ((EXTI_Typedef*)EXTI_BASE)
#define TIM1 ((TIM1_Typedef*)TIM1_BASE)
#define TIM2 ((TIM_Typedef*)TIM2_BASE)
#define TIM3 ((TIM_Typedef*)TIM3_BASE)
#define TIM4 ((TIM_Typedef*)TIM4_BASE)
#define DMA1 ((DMA_Typedef*)DMA1_BASE)
#define DMA1_Channel1 ((DMA_Channel_Typedef*)DMA1_CH1_BASE)
#define DMA1_Channel2 ((DMA_Channel_Typedef*)DMA1_CH2_BASE)
#define DMA1_Channel3 ((DMA_Channel_Typedef*)DMA1_CH3_BASE)
#define DMA1_Channel4 ((DMA_Channel_Typedef*)DMA1_CH4_BASE)
#define DMA1_Channel5 ((DMA_Channel_Typedef*)DMA1_CH5_BASE)
#define DMA1_Channel6 ((DMA_Channel_Typedef*)DMA1_CH6_BASE)
#define DMA1_Channel7 ((DMA_Channel_Typedef*)DMA1_CH7_BASE)
#define PWR ((PWR_Typedef*)PWR_BASE)
#define IWDG ((IWDG_Typedef*)IWDG_BASE)
#define WWDG ((WWDG_Typedef*)WWDG_BASE)
#define NVIC ((NVIC_Typedef*)NVIC_BASE)

//======================================================
// IRQn NUMBERS  (Cortex-M3 core exceptions + STM32F103
// medium-density peripheral interrupts, per RM0008 Table 63)
//======================================================
typedef enum{
    // ---- Cortex-M3 core exceptions ----
    NonMaskableInt_IRQn = -14,
    HardFault_IRQn      = -13,
    MemoryManagement_IRQn = -12,
    BusFault_IRQn       = -11,
    UsageFault_IRQn     = -10,
    SVCall_IRQn         = -5,
    DebugMonitor_IRQn   = -4,
    PendSV_IRQn         = -2,
    SysTick_IRQn        = -1,

    // ---- STM32F103 peripheral interrupts ----
    WWDG_IRQn           = 0,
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
    USB_HP_CAN1_TX_IRQn  = 19,
    USB_LP_CAN1_RX0_IRQn = 20,
    CAN1_RX1_IRQn        = 21,
    CAN1_SCE_IRQn        = 22,
    EXTI9_5_IRQn         = 23,
    TIM1_BRK_IRQn        = 24,
    TIM1_UP_IRQn         = 25,
    TIM1_TRG_COM_IRQn    = 26,
    TIM1_CC_IRQn         = 27,
    TIM2_IRQn            = 28,
    TIM3_IRQn            = 29,
    TIM4_IRQn            = 30,
    I2C1_EV_IRQn         = 31,
    I2C1_ER_IRQn         = 32,
    I2C2_EV_IRQn         = 33,
    I2C2_ER_IRQn         = 34,
    SPI1_IRQn            = 35,
    SPI2_IRQn            = 36,
    USART1_IRQn          = 37,
    USART2_IRQn          = 38,
    USART3_IRQn          = 39,
    EXTI15_10_IRQn       = 40,
    RTC_Alarm_IRQn       = 41,
    USBWakeUp_IRQn       = 42,
}IRQn_Type;

//======================================================
// NVIC helper functions (bare-metal, no CMSIS)
//======================================================
static inline void NVIC_EnableIRQ(IRQn_Type irq)
{
    if(irq >= 0)
        NVIC->ISER[irq >> 5] = (1UL << (irq & 0x1F));
}

static inline void NVIC_DisableIRQ(IRQn_Type irq)
{
    if(irq >= 0)
        NVIC->ICER[irq >> 5] = (1UL << (irq & 0x1F));
}

static inline void NVIC_SetPendingIRQ(IRQn_Type irq)
{
    if(irq >= 0)
        NVIC->ISPR[irq >> 5] = (1UL << (irq & 0x1F));
}

static inline void NVIC_ClearPendingIRQ(IRQn_Type irq)
{
    if(irq >= 0)
        NVIC->ICPR[irq >> 5] = (1UL << (irq & 0x1F));
}

static inline uint32_t NVIC_GetPendingIRQ(IRQn_Type irq)
{
    if(irq >= 0)
        return (NVIC->ISPR[irq >> 5] >> (irq & 0x1F)) & 1UL;
    return 0;
}

// STM32F103 uses 4 priority bits (16 levels), upper nibble of the byte
static inline void NVIC_SetPriority(IRQn_Type irq, uint32_t priority)
{
    if(irq >= 0)
        NVIC->IP[(uint32_t)irq] = (uint8_t)((priority << 4) & 0xF0);
}

static inline uint32_t NVIC_GetPriority(IRQn_Type irq)
{
    if(irq >= 0)
        return (uint32_t)(NVIC->IP[(uint32_t)irq] >> 4);
    return 0;
}

#endif
