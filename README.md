# FarmGuard Lite – Animal Intrusion Alert for Night Crops

## Project Overview

FarmGuard Lite is an ESP32-based IoT system designed to detect animal intrusion in agricultural fields, particularly during night-time conditions.

The system uses a dual-sensor detection mechanism combining a PIR motion sensor and an HC-SR04 ultrasonic sensor to identify and verify potential intrusion events. A two-node architecture consisting of a child node and a parent node enables wireless communication through ESP-NOW without requiring an internet connection.

When an intrusion is verified, the parent node activates a buzzer, LED and OLED display to provide immediate audio-visual alerts.

The project also incorporates a solar-powered energy architecture to support operation in agricultural environments with limited access to conventional electricity.

## Project Objectives

- Develop an automated system for detecting animal movement near agricultural fields.
- Implement dual-sensor verification using PIR and ultrasonic sensors.
- Reduce false alerts by combining motion detection with distance measurement.
- Establish wireless communication between two ESP32 nodes using ESP-NOW.
- Generate immediate alerts through a buzzer, LED and OLED display.
- Explore solar-powered operation for remote agricultural applications.

## System Architecture

The system consists of two main nodes:

### 1. Child Node – Intrusion Detection

The child node is responsible for monitoring the surroundings and detecting potential intrusion events.

Components:
- ESP32 microcontroller
- PIR sensor (HC-SR501)
- Ultrasonic sensor (HC-SR04)

The PIR sensor detects movement, while the ultrasonic sensor measures the distance of the detected object. The combined sensor information is used to verify potential intrusion events.

### 2. Parent Node – Alert Generation

The parent node receives intrusion information from the child node through ESP-NOW communication.

Components:
- ESP32 microcontroller
- Buzzer
- LED
- OLED display

When an intrusion alert is received, the parent node activates audio-visual indicators and displays the system status.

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

1. The child node continuously monitors the surrounding area.
2. The PIR sensor detects movement based on changes in infrared radiation.
3. The HC-SR04 ultrasonic sensor measures the distance of the detected object.
4. The system uses both sensor outputs for intrusion verification.
5. The ESP32 processes the detection information.
6. The child node transmits the alert to the parent node using ESP-NOW.
7. The parent node receives the alert and activates the buzzer and LED.
8. The OLED display provides corresponding status information.

## Power Management

The project incorporates a solar-powered energy arrangement consisting of:

- 6V solar panel (1–2W)
- CN3791 MPPT charging controller
- 1S Battery Management System (BMS)
- 18650 Li-ion battery (2600mAh)
- Regulated 5V system supply

This arrangement is intended to support energy-efficient operation
