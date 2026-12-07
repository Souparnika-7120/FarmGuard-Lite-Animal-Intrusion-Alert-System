# FarmGuard Lite – Animal Intrusion Alert for Night Crops

## Project Overview

FarmGuard Lite is an ESP32-based IoT system designed to detect animal intrusion in agricultural fields, particularly during night-time conditions.

The system uses a dual-sensor detection mechanism combining a PIR motion sensor and an HC-SR04 ultrasonic sensor to identify and verify potential intrusion events. A two-node architecture consisting of a Child Node and a Parent Node enables wireless communication through ESP-NOW without requiring an internet connection.

When an intrusion is verified, the Parent Node activates a buzzer, LED and OLED display to provide immediate audio-visual alerts.

The project also incorporates a solar-powered energy architecture to support operation in agricultural environments with limited access to conventional electricity.

## Project Objectives

- Develop an automated system for detecting animal movement near agricultural fields.
- Implement dual-sensor verification using PIR and ultrasonic sensors.
- Reduce false alerts by combining motion detection with distance measurement.
- Establish wireless communication between two ESP32 nodes using ESP-NOW.
- Generate alerts through a buzzer, LED and OLED display.
- Explore solar-powered operation for remote agricultural applications.

## System Architecture

The system consists of two main nodes:

### 1. Child Node – Intrusion Detection

The Child Node is responsible for monitoring the surroundings and detecting potential intrusion events.

**Components:**
- ESP32 microcontroller
- PIR sensor (HC-SR501)
- Ultrasonic sensor (HC-SR04)

The PIR sensor detects movement, while the ultrasonic sensor measures the distance of the detected object. The combined sensor information is used to verify potential intrusion events.

### 2. Parent Node – Alert Generation

The Parent Node receives intrusion information from the Child Node through ESP-NOW communication.

**Components:**
- ESP32 microcontroller
- Buzzer
- LED
- OLED display

When an intrusion alert is received, the Parent Node activates audio-visual indicators and displays the system status.

## Hardware Components

| Component | Function |
|---|---|
| ESP32 | Processing and wireless communication |
| PIR Sensor (HC-SR501) | Motion detection |
| Ultrasonic Sensor (HC-SR04) | Object distance measurement |
| Buzzer | Audible alert |
| LED | Visual alert |
| OLED Display | Status and alert information |
| Solar Panel (6V, 1–2W) | Solar energy generation |
| CN3791 MPPT Controller | Solar battery charging |
| 1S BMS | Battery protection |
| 18650 Li-ion Battery (2600mAh) | Energy storage |

## Software and Communication

- Arduino IDE – ESP32 programming environment
- ESP32 – Embedded processing
- ESP-NOW – Wireless communication between nodes
- Wokwi – Simulation and system design

## Working Principle

1. The Child Node continuously monitors the surrounding area.
2. The PIR sensor detects movement based on changes in infrared radiation.
3. The HC-SR04 ultrasonic sensor measures the distance of the detected object.
4. The system uses both sensor outputs for intrusion verification.
5. The ESP32 processes the detection information.
6. The Child Node transmits the alert to the Parent Node using ESP-NOW.
7. The Parent Node receives the alert and activates the buzzer and LED.
8. The OLED display provides corresponding status information.

## Power Management

The project incorporates a solar-powered energy arrangement consisting of:

- 6V solar panel (1–2W)
- CN3791 MPPT charging controller
- 1S Battery Management System (BMS)
- 18650 Li-ion battery (2600mAh)
- Regulated 5V system supply

This arrangement is intended to support energy-efficient operation in agricultural environments.

## Implementation and Testing

The project involved simulation, hardware integration and functional testing of the major system modules.

The implementation included:

- PIR sensor interfacing with ESP32.
- Ultrasonic sensor interfacing with ESP32.
- Dual-sensor detection and verification.
- Wireless communication between ESP32 nodes.
- Buzzer, LED and OLED alert integration.
- Solar-based power system design.

## Results

According to the project report:

- PIR-based motion detection was observed to function correctly.
- Ultrasonic distance measurements responded as expected.
- ESP-NOW communication between the two nodes was successfully demonstrated.
- The Parent Node generated audio-visual alerts upon receiving intrusion information.
- The OLED display provided system status messages.
- The dual-sensor approach helped reduce false alerts by verifying motion with distance measurements.

## Individual Contribution – S Souparnika

**Role: Sensor Integration and Circuit Assembly**

My primary contribution focused on the hardware integration and testing of the sensing unit.

- Interfaced the PIR sensor (HC-SR501) and HC-SR04 ultrasonic sensor with the ESP32 microcontroller.
- Worked on sensor pin configuration and circuit connections.
- Assembled the hardware components on a breadboard.
- Tested PIR-based motion detection under different conditions.
- Verified ultrasonic sensor distance readings.
- Analysed sensor outputs to check the coordination of both sensors.
- Troubleshot wiring errors, inconsistent readings and sensor-performance issues.
- Refined circuit connections to improve hardware reliability and stability.

## Future Scope

- AI-based animal classification.
- Long-range wireless communication.
- Mobile-based intrusion notifications.
- Enhanced remote monitoring.
- Improved node health and fault monitoring.
- Web-based dashboard for system status, alerts and data visualization.

## Project Details

| Parameter | Details |
|---|---|
| Project Name | FarmGuard Lite – Animal Intrusion Alert for Night Crops |
| Controller | ESP32 |
| Detection Sensors | PIR (HC-SR501) and Ultrasonic (HC-SR04) |
| Communication | ESP-NOW |
| Alert Mechanisms | Buzzer, LED and OLED Display |
| Power Architecture | Solar Panel, CN3791 MPPT, 1S BMS and 18650 Li-ion Battery |
| Domain | Embedded Systems, IoT and Smart Agriculture |
| Institution | VIT Bhopal University |

## Repository Structure

```text
FarmGuard-Lite-Animal-Intrusion-Alert-System/
│
├── README.md
│
├── Source_Code/
│   ├── README.md
│   ├── Child_Node/
│   │   ├── README.md
│   │   └── Child_Node.ino
│   │
│   └── Parent_Node/
│       ├── README.md
│       └── Parent_Node.ino
│
├── Circuit_Diagrams/
│   ├── README.md
│   └── Circuit_Diagram_Files
│
├── Power_Management/
│   └── README.md
│
└── Project_Report/
    ├── README.md
    └── FarmGuard_Lite_Project_Report.pdf
```

*Note: The filenames shown above are illustrative. Your actual uploaded filenames may differ.*

## Disclaimer

This project is an academic prototype developed for educational and demonstration purposes. Its reported performance relates to the prototype testing described in the project report and should not be interpreted as a guarantee of performance under all field conditions.
