#include <ADXL345.h>
#include"esp8266.h"
#include"BMP180.h"
#include"stdio.h"
#include"ADC.h"
#include"Math.h"
#include"DHT11.h"
#include"sysclk.h"
#include"LCD_I2C.h"
#include"String.h"
float vibration;
float temp,Gas, Amps;
uint32_t pressure;
uint8_t humidity=0;
uint8_t motor_running=0;
uint32_t motor_start_time=0;
uint32_t clear_gas_temp=0;
uint8_t motor_fault=0,toxic_gas=0,high_temp=0;
float get_vibration(void){
	float vib=0.0f;
	for(int i=0;i<50;i++){
	vib +=fabs(ADXL345_GetTotalAccel()-1.0f);
	delay_us(1250);   // 1/800 = 1.25ms
	}
return vib/50;
}
void GPIO_OUT_INITI(void){
    RCC->APB2ENR |= (1<<3);   // GPIOB clock enable

    // PB12 Output Push-Pull 50MHz
    GPIOB->CRH &= ~(0xF << 16);
    GPIOB->CRH |=  (0x3 << 16);

    // PB13 Output Push-Pull 50MHz
    GPIOB->CRH &= ~(0xF << 20);
    GPIOB->CRH |=  (0x3 << 20);

    // PB14 Output Push-Pull 50MHz
    GPIOB->CRH &= ~(0xF << 24);
    GPIOB->CRH |=  (0x3 << 24);

    GPIOB->ODR |=(1<<12);
    GPIOB->ODR &=~(1<<13);
    GPIOB->ODR &=~(1<<14);
}
int main(void)
{
	system_clock_set();//72MHZ
	uart_configure();
	 uart2_configure();
	 String_print(UART2,"initializing0.....");
	 ADC_configure();
	 I2C1_Init();
	 I2C_Scan();
	 LCD_Init();
	 LCD_String("Initialising.......");
	 BMP180_Init();
	 ADXL345_Init();
		GPIO_OUT_INITI();
		ESP8266_ConnectWiFi();
	delay_ms(5000);
	char buf1[150];
	uint8_t mpu_flag=0;
	int idx=0;
	String_print(UART2,"initializing1.....");
	delay_ms(1000);
	uint32_t last_on=0;

	char *line1="No Fault";char *line2="Normal";
	uint8_t t=0;
	LCD_Clear();
    while(1){
    	if(t){
        temp     = BMP180_GetTemperature();
    	}
    	else if(t==0){
    		t=1;
    	}

        pressure = BMP180_GetPressure();
    	Gas=Get_Gas();
    	Amps=ACS712_GetCurrent();
    	vibration=get_vibration();

    	static uint32_t last_dht=0;
    	if(millis()-last_dht>2000){
    	  humidity= DHT11_ReadHumidity();
    	  last_dht=millis();
    	}

    	if(!motor_running)
    	{

    	    if(vibration <= 0.60f && (millis()-last_on >= 20000)){
    	    	GPIOB->ODR &=~(1<<12); // TURN ON MOTOR
    	    	line1="No Motor Fault";
    	    	motor_fault=0;
    	    	motor_running=1;
    	    	motor_start_time=millis(); // Motor ON aana time - 2 second inrush delay starts now
    	    }
    	}
    	else // Motor running-la irukkum pothu
    	{
    	    if(vibration > 0.60f && vibration < 0.80f)
    	    {
    	    	GPIOB->ODR |=(1<<12); // TURN OFF MOTOR
    	    	line1="Bearing Damage";
    	    	motor_fault=1;
    	    	motor_running=0;
    	    	last_on=millis();
    	    }
    	    else if(vibration >= 0.80f)
    	    {
    	    	GPIOB->ODR |=(1<<12); // TURN OFF MOTOR
    	    	line1="Unbalanced Load";
    	    	motor_fault=2;
    	    	motor_running=0;
    	    	last_on=millis();
    	    }
    	    // Motor ON aana apram 2 second delay aagi thaan Amps fault check pannanum:
    	    else if((millis()-motor_start_time >= 2000) && (Amps >= 0.7f))
    	    {
    	    	GPIOB->ODR |=(1<<12); // TURN OFF MOTOR
    	    	line1="Overload Fault";
    	    	motor_fault=3;
    	    	motor_running=0;
    	    	last_on=millis();
    	    }
    	}

    	if(temp>40 && Gas>=80){
    		line2="Toxic,High Temp";
    		toxic_gas=1;
    		high_temp=1;
    		GPIOB->ODR &=~(1<<14);//TURN OFF valve
    	    GPIOB->ODR |=(1<<13);//turn on buzzer
    		clear_gas_temp=millis();
    	}
    	else if(temp>40){
    		line2="High Temp";
    		high_temp=1;
    		GPIOB->ODR |=(1<<13);//turn on buzzer
    		clear_gas_temp=millis();
    	}
    	else if(Gas>=80)
    	{
    	    GPIOB->ODR &=~(1<<14);//TURN OFF VALVE
    	    GPIOB->ODR |=(1<<13);//turn on buzzer
    	    line2="Toxic gas";
    	    toxic_gas=1;
    		clear_gas_temp=millis();
    	   }
    	else {
      		if(millis()-clear_gas_temp>=20000){
        		line2="Normal";
           		toxic_gas=0;
            	high_temp=0;
        		GPIOB->ODR |=(1<<14);//TURN ON valve
        	    GPIOB->ODR &=~(1<<13);//turn off buzzer
        		}
    	}

    		char lcd_line1[17];
    		char lcd_line2[17];
    		snprintf(lcd_line1, sizeof(lcd_line1), "%-16s", line1);
    		snprintf(lcd_line2, sizeof(lcd_line2), "%-16s", line2);

    	    LCD_SetCursor(0,0);
    	    LCD_String(lcd_line1);

    	    LCD_SetCursor(1,0);
    	    LCD_String(lcd_line2);


        sprintf(buf1,"Temp = %.1f C | Pressure = %lu Pa | Gas_sensor = %.2f |Vibration = %.2f | Humidity = %d %% | Current = %.2f A\r\n",temp,pressure,Gas,vibration,humidity,Amps);
        String_print(UART2, buf1);

      static uint32_t iot=0;
        if(millis()-iot>5000){
        	iot=millis();
    	if(WiFi_Status()==1){
    	sendToCloud(temp,pressure,humidity,Amps,Gas,motor_fault,toxic_gas,high_temp,vibration);
    	}
    	else ESP8266_ConnectWiFi();
        }

    }
}
