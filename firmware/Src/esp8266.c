#include"esp8266.h"

volatile char esp_buf[512];
volatile uint16_t i=0;

static inline void __enable_irq(void)
{
    __asm volatile ("cpsie i" : : : "memory");
}

static inline void __disable_irq(void)
{
    __asm volatile ("cpsid i" : : : "memory");
}

void uart_configure(void){
	UART_Config_t uart;
	uart.UARTx=UART1;
	uart.GPIOx=GPIOA;
	uart.TX_PIN=9;
	uart.RX_PIN=10;
	uart.Baud_rate=115200;
	 UART_INITI(&uart);
     UART1->CR1 |= (1 << 5);   // /* Enable RX Interrupt */
     NVIC_EnableIRQ(USART1_IRQn);/* USART1 IRQ Enable */
     __enable_irq();
}

void uart2_configure(void)
{
    UART_Config_t uart;
    uart.UARTx = UART2;
    uart.GPIOx = GPIOA;
    uart.TX_PIN = 2;
    uart.RX_PIN = 3;
    uart.Baud_rate = 115200;
    UART_INITI(&uart);
}

void USART1_IRQHandler(void)
{
    if(UART1->SR & (1 << 5))
    {
        char c = UART1->DR;
        if(i < (sizeof(esp_buf) - 1)){
        	esp_buf[i++]=c;
        	esp_buf[i]='\0';
        }
        while(!(UART2->SR & (1 << 7)));
        UART2->DR = c;
    }
}

void ESP_SendString(char *str, uint16_t wait_sec){
	__disable_irq();
	i=0;
	esp_buf[0]='\0';
	__enable_irq();

	String_print(UART1, str);
	if(wait_sec > 0)
		delay_ms(wait_sec);
}

uint8_t ESP_WaitForResponse(const char *expected, uint32_t timeout_ms)
{
    uint32_t start = millis();
    while((millis() - start) < timeout_ms)
    {
        if(strstr((char*)esp_buf, expected) != NULL)
            return 1;
        if(strstr((char*)esp_buf, "ERROR") != NULL || strstr((char*)esp_buf, "FAIL") != NULL || strstr((char*)esp_buf, "CLOSED") != NULL)
            return 0;
    }
    return 0; // Timeout
}

void ESP8266_ConnectWiFi(void)
{
    ESP_SendString("AT\r\n", 2000);
    ESP_SendString("AT+CWMODE=1\r\n", 2000);
    ESP_SendString("AT+CWJAP=\"YOUR_WIFI_SSID\",\"YOUR_WIFI_PASSWORD\"\r\n", 15000);
    ESP_SendString("AT+CIPDNS_CUR=1,\"8.8.8.8\",\"1.1.1.1\"\r\n", 1000);
    ESP_SendString("AT+CIFSR\r\n", 3000);
}

void sendToCloud(float Temperature,uint32_t Pressure,uint32_t Humidity,float Current,float gas,uint8_t Motor_fault,uint8_t Toxic_Gas, uint8_t High_Temp, float vib)
{
    char post_data[180];
    char http_req[512];
    char cmd[32];

    sprintf(post_data,
            "value1=%.1f&value2=%lu&value3=%lu&value4=%.2f&value5=%.2f&value6=%u&value7=%u&value8=%u&value9=%.2f",
            Temperature,Pressure,Humidity,Current,gas,Motor_fault,Toxic_Gas,High_Temp,vib);

    sprintf(http_req,
        "POST /4930/post_value.php HTTP/1.1\r\n"
        "Host: iotcloud22.in\r\n"
        "Content-Type: application/x-www-form-urlencoded\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        (int)strlen(post_data),
        post_data);

    sprintf(cmd,
            "AT+CIPSEND=%d\r\n",
            (int)strlen(http_req));

    // Connect using direct IP to bypass DNS Fail
    ESP_SendString("AT+CIPSTART=\"TCP\",\"YOUR_SERVER_IP\",80\r\n", 0);

    if(!ESP_WaitForResponse("CONNECT", 4000) && !strstr((char*)esp_buf, "ALREADY CONNECTED"))
    {
        ESP_SendString("AT+CIPCLOSE\r\n", 200);
        return;
    }

    ESP_SendString(cmd, 0);

    if(!ESP_WaitForResponse(">", 3000))
    {
        ESP_SendString("AT+CIPCLOSE\r\n", 200);
        return;
    }

    ESP_SendString(http_req, 0);

    ESP_WaitForResponse("SEND OK", 5000);

    ESP_SendString("AT+CIPCLOSE\r\n", 200);
}

uint8_t WiFi_Status(void){
	ESP_SendString("AT+CIPSTATUS\r\n", 500);
	if(strstr((char*)esp_buf, "STATUS:2") || strstr((char*)esp_buf, "STATUS:3") || strstr((char*)esp_buf, "STATUS:4"))
	{
		return 1;
	}
	return 0;
}
