# Source Code – FarmGuard Lite

This folder contains the embedded software developed for the FarmGuard Lite animal intrusion alert system.

The project uses two ESP32 nodes that communicate through ESP-NOW.

## Code Organisation

### 1. Child Node
Responsible for:
- Reading PIR sensor (HC-SR501) output.
- Measuring object distance using the HC-SR04 ultrasonic sensor.
- Processing sensor information for intrusion verification.
- Sending intrusion information to the parent node through ESP-NOW.

### 2. Parent Node
Responsible for:
- Receiving intrusion information from the child node through ESP-NOW.
- Activating the buzzer and LED alerts.
- Displaying system status on the OLED display.

## Development Environment
- Arduino IDE
- ESP32 development board
- ESP-NOW communication

**Note:** The source files will be organised into their respective node folders.
