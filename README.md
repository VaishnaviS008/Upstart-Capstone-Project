# SmartPark - IoT-Based Smart Parking System
SmartPark is an IoT-based smart parking system using ESP32, IR and ultrasonic sensors, OLED display, and servo motor to monitor parking slot availability, automate gate control, and display real-time parking status through ThingSpeak and a Python Streamlit dashboard.
## Project Overview
SmartPark is an IoT-based smart parking system designed to monitor parking slot availability and automate vehicle entry through an intelligent gate mechanism. The system uses an ESP32 microcontroller, IR sensors, an ultrasonic sensor, an OLED display, and a servo motor to detect vehicle presence, display parking information, and control gate movement.
Real-time parking data is uploaded to ThingSpeak and visualized through a Python Streamlit dashboard, making it easier to monitor parking occupancy remotely.
## Objectives
- Detect vehicle presence in parking slots.
- Monitor occupied and vacant parking spaces.
- Display parking status using an OLED display.
- Automate gate opening and closing using a servo motor.
- Upload real-time parking data to ThingSpeak.
- Visualize parking information through a web dashboard.
## Components Used
### Hardware
- ESP32 Development Board
- IR Sensors
- HC-SR04 Ultrasonic Sensor
- SG90 Servo Motor
- OLED Display (SSD1306)
- LEDs
- Resistors
- Breadboard and Jumper Wires
### Software & Platforms
- Arduino IDE
- Embedded C/C++
- Python
- Streamlit
- ThingSpeak IoT Platform
- PyCharm
## Working Principle
1. IR sensors detect vehicles in the parking slots.
2. The ESP32 processes the sensor readings and determines slot availability.
3. The OLED display shows the parking status and available slot count.
4. The ultrasonic sensor detects a vehicle near the entrance.
5. The servo motor controls the automatic gate mechanism.
6. Sensor data is uploaded to ThingSpeak through Wi-Fi.
7. A Python Streamlit dashboard displays the parking status and gate information.
## Dashboard Features
- Real-time parking slot monitoring
- Occupied and vacant slot indicators
- Available parking slot count
- Gate open/closed status
- Automatic dashboard refresh
## Applications
- Shopping malls
- College and university parking areas
- Office buildings
- Residential parking facilities
- Small-scale parking management systems
## Future Enhancements
- Mobile application integration
- Online parking slot reservation
- Number plate recognition
- Cloud-based parking analytics
- Expansion to multiple parking levels
