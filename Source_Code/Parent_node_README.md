# Parent Node – FarmGuard Lite

## Overview

The Parent Node is responsible for receiving intrusion information from the Child Node and generating alerts to notify users about potential animal intrusion.

It uses an ESP32 microcontroller and communicates with the Child Node through ESP-NOW wireless communication.

## Hardware Components

- ESP32 Development Board
- Buzzer
- LED
- OLED Display

## Functional Responsibilities

- Receives intrusion information from the Child Node using ESP-NOW.
- Processes the received alert information.
- Activates the buzzer to generate an audible alert.
- Activates the LED to provide a visual alert.
- Displays system status and alert information on the OLED display.

## Working Principle

1. The Parent Node waits for messages from the Child Node.
2. It receives intrusion information through ESP-NOW.
3. The ESP32 processes the received information.
4. The buzzer and LED are activated when an intrusion alert is received.
5. The OLED display provides corresponding system status information.

## Communication

**Protocol:** ESP-NOW

ESP-NOW enables wireless communication between the two ESP32 nodes without requiring an internet connection.

## Development Environment

- Arduino IDE
- ESP32
- ESP-NOW communication

## Source File

The ESP32 Parent Node program is available in this folder.
