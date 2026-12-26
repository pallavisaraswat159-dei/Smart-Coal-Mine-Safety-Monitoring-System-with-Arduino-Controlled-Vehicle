# Smart Coal Mine Safety Monitoring System with Arduino-Controlled Vehicle

## About the Project

The **Smart Coal Mine Safety Monitoring System** is an academic engineering prototype developed for **EGC381 (B.Tech Electrical Engineering, Semester III)** at **Dayalbagh Educational Institute, Agra**.

The project demonstrates the integration of embedded systems, environmental sensors, IoT technology, and remote vehicle control for monitoring underground coal mine environments.

The system consists of two independent units mounted on a single chassis:

- **ESP32-Based Sensing Unit:** Collects environmental readings and displays them locally and remotely.
- **Arduino Uno-Based Vehicle:** Controls a four-wheel vehicle through Bluetooth communication, allowing remote movement of the sensing unit.

> **Safety Note:** This is an academic laboratory prototype that measures and reports sensor readings for operator interpretation. It does not provide automated safety alarms and is not intrinsically safe or certified for operation in flammable or live coal mine atmospheres.

## Project Objectives

- Monitor environmental parameters such as gas/smoke, temperature, humidity, and vibration.
- Display sensor readings on a 16×2 I2C LCD.
- Send real-time sensor readings to the Blynk IoT dashboard using Wi-Fi.
- Develop a Bluetooth-controlled four-wheel inspection vehicle.
- Explore the application of embedded systems and IoT in industrial safety.
- Understand power consumption, wireless communication, and practical engineering limitations.

## Technologies Used

- ESP32 (ESP-WROOM-32)
- Arduino Uno (ATmega328P)
- Embedded C/C++ and Arduino IDE
- Blynk IoT Cloud
- Wi-Fi Communication
- Bluetooth Serial Communication (HC-05)
- L298N Motor Driver
- Environmental Sensors

## Hardware Components

| Category | Components |
|---|---|
| Microcontrollers | ESP32, Arduino Uno |
| Gas Detection | MQ-2 Gas/Smoke Sensor, MQ-6 Gas Sensor |
| Environmental Monitoring | DHT11 Temperature and Humidity Sensor |
| Vibration Detection | Vibration Sensor Module |
| Display | 16×2 I2C LCD |
| Wireless Communication | HC-05 Bluetooth Module, Wi-Fi |
| Motor Control | L298N Motor Driver |
| Mobility | 4 DC Gear Motors, Wheels, Chassis |
| Power Supply | 7.4V Li-ion Battery Pack, 7805 Voltage Regulator |

## Working Principle

The project operates through two independent microcontroller-based systems.

### 1. Environmental Monitoring Unit (ESP32)

- MQ-2 and MQ-6 sensors collect gas and smoke-related analog readings.
- DHT11 measures temperature and relative humidity.
- The vibration sensor detects vibration conditions.
- ESP32 processes the sensor readings.
- A 16×2 I2C LCD displays the readings.
- Sensor data is transmitted to the Blynk IoT dashboard through Wi-Fi.

### 2. Arduino-Controlled Vehicle

- An Android Bluetooth controller application sends movement commands to the HC-05 module.
- Arduino Uno receives and processes the commands.
- The L298N motor driver controls the four DC motors.
- The vehicle moves forward, backward, left, right, or stops according to the commands.

## Pin Configuration

### ESP32 – Sensor Connections

| Component | ESP32 Pin |
|---|---|
| DHT11 Data | GPIO 4 |
| Vibration Sensor DO | GPIO 27 |
| MQ-2 Analog Output | GPIO 34 |
| MQ-6 Analog Output | GPIO 35 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |

### Arduino Uno – Vehicle Connections

| Component | Arduino Pin |
|---|---|
| HC-05 TXD | D2 |
| HC-05 RXD | D3 |
| L298N IN1 | D4 |
| L298N IN2 | D5 |
| L298N IN3 | D6 |
| L298N IN4 | D7 |

## Blynk IoT Dashboard

The Blynk dashboard provides remote access to the environmental readings.

| Virtual Pin | Parameter |
|---|---|
| V0 | Temperature (°C) |
| V1 | Relative Humidity (%) |
| V2 | MQ-2 Sensor Reading |
| V3 | MQ-6 Sensor Reading |
| V4 | Vibration Status (1/0) |
| V5 | Vibration Status Text |

## Repository Contents

```text
Smart-Coal-Mine-Safety-Monitoring-System/
│
├── README.md
├── esp32_safety_monitor.ino
├── robot_car.ino
├── circuit_diagram.pdf
├── Project-Photograph.pdf
└── project report.pdf
```

## Setup and Installation

1. Install the Arduino IDE.
2. Set up ESP32 board support in Arduino IDE.
3. Install the required libraries:
   - WiFi
   - BlynkSimpleEsp32
   - Wire
   - LiquidCrystal_I2C
   - DHT
4. Configure your Wi-Fi and Blynk credentials in the ESP32 program.
5. Upload `esp32_safety_monitor.ino` to the ESP32.
6. Upload `robot_car.ino` to the Arduino Uno.
7. Pair the Android Bluetooth controller with the HC-05 module.
8. Connect the Blynk dashboard to monitor sensor readings.

**Important:** Never upload your real Wi-Fi passwords, Blynk authentication tokens, or other private credentials to a public GitHub repository.

## Applications

- Coal mine safety monitoring demonstrations.
- Environmental monitoring in industrial areas.
- Smoke and temperature monitoring.
- Remote inspection of confined spaces.
- Embedded systems and IoT learning.
- Robotics and automation applications.

## Future Scope

- Integration of calibrated methane, carbon monoxide, oxygen, and other industrial gas sensors.
- Addition of buzzer and LED-based warning systems.
- Development of a more advanced real-time monitoring dashboard.
- Implementation of wireless communication suitable for underground environments.
- Addition of obstacle detection and camera-based monitoring.
- Improvement of battery efficiency using a buck converter.
- Development of a certified, intrinsically safe design for actual mining applications.

## Learning Outcomes

Through this project, we gained practical knowledge of:

- ESP32 and Arduino programming.
- Analog and digital sensor interfacing.
- I2C LCD integration.
- IoT communication using Blynk.
- Bluetooth serial communication.
- DC motor control using the L298N driver.
- Power supply and circuit connections.
- Practical applications of embedded systems and automation.

## Conclusion

The Smart Coal Mine Safety Monitoring System demonstrates the integration of environmental sensing, IoT-based data reporting, and remote vehicle control in an academic engineering prototype.

The project provides practical experience in electronics, embedded programming, wireless communication, and automation while highlighting the importance of technological advancements in industrial safety.

---

## Project Information

**Project Domain:** Embedded Systems | IoT | Robotics | Industrial Safety

**Course Code:** EGC381

**Department:** Electrical Engineering

**Institution:** Dayalbagh Educational Institute, Agra

**Semester:** III

**Project Team:**
- Pallavi Saraswat 
- Nidhi 
- Palak Satsangi
- Preeti 

**Project Guide:** Prof. Subho Upadhyay

**Project Type:** Academic Engineering Project
