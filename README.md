
# End-to-End Cellular IoT Automation Controller (STM32F407, .NET WCF & Android)

> **Intellectual Property & Code Scope Notice:**  
> This repository showcases the hardware schematics, system architecture, database schema, communication protocols, runtime debug traces, and **a small, sanitized subset of source files** from a proprietary, commercial-grade IoT automation platform engineered entirely from scratch (June 2020 – 2021).  
> **To protect commercial intellectual property (IP), the vast majority of the codebase—including the flash partitioning engine, full AT-command state machines, JSON serialization/deserialization core, WCF server implementation, and production Android logic—has been intentionally omitted.** The included files represent only a small fraction of the system to demonstrate coding style, low-level driver design, and architectural patterns.

---

## 📋 Project Overview

An industrial-grade, 10-channel IoT automation and telemetry controller engineered end-to-end—spanning **custom multi-board schematic & PCB design, FreeRTOS-based embedded C firmware, a .NET WCF cloud broker with SQL Server persistence, and a multi-user Android client**.

Built for reliable remote switching and monitoring in environments with unstable power or intermittent cellular coverage, the system combines **multi-transport communication (GSM/GPRS/GPS, Wi-Fi, and Bluetooth SPP)**, **2500 Vrms opto-isolated I/O**, **high-impedance differential voltage sensing**, and **persistent flash-backed packet queuing**.

---

## 🏗️ End-to-End Data Flow & System Architecture

### Bidirectional Store-and-Forward Telemetry Pipeline
1. **Local Persistence First (Zero Data Loss):** Monitoring events and I/O state changes are never transmitted directly from volatile RAM. They are first committed to a dedicated **persistent queue partition** inside the `AT45DB321` SPI DataFlash.
2. **Reliable Cellular/Wi-Fi Uplink (`HTTP / JSON`):** When a GPRS or Wi-Fi session is established, queued packets are serialized into lightweight **JSON payloads** and transmitted over **HTTP** to the `.NET WCF` host service. Only after receiving a confirmed server acknowledgment (`HTTP 200 OK`) does the firmware advance the flash queue pointer and mark the packet as transmitted.
3. **Cloud Brokering (`SQL Server`):** The WCF service persists incoming hardware packets in SQL Server (`DEV_HIS` table) and holds them until an authorized Android client connects to fetch pending updates. Conversely, commands issued by the Android app are queued on the server and pulled by the hardware during its next connection window.

```mermaid 
flowchart TD
    subgraph Field_Hardware["Custom Hardware Platform - STM32F407ZGT6 and FreeRTOS"]
        MCU["STM32F407ZGT6 MCU - ARM Cortex-M4 at 168 MHz"]
        PWR["Dual MIC29302 LDOs 3.3V and 4.12V + Active OVP + 24V Power-Fail Detect"]
        AFE["Differential Voltage Sensing AFE - 4x560kOhm + Op-Amp to ADC1"]
        WIFI["ESP-12F Wi-Fi Daughterboard - USART2 + MCU Reset and Boot Control"]
        GSM["SIM808 Cellular, GPS and Bluetooth SPP - Level-Shifted UART4"]
        MEM["Dual AT45DB321 SPI DataFlash - Partitioned Storage and Outbound Queue"]
        IO["10x TLP281 Opto-Inputs 2500 Vrms and 10x Opto-Isolated Power Relays"]
        RTC["Battery-Backed RTC - 16MHz HSE + 32.768kHz LSE + NTP and GPS Sync"]

        PWR --> MCU
        AFE --> MCU
        WIFI <--> MCU
        GSM <--> MCU
        MEM <--> MCU
        MCU --> IO
        RTC <--> MCU
    end

    subgraph Cloud_Middleware["Cloud Backend - .NET WCF and SQL Server"]
        WCF["HTTP and JSON RESTful WCF Service"]
        DB["SQL Server Store-and-Forward Broker - DEV, DEV_DEV, DEV_HIS"]
        WCF <--> DB
    end

    subgraph Client_Layer["Mobile Application"]
        AND["Native Android Client - Field-Level Sync and RBAC"]
    end

    WIFI <-->|"HTTP / JSON"| WCF
    GSM <-->|"GPRS HTTP / SMS Fallback"| WCF
    AND <-->|"HTTP / JSON"| WCF
    AND <-.->|"Direct Local Control & Provisioning"| GSM
```

🔧 Hardware Engineering & Schematics


1. Core MCU & Dual-Bus Non-Volatile DataFlash

• Microcontroller (STM32F407ZGT6): 144-pin ARM Cortex-M4 running at 168 MHz with a 16 MHz HSE crystal, 32.768 kHz LSE crystal with battery-backed VRTC, and JTAG/SWD debug interface.
• Dual AT45DB321 DataFlash (64-Mbit Total): Connected across independent SPI1 and SPI2 buses for partitioned non-volatile storage (device settings, system logs, event history, outbound packet queues, and on-device binary site photos).

2. Power Integrity, Active OVP & Power-Fail Detection

• Input Protection: Protected by a 3A fuse (F1) and an active Over-Voltage Protection (OVP) clamp circuit (24V Zener + cutoff transistor QPrt) against industrial supply transients.
• Segregated High-Current LDOs (MIC29302AWU):
	• Digital Rail (3.3V): Dedicated low-noise rail for the MCU, optocouplers, and DataFlash ICs.
	• Cellular Burst Rail (4.12V): Dedicated high-current rail engineered to absorb 2A GSM transmit bursts without inducing voltage drops on the digital domain.
• Opto-Isolated Power-Fail Detection (MCU_PWR_DETECT): Monitors external 24V supply presence via a TLP281 optocoupler.

3. Multi-Connectivity (SIM808 Cellular/GPS/BT & ESP-12F Wi-Fi)

• Cellular, GNSS & Bluetooth (SIM808):
	• Custom discrete BJT bidirectional level shifters translating between SIM808's 2.8V (VDD_EXT) logic and STM32's 3.3V UART4.
	• Hardware lifecycle and power-control lines (GSM_PWRKEY, GSM_RESET, GSM_DTR, GSM_RI), GPS_OnePPS timing input, and ESD protection on the SIM interface.
• Pluggable Wi-Fi Daughterboard (ESP-12F): Modular RF daughterboard connected via USART2 with an antenna keep-out zone, Zener over-voltage protection, and transistor-switched RST and GPIO0 lines enabling MCU-controlled hardware resets and OTA firmware flashing.


4. Galvanically Isolated I/O & Differential Voltage Sensing

• 10× Opto-Isolated Digital Inputs (TLP281): Scaled via resistive dividers (10kΩ / 2.2kΩ) providing 2500 Vrms optical isolation between field wiring and MCU GPIOs.
• 10× Opto-Isolated Relay Outputs: Two-stage isolation (TLP281 optocoupler driving QA1–QA10 transistors) with SS36 Schottky flyback diodes and milled PCB creepage/clearance slots.
• High-Impedance Differential Voltage Sensing AFE: Measures line voltage across relay contacts (RLCom5 / RLCom6) via matched series resistor chains (4 × 560kΩ per leg) fed into an operational amplifier differential stage (UOA) and RC anti-aliasing filter prior to ADC1 sampling.

📊 Technical Specifications


Parameter	Specification
Microcontroller
	STMicroelectronics STM32F407ZGT6 (ARM Cortex-M4 @ 168 MHz, 1 MB Flash)
Power Supply
	12 VDC nominal (12–18 VDC range) with active OVP & power-fail detection
Digital Inputs
	5 to 10 channels (12–18 VDC), optically isolated (2500 Vrms)
Relay Outputs
	5 to 10 channels (NO / COM / NC), rated up to 10A @ 240VAC / 15A @ 125VAC / 10A @ 24VDC, max switching 32 Hz
Analog Sensing
	High-impedance differential voltage sensing (24V industrial range)
Cellular & GNSS
	Quad-band GSM/GPRS (850/900/1800/1900 MHz, Class 12/10, 85 kbps) + GPS (< 2.5m accuracy, 1PPS)
Local Wireless
	Wi-Fi 802.11 b/g/n (11–54 Mbps) + Bluetooth SPP (MAC-filtered hardware pairing)
Non-Volatile Memory
	Dual AT45DB321 SPI DataFlash (64-Mbit total, 528-byte page architecture)
Operating Temperature
	Industrial range: -40°C to +80°C
External Interfaces
	DB9 industrial I/O connector, screw terminals, SMA GSM/GPS antenna ports


💻 Software Architecture Highlights


1. Embedded Firmware (C / FreeRTOS / STM32 HAL)

• Two-Layer Flash Storage Architecture (AT45DBxxx + Partition Manager):
	• Low-Level HAL Driver (AT45DBxxx.c): Handles raw SPI transactions, JEDEC ID verification, bit-level status register polling (0xD7), and RTOS mutex/port locking.
	• High-Level Partitioning Layer (Omitted for IP): Divides the 528-byte DataFlash pages into logical partitions for system configuration, system logs, event history, and a pointer-managed FIFO packet queue that tracks read/write/ack indices across power cycles.
• Self-Cleaning Circular Ring Buffer & Keyword Parser:
	• Engineered a custom ring-buffer management algorithm tracking independent Read and Write pointers across asynchronous UART streams. Once target keywords or URC frames are matched and extracted, processed segments are actively scrubbed/cleaned from the buffer to prevent duplicate parsing or stale frame collisions.
• Deterministic RTOS Task Partitioning: High-priority I/O & bit-packed RTC schedule evaluation (333 ms tick), fast UART ring-buffer scanner (6 ms cycle), and statically allocated network/HTTP/NTP task (10 KB static stack) supervised by the Independent Watchdog (IWDG).
• Hardware-Enforced Bluetooth Security: Validates incoming Bluetooth SPP pairing/connection requests against user MAC addresses and RBAC flags stored in DataFlash before accepting RF sessions.

2. Cloud Middleware (.NET WCF & SQL Server)

• Store-and-Forward Asynchronous Broker: Unified endpoint modeling (DEV table distinguishing hardware vs. mobile clients), many-to-many pairing (DEV_DEV), and delivery-tracked message queuing (DEV_HIS tracking Send Date SD, Delivery Date DD, and Delivery Flag DF).

3. Native Android Client (Java / SQLite)

• Granular Field-Level State Synchronization: Tracks per-subsystem sync timestamps and state flags (SYNCHRONIZE_DEVICE_WAIT_HW, SYNCHRONIZED) in SQLite so only modified settings are transmitted over constrained cellular/SMS links.
• Page-Aligned Binary Image Transfer: Captures, resizes (144×132 = 19,008 bytes = 36 DataFlash pages), uploads, and retrieves site installation photos directly from the controller's AT45DB321 flash memory in 264-byte chunks.
• Role-Based Access Control (RBAC): Supports Admin, Manager, Execute, and Monitor roles bound to user phone numbers and device IMEIs.

⚖️ Engineering Trade-Offs & Current Limitations

To maintain full technical transparency regarding the current prototype revision:
• Power Management & Low-Power Modes: Hardware provisions for battery telemetry (AT+CBC) and modem sleep control (GSM_DTR) are wired and monitored in firmware; however, aggressive MCU/modem deep-sleep duty cycling is not yet implemented in production firmware. The controller currently remains active to prioritize immediate command responsiveness and continuous polling, with full low-power sleep scheduling planned for the next firmware revision.
• MicroSD Interface: While the PCB includes a physical MicroSD slot footprint, all non-volatile storage in the current firmware revision is implemented exclusively on the dual AT45DB321 SPI DataFlash chips.

📂 Repository Structure


🔧 Hardware Engineering & Schematics


1. Core MCU & Dual-Bus Non-Volatile DataFlash

• Microcontroller (STM32F407ZGT6): 144-pin ARM Cortex-M4 running at 168 MHz with a 16 MHz HSE crystal, 32.768 kHz LSE crystal with battery-backed VRTC, and JTAG/SWD debug interface.
• Dual AT45DB321 DataFlash (64-Mbit Total): Connected across independent SPI1 and SPI2 buses for partitioned non-volatile storage (device settings, system logs, event history, outbound packet queues, and on-device binary site photos).

2. Power Integrity, Active OVP & Power-Fail Detection

• Input Protection: Protected by a 3A fuse (F1) and an active Over-Voltage Protection (OVP) clamp circuit (24V Zener + cutoff transistor QPrt) against industrial supply transients.
• Segregated High-Current LDOs (MIC29302AWU):
	• Digital Rail (3.3V): Dedicated low-noise rail for the MCU, optocouplers, and DataFlash ICs.
	• Cellular Burst Rail (4.12V): Dedicated high-current rail engineered to absorb 2A GSM transmit bursts without inducing voltage drops on the digital domain.
• Opto-Isolated Power-Fail Detection (MCU_PWR_DETECT): Monitors external 24V supply presence via a TLP281 optocoupler.

3. Multi-Connectivity (SIM808 Cellular/GPS/BT & ESP-12F Wi-Fi)

• Cellular, GNSS & Bluetooth (SIM808):
	• Custom discrete BJT bidirectional level shifters translating between SIM808's 2.8V (VDD_EXT) logic and STM32's 3.3V UART4.
	• Hardware lifecycle and power-control lines (GSM_PWRKEY, GSM_RESET, GSM_DTR, GSM_RI), GPS_OnePPS timing input, and ESD protection on the SIM interface.
• Pluggable Wi-Fi Daughterboard (ESP-12F): Modular RF daughterboard connected via USART2 with an antenna keep-out zone, Zener over-voltage protection, and transistor-switched RST and GPIO0 lines enabling MCU-controlled hardware resets and OTA firmware flashing.


4. Galvanically Isolated I/O & Differential Voltage Sensing

• 10× Opto-Isolated Digital Inputs (TLP281): Scaled via resistive dividers (10kΩ / 2.2kΩ) providing 2500 Vrms optical isolation between field wiring and MCU GPIOs.
• 10× Opto-Isolated Relay Outputs: Two-stage isolation (TLP281 optocoupler driving QA1–QA10 transistors) with SS36 Schottky flyback diodes and milled PCB creepage/clearance slots.
• High-Impedance Differential Voltage Sensing AFE: Measures line voltage across relay contacts (RLCom5 / RLCom6) via matched series resistor chains (4 × 560kΩ per leg) fed into an operational amplifier differential stage (UOA) and RC anti-aliasing filter prior to ADC1 sampling.

📊 Technical Specifications


Parameter	Specification
Microcontroller
	STMicroelectronics STM32F407ZGT6 (ARM Cortex-M4 @ 168 MHz, 1 MB Flash)
Power Supply
	12 VDC nominal (12–18 VDC range) with active OVP & power-fail detection
Digital Inputs
	5 to 10 channels (12–18 VDC), optically isolated (2500 Vrms)
Relay Outputs
	5 to 10 channels (NO / COM / NC), rated up to 10A @ 240VAC / 15A @ 125VAC / 10A @ 24VDC, max switching 32 Hz
Analog Sensing
	High-impedance differential voltage sensing (24V industrial range)
Cellular & GNSS
	Quad-band GSM/GPRS (850/900/1800/1900 MHz, Class 12/10, 85 kbps) + GPS (< 2.5m accuracy, 1PPS)
Local Wireless
	Wi-Fi 802.11 b/g/n (11–54 Mbps) + Bluetooth SPP (MAC-filtered hardware pairing)
Non-Volatile Memory
	Dual AT45DB321 SPI DataFlash (64-Mbit total, 528-byte page architecture)
Operating Temperature
	Industrial range: -40°C to +80°C
External Interfaces
	DB9 industrial I/O connector, screw terminals, SMA GSM/GPS antenna ports


💻 Software Architecture Highlights


1. Embedded Firmware (C / FreeRTOS / STM32 HAL)

• Two-Layer Flash Storage Architecture (AT45DBxxx + Partition Manager):
	• Low-Level HAL Driver (AT45DBxxx.c): Handles raw SPI transactions, JEDEC ID verification, bit-level status register polling (0xD7), and RTOS mutex/port locking.
	• High-Level Partitioning Layer (Omitted for IP): Divides the 528-byte DataFlash pages into logical partitions for system configuration, system logs, event history, and a pointer-managed FIFO packet queue that tracks read/write/ack indices across power cycles.
• Self-Cleaning Circular Ring Buffer & Keyword Parser:
	• Engineered a custom ring-buffer management algorithm tracking independent Read and Write pointers across asynchronous UART streams. Once target keywords or URC frames are matched and extracted, processed segments are actively scrubbed/cleaned from the buffer to prevent duplicate parsing or stale frame collisions.
• Deterministic RTOS Task Partitioning: High-priority I/O & bit-packed RTC schedule evaluation (333 ms tick), fast UART ring-buffer scanner (6 ms cycle), and statically allocated network/HTTP/NTP task (10 KB static stack) supervised by the Independent Watchdog (IWDG).
• Hardware-Enforced Bluetooth Security: Validates incoming Bluetooth SPP pairing/connection requests against user MAC addresses and RBAC flags stored in DataFlash before accepting RF sessions.

2. Cloud Middleware (.NET WCF & SQL Server)

• Store-and-Forward Asynchronous Broker: Unified endpoint modeling (DEV table distinguishing hardware vs. mobile clients), many-to-many pairing (DEV_DEV), and delivery-tracked message queuing (DEV_HIS tracking Send Date SD, Delivery Date DD, and Delivery Flag DF).

3. Native Android Client (Java / SQLite)

• Granular Field-Level State Synchronization: Tracks per-subsystem sync timestamps and state flags (SYNCHRONIZE_DEVICE_WAIT_HW, SYNCHRONIZED) in SQLite so only modified settings are transmitted over constrained cellular/SMS links.
• Page-Aligned Binary Image Transfer: Captures, resizes (144×132 = 19,008 bytes = 36 DataFlash pages), uploads, and retrieves site installation photos directly from the controller's AT45DB321 flash memory in 264-byte chunks.
• Role-Based Access Control (RBAC): Supports Admin, Manager, Execute, and Monitor roles bound to user phone numbers and device IMEIs.

⚖️ Engineering Trade-Offs & Current Limitations

To maintain full technical transparency regarding the current prototype revision:
• Power Management & Low-Power Modes: Hardware provisions for battery telemetry (AT+CBC) and modem sleep control (GSM_DTR) are wired and monitored in firmware; however, aggressive MCU/modem deep-sleep duty cycling is not yet implemented in production firmware. The controller currently remains active to prioritize immediate command responsiveness and continuous polling, with full low-power sleep scheduling planned for the next firmware revision.
• MicroSD Interface: While the PCB includes a physical MicroSD slot footprint, all non-volatile storage in the current firmware revision is implemented exclusively on the dual AT45DB321 SPI DataFlash chips.

📂 Repository Structure


``` 
├── docs/
│   ├── schematics/                   # MCU, Power/OVP, SIM808, Wi-Fi Daughterboard, Isolated I/O & AFE
│   ├── architecture/                 # SQL Server Store-and-Forward schema & system diagrams
│   ├── hardware/                     # Redacted photos of assembled PCB & industrial enclosure
│   ├── android-ui/                   # Sanitized screenshots of mobile dashboard, scheduler & RBAC
│   └── logs/                         # Sanitized runtime UART debug & HTTP/NTP traces
├── firmware-samples/                 # Selected sanitized C/FreeRTOS snippets (subset of full codebase)
│   ├── rtos/                         # FreeRTOS task scheduling & IWDG supervision
│   ├── drivers/                      # Low-level AT45DB321 SPI driver & SIM808 AT interface
│   └── control/                      # Bit-packed RTC scheduler & isolated GPIO state logic
└── android-samples/                  # Selected sanitized Android snippets (subset of full codebase)
    ├── db/                           # Field-level sync SQLite model & hex protocol definitions
    └── ui-adapters/                  # Multi-device management, RBAC & chunked image transfer UI
```

