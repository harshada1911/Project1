# Smart Threshold Monitoring System using PIC18F4520

## 📌 Project Overview

The Smart Threshold Monitoring System is an embedded system designed to continuously monitor temperature using an LM35 temperature sensor. The system is built using the PIC18F4520 microcontroller and displays the real-time temperature on a 16x2 LCD. Based on predefined threshold values, it indicates the system status using LEDs and a buzzer.

This project demonstrates the implementation of Analog-to-Digital Conversion (ADC), sensor interfacing, LCD interfacing, and threshold-based decision making in Embedded C.

---

## 🚀 Features

- Real-time temperature monitoring
- LM35 temperature sensor interfacing
- ADC conversion using PIC18F4520
- 16x2 LCD temperature display
- Three-level threshold indication
  - 🟢 Safe
  - 🟡 Warning
  - 🔴 Critical
- Low-cost and efficient embedded monitoring system

---

## 🛠 Hardware Components

- PIC18F4520 Microcontroller
- LM35 Temperature Sensor
- 16x2 LCD Display
- Green LED
- Yellow LED
- Red LED
- Buzzer
- Breadboard / PCB
- Power Supply (5V)

---

## 💻 Software Used

- MPLAB X IDE
- XC8 Compiler
- Proteus Design Suite
- Embedded C

---

## ⚙ Working Principle

1. The LM35 sensor continuously senses the surrounding temperature.
2. The PIC18F4520 reads the analog voltage through its ADC module.
3. The analog value is converted into temperature in Celsius.
4. The temperature is displayed on the LCD.
5. According to predefined thresholds:

| Temperature | Status | Output |
|-------------|--------|--------|
| Below 35°C | SAFE | Green LED ON |
| 35°C – 45°C | WARNING | Yellow LED ON |
| Above 45°C | CRITICAL | Red LED + Buzzer ON |

---

## 📂 Project Structure

```
Smart Threshold Monitoring/
│
├── smart threshold monitoring.c      # Embedded C Source Code
├── threshold monitoring.pdsprj       # Proteus Simulation Project
├── Makefile                          # Build File
└── README.md                         # Documentation
```

---

## 📖 Concepts Used

- Embedded C Programming
- PIC18F4520 Microcontroller
- ADC (Analog-to-Digital Converter)
- Sensor Interfacing
- LCD Interfacing
- Threshold Monitoring
- Digital Output Control

---

## 🎯 Applications

- Industrial temperature monitoring
- Fire safety systems
- Smart manufacturing
- Laboratory monitoring
- Server room monitoring
- Electronic equipment protection

---

## 📈 Future Improvements

- IoT integration using ESP8266/ESP32
- GSM alert notifications
- Cloud data logging
- Mobile application monitoring
- Data visualization dashboard
- Multiple sensor support

---

## 👩‍💻 Author

**Harshada Sunil Jadhav**

Final Year B.Tech Student (Electronics and Telecommunication Engineering)

Interested in Embedded Systems, IoT, and Microcontroller-Based System Design.

---
