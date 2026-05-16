# CAN-Based-Automotive-Dashboard
# CAN-Based Automotive Dashboard

## Overview

This project is a CAN (Controller Area Network) based Automotive Dashboard system developed using Embedded C and PIC microcontrollers. The project demonstrates communication between multiple ECUs over the CAN protocol for real-time vehicle parameter monitoring.

The system is divided into three ECUs:

* **ECU1** → Reads and transmits Vehicle Speed and Gear Position
* **ECU2** → Reads and transmits RPM and Indicator Status
* **ECU3** → Receives all CAN messages and displays data on the CLCD dashboard

This project simulates how modern automotive systems exchange real-time data using CAN communication.

---

# Features

* CAN Bus communication between multiple ECUs
* Real-time vehicle parameter monitoring
* Speed sensing using ADC
* Gear position monitoring
* RPM monitoring
* Indicator status processing
* CLCD-based dashboard display
* Modular Embedded C implementation
* Interrupt-based CAN message handling

---

# Project Structure

```text
CAN-Based-Automotive-Dashboard/
│
├── ECU1.X/
│   ├── adc.c
│   ├── can.c
│   ├── ecu1_main.c
│   └── ...
│
├── ECU2.X/
│   ├── adc.c
│   ├── can.c
│   ├── ecu2_main.c
│   └── ...
│
├── ECU3.X/
│   ├── can.c
│   ├── clcd.c
│   ├── main.c
│   └── ...
│
└── README.md
```

---

# Technologies Used

* Embedded C
* MPLAB X IDE
* PIC Microcontroller
* CAN Protocol
* XC8 Compiler
* CLCD Display
* ADC
* Timers and Interrupts

---

# ECU Description

## ECU1

### Functionality

* Reads vehicle speed
* Reads gear position
* Transmits data over CAN Bus

### Modules Used

* ADC
* CAN
* Matrix Keypad
* Sensor Handling

---

## ECU2

### Functionality

* Reads RPM
* Processes indicator status
* Transmits data over CAN Bus

### Modules Used

* ADC
* CAN
* Digital Keypad
* SSD

---

## ECU3

### Functionality

* Receives CAN messages
* Displays Speed, Gear, RPM, and Indicators on CLCD
* Handles interrupt-based message processing

### Modules Used

* CAN
* CLCD
* Timer0
* Interrupts

---

# Working Principle

1. ECU1 reads Speed and Gear Position.
2. ECU2 reads RPM and Indicator Status.
3. Both ECUs transmit data using CAN protocol.
4. ECU3 receives all messages.
5. ECU3 processes the received data and updates the dashboard display.

---

# Applications

* Automotive Dashboard Systems
* Vehicle Monitoring Systems
* Embedded Networking Projects
* CAN Communication Learning
* Industrial Embedded Applications

---

# Learning Outcomes

* Understanding CAN communication
* Multi-ECU embedded system design
* Embedded C programming
* PIC microcontroller peripheral interfacing
* Interrupt handling
* Real-time data processing

---

# Author

## C. Sainath

Embedded Systems Enthusiast

GitHub: [https://github.com/sainath243](https://github.com/sainath243)

---

# Future Improvements

* Add fault detection system
* Implement data logging
* Add TFT display support
* Wireless diagnostics integration
* Real-time sensor simulation
* Advanced dashboard UI

---

# License

This project is developed for learning and educational purposes.
