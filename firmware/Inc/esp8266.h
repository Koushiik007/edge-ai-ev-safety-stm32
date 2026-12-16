/*
 * esp8266.h
 *
 *  Created on: 31-Aug-2026
 *      Author: NarenTech
 */

#ifndef ESP8266_H_
#define ESP8266_H_


#include"uart.h"
#include"sysclk.h"
#include"stdio.h"
#include"String.h"
#include"stm32f103.h"
void uart_configure(void);
void uart2_configure(void);
void USART1_IRQHandler(void);
void ESP_SendString(char *str, uint16_t wait_sec);
uint8_t ESP_WaitForResponse(const char *expected, uint32_t timeout_ms);
void sendToCloud(float Temperature,uint32_t Pressure,uint32_t Humidity,float Current,float gas,uint8_t Motor_fault,uint8_t Toxic_Gas, uint8_t High_Temp, float vib);
uint8_t WiFi_Status(void);
void ESP8266_ConnectWiFi(void);

#endif /* ESP8266_H_ */
