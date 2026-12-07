# Child Node – FarmGuard Lite

## Overview

The Child Node is responsible for detecting potential animal intrusion in agricultural fields using two sensors connected to an ESP32 microcontroller.

It uses a PIR sensor and an HC-SR04 ultrasonic sensor to monitor movement and measure the distance of detected objects.

## Hardware Components

- ESP32 Development Board
- PIR Sensor (HC-SR501)
- Ultrasonic Sensor (HC-SR04)

## Functional Responsibilities

- Detects movement using the PIR sensor.
- Measures object distance using the ultrasonic sensor.
- Processes sensor readings for intrusion verification.
- Communicates intrusion information to the Parent Node using ESP-NOW.

## Working Principle

1. The PIR sensor monitors the surrounding area for movement.
2. When movement is detected, the ultrasonic sensor measures the distance of the object.
3. The sensor information is used for intrusion verification.
4. The ESP32 processes the detection information.
5. The Child Node sends the relevant information to the Parent Node through ESP-NOW.

## Individual Contribution

My contribution included interfacing the PIR and ultrasonic sensors with the ESP32, configuring sensor connections, assembling the circuit, testing sensor responses and troubleshooting hardware-related issues.

## Development Environment

- Arduino IDE
- ESP32
- ESP-NOW communication

## Source File

The ESP32 Child Node program is available in this folder.
