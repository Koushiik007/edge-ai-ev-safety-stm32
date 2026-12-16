# STM32 Bare-Metal Firmware (`firmware/`)

Target MCU: **`STM32F103C6Tx`** (`72 MHz` ARM Cortex-M3, direct register-level Embedded C — zero HAL/CMSIS runtime overhead)

## Included Files (`Src/`, `Inc/`, `Startup/`, Project Config)

| Path | Purpose |
| :--- | :--- |
| `Src/main.c` | System initialization, 5-sensor polling loop, vibration averaging, Safety FSM & relay/LCD/cloud orchestration |
| `Src/sysclk.c`, `Inc/sysclk.h` | `72 MHz` HSE + PLL x9 clock setup, `SysTick` `1 ms` tick (`millis()`), `delay_ms()`, `delay_us()` |
| `Src/I2C.c`, `Inc/I2C.h` | `100 kHz` I2C1 driver, bus-clear / `SWRST` recovery, and `I2C_Scan()` diagnostic scanner |
| `Src/ADC.c`, `Inc/ADC.h` | 12-bit `ADC1` initialization, 50-sample `MQ-2` averaging (`PA0`), 100-sample `ACS712-05B` current (`PA4`) |
| `Src/ADXL345.c`, `Inc/ADXL345.h` | `ADXL345` (`0x53`) `800 Hz`, `±4g` tri-axial accelerometer driver |
| `Src/BMP180.c`, `Inc/BMP180.h` | `BMP180` (`0x77`) EEPROM calibration & temperature/pressure calculation |
| `Src/DHT11.c`, `Inc/DHT11.h` | `PA1` single-wire humidity driver with checksum verification |
| `Src/LCD_I2C.c`, `Inc/LCD_I2C.h` | `16x2` character LCD (`PCF8574` I2C backpack at `0x27`) driver |
| `Src/UART.c`, `Inc/UART.h` | `USART1` (`72 MHz`) & `USART2` (`36 MHz`) register-level UART driver |
| `Src/esp8266.c`, `Inc/esp8266.h` | `USART1_IRQHandler` AT-command driver & HTTP `POST` telemetry upload (`YOUR_WIFI_SSID` / `YOUR_SERVER_IP` placeholders) |
| `Src/syscalls.c`, `Src/sysmem.c` | STM32CubeIDE newlib system stubs |
| `Inc/stm32f103.h`, `Inc/stm32f103c6xx.h` | Self-contained STM32F103 register & NVIC definitions |
| `Startup/startup_stm32f103c6tx.s` | STM32F103C6Tx vector table & `Reset_Handler` GCC startup assembly |
| `STM32F103C6TX_FLASH.ld` | GCC Flash (`32 KB`) / RAM (`10 KB`) linker script |
| `.project`, `.cproject` | Complete STM32CubeIDE project & GCC build configuration (`-u _printf_float`, Debug/Release) |

## Importing in STM32CubeIDE

1. Clone this repository and open **STM32CubeIDE** -> **File -> Open Projects from File System...** -> select the `firmware/` directory.
2. Update `"YOUR_WIFI_SSID"`, `"YOUR_WIFI_PASSWORD"`, and `"YOUR_SERVER_IP"` in `Src/esp8266.c` before flashing.
