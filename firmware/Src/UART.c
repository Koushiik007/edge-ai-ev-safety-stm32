#include"UART.h"
 void UART_INITI(UART_Config_t *cfg){
	 //CLOCK ENABLE
	 if(cfg->UARTx==UART1)RCC->APB2ENR |=(1<<14);
	 if(cfg->UARTx==UART2)RCC->APB1ENR |=(1<<17);
	 if(cfg->GPIOx==GPIOA)RCC->APB2ENR |=(1<<2);
	 if(cfg->GPIOx==GPIOB)RCC->APB2ENR |=(1<<3);


	 //GPIO CONFIGURATION
	 uint8_t tx=cfg->TX_PIN;
	 uint8_t rx=cfg->RX_PIN;
	 if(tx<8){
		 cfg->GPIOx->CRL &=~(0xF<<(4*tx));
		 cfg->GPIOx->CRL |=(11U<<(4*tx));//ALF push-pull 50HZ
	 }
	 else {
		 cfg->GPIOx->CRH &=~(0xF<<(4*(tx-8)));
		 cfg->GPIOx->CRH |=(11U<<(4*(tx-8)));//ALF push-pull 50HZ
	 }
	 if(rx<8){
	 		 cfg->GPIOx->CRL &=~(0xF<<(4*rx));
	 		 cfg->GPIOx->CRL |=(4U<<(4*rx));//floating input
	 	 }
	 else {
	 		 cfg->GPIOx->CRH &=~(0xF<<(4*(rx-8)));
	 		 cfg->GPIOx->CRH |=(4U<<(4*(rx-8)));//floating input
	 	 }
	 cfg->UARTx->CR1 |=((1<<3)|(1<<2));//TX,RX ENABLE
	 if(cfg->UARTx==UART1)cfg->UARTx->BRR=(72000000/cfg->Baud_rate);
	 else  cfg->UARTx->BRR=(36000000/cfg->Baud_rate);
	 cfg->UARTx->CR1 |=(1<<13);//UART ENABLE
 }
void UART_WRITE(UART_Typedef *UARTx, uint8_t data){
	while(!(UARTx->SR & (1<<7)));//WAIT UNTIL TRANSMIT DATA REGISTER EMPTY
	UARTx->DR=data;
}
uint8_t UART_READ(UART_Typedef *UARTx){
	while(!(UARTx->SR & (1<<5)));//WAIT UNTIL RECEIVE DATA REGISTER NOT EMPTY
	uint8_t data=UARTx->DR;
	return data;
}
void String_print(UART_Typedef *UARTx, char *data){
	while(*data){
		UART_WRITE(UARTx, *data++);
	}
}
