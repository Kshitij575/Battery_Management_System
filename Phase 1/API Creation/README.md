BMS Project – Custom NTC API

1. Overview
This module implements a custom API for NTC thermistor-based temperature monitoring using the STM32F407 microcontroller.

The API is designed to make temperature monitoring code modular, reusable, and easy to integrate into the main application and RTOS tasks.

2. Project Folder Structure

BMS_Project/
│
├── Core/
│   ├── Inc/
│   └── Src/
│       └── main.c
│
└── BMS_API/
    ├── Inc/
    │   └── bms_ntc.h
    │
    └── Src/
        └── bms_ntc.c


4. API Module Description

File| Description
"bms_ntc.h"| Contains function declarations, macros, and API definitions.
"bms_ntc.c"| Contains the implementation of NTC temperature monitoring functions.
"main.c"| Initializes the ADC peripheral and calls the custom NTC API.

4. API Functionality

The custom NTC API is responsible for:
- Reading ADC values from the NTC sensor.
- Converting ADC readings into voltage.
- Calculating NTC resistance.
- Converting resistance into temperature.
- Providing temperature data to the main application.

5. API Design
The API is divided into two files:

Header File ("bms_ntc.h")

- Declares functions.
- Defines required constants and macros.
- Provides function prototypes for other modules.

Source File ("bms_ntc.c")

- Implements the declared functions.
- Contains ADC processing and temperature calculation logic.
- Provides reusable functionality to the application.

6. Integration with Main Application
The custom API is included in "main.c" using:

#include "bms_ntc.h"

The application can then call the functions declared in the header file.







