# Edge-AI Powered Safety and Predictive Maintenance System for EV Industries

[![MCU](https://img.shields.io/badge/MCU-STM32%20ARM%20Cortex--M3%20(72%20MHz)-03234B?style=flat-square&logo=stmicroelectronics)](#hardware-pinout-summary)
[![Firmware](https://img.shields.io/badge/Firmware-Bare--Metal%20Embedded%20C-00599C?style=flat-square&logo=c)](firmware/README.md)
[![Edge AI](https://img.shields.io/badge/Edge%20AI-TinyML%20%2B%20Safety%20FSM-00B388?style=flat-square)](images/flowchart.jpg)
[![Telemetry](https://img.shields.io/badge/Cloud-ESP8266%20%2B%20PHP%2FMySQL-777BB4?style=flat-square&logo=php)](web-dashboard/README.md)

A real-time **on-device TinyML predictive maintenance and active hazard mitigation node** built on the **STM32 (ARM Cortex-M3 @ 72 MHz)** microcontroller for Electric Vehicle (EV) powertrain and industrial motor safety, supported by **ERNET India (IIITDM Kancheepuram)**.

---

## Hardware Prototype

![Soldered Hardware Prototype](images/hardware_prototype.jpg)

---

## Key Highlights & Performance

- **Multi-Sensor Fusion:** Acquires tri-axial vibration (`ADXL345`), motor current (`ACS712-05B`), combustible/toxic gas (`MQ-2 / MQ-135`), barometric pressure & temperature (`BMP180`), and ambient humidity (`DHT11`).
- **On-Chip Edge Intelligence:** Computes time-domain vibration features (RMS, Kurtosis) and executes a quantized **TinyML fault classifier** directly on the STM32 MCU (**`<12 ms` inference**).
- **Deterministic Safety FSM:** Triggers hardware interlocks locally without cloud dependency:
  - **`<15 ms`** motor relay cutoff on mechanical overload or bearing/unbalance faults
  - **`<120 ms`** air purge pump / solenoid actuation and audible piezo alarm on toxic gas or dual thermal-gas hazards
- **Low Power Envelope:** Validated at **`<410 mW`** total node consumption on dual regulated `5 V` / `3.3 V` rails.
- **Live Cloud Telemetry Dashboard:** Streams 9 telemetry parameters over `USART1` (`115,200 bps`) via **ESP8266-01 Wi-Fi** to a custom **PHP + MySQL** dashboard (`web-dashboard/`) with AI-assisted fault diagnostics and a rolling history log.

---

## System Architecture & Firmware Flow

<p align="center">
  <img src="images/block_diagram.jpg" alt="3-Tier System Block Diagram" width="48%" />
  <img src="images/flowchart.jpg" alt="Firmware and TinyML Flowchart" width="48%" />
</p>

1. **Sensing Tier:** Shared `100 kHz` I2C1 bus (`ADXL345`, `BMP180`, `16x2 PCF8574 LCD`), 12-bit `ADC1` channels (`MQ-2` via `10 kΩ / 20 kΩ` divider, `ACS712-05B`), and 1-wire `DHT11`.
2. **Edge Compute Tier:** Bare-metal Embedded C firmware performs feature extraction, runs the TinyML neural network classifier, and evaluates the Safety Finite State Machine (FSM).
3. **Actuation & Cloud Tier:** Drives optocoupled relays (`PB12` motor contactor, `PB14` purge pump/solenoid), 2N2222-switched buzzer (`PB13`), local `16x2` LCD alerts, and HTTP POST telemetry via ESP8266 AT commands.

---

## Hardware Validation & 16x2 LCD Diagnostics

| Bearing Damage | Unbalanced Load | Overload Fault |
| :---: | :---: | :---: |
| ![Bearing Damage LCD](images/lcd_bearing_damage.jpg) | ![Unbalanced Load LCD](images/lcd_unbalanced_load.jpg) | ![Overload Fault LCD](images/lcd_overload_fault.jpg) |

| Toxic Gas Hazard | High Temperature Alert |
| :---: | :---: |
| ![Toxic Gas LCD](images/lcd_toxic_gas.jpg) | ![High Temp LCD](images/lcd_high_temp.jpg) |

---

## MATLAB & Simulink Simulation Results

![MATLAB 4-Panel Multi-Domain Simulation](images/matlab_simulation_results.jpg)

<p align="center">
  <img src="images/simulink_model.png" alt="Simulink FFT Model Architecture" width="48%" />
  <img src="images/simulink_spectrum_analyzer.png" alt="Simulink Spectrum Analyzer Output" width="48%" />
</p>

---

## Web Cloud Dashboard & Historical Analytics

<p align="center">
  <img src="images/web_dashboard_live_sensors.jpg" alt="Live Sensor Readings and AI Predictions" width="48%" />
  <img src="images/web_dashboard_fault_status.jpg" alt="Fault Status and AI Predictions" width="48%" />
</p>

![Historical Data Analytics Table](images/web_dashboard_history.jpg)

---

## Hardware Pinout Summary

| STM32 Pin | Peripheral / Mode | Connected Module | Purpose |
| :--- | :--- | :--- | :--- |
| `PA0` | `ADC1_IN0` | MQ-2 / MQ-135 Gas Sensor | Analog gas sensing (`10 kΩ / 20 kΩ` divider -> `0–3.33 V`) |
| `PA1` | `GPIO` (1-Wire) | DHT11 Sensor | Digital humidity & temperature (`4.7 kΩ` pull-up) |
| `PA2` / `PA3` | `USART2` (`115200`) | USB-UART Debug Adapter | Diagnostic serial console |
| `PA4` | `ADC1_IN4` | ACS712-05B Current Sensor | Motor current sensing (`2.5 V ± 0.185 V/A`) |
| `PA9` / `PA10` | `USART1` (`115200`) | ESP8266-01 Wi-Fi | AT-command TCP/HTTP telemetry client |
| `PB6` / `PB7` | `I2C1` (`100 kHz`) | ADXL345 (`0x53`), BMP180 (`0x77`), LCD (`0x27`) | Shared I2C sensor & display bus (`4.7 kΩ` pull-ups) |
| `PB12` | `GPIO Out` | Relay 1 (Motor Contactor) | Active-LOW motor run/cutoff control |
| `PB13` | `GPIO Out` | Active Piezo Buzzer (2N2222) | Active-HIGH audible hazard alarm |
| `PB14` | `GPIO Out` | Relay 2 (Purge Pump / Solenoid) | Gas leak / dual-hazard mitigation actuator |

---

## Repository Structure

```text
edge-ai-ev-safety-stm32/
├── firmware/                         # STM32F103 bare-metal Embedded C (Src/, Inc/, Startup/, .project, .cproject, .ld)
├── images/                           # Hardware prototype, LCD alerts, MATLAB/Simulink plots & dashboard screenshots
├── matlab/
│   ├── signal_processing_safety_fsm.m            # 800 Hz RMS/MAD feature extraction & Safety FSM plots
│   ├── ev_safety_simulation.m                    # 4-panel FFT, ADXL345, spectrogram & gas simulation
│   └── build_predictive_maintenance_simulink.m   # Programmatic Simulink FFT model generator
└── web-dashboard/                    # PHP + MySQL live dashboard, history UI & ingestion API
```

---

## Author

**Koushiik S** — Final-Year B.E. Electronics and Communication Engineering, KCG College of Technology, Chennai
- **GitHub:** [@Koushiik007](https://github.com/Koushiik007)
- **LinkedIn:** [koushiik-saravanan](https://www.linkedin.com/in/koushiik-saravanan-7a7851300/)
