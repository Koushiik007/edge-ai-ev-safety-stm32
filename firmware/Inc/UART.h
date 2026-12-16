#ifndef UART_H_
#define UART_H_

#include"stm32f103.h"
#include"sysclk.h"
#include"stdint.h"

typedef struct{
	UART_Typedef *UARTx;
	GPIO_Typedef *GPIOx;
	uint8_t TX_PIN;
	uint8_t RX_PIN;
	uint32_t Baud_rate;
}UART_Config_t;
void UART_INITI(UART_Config_t *cfg);
void UART_WRITE(UART_Typedef *UARTx, uint8_t data);
uint8_t UART_READ(UART_Typedef *UARTx);
void String_print(UART_Typedef *UARTx, char *data);


#endif /* UART_H_ */
