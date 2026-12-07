# Circuit Diagrams – FarmGuard Lite

## Overview

This folder contains the circuit diagrams and hardware connection references for the FarmGuard Lite animal intrusion alert system.

The system uses two ESP32-based nodes for intrusion detection and alert generation.

## Circuit Sections

### 1. Child Node – Sensor Interface

The Child Node integrates:
- ESP32 development board
- PIR sensor (HC-SR501)
- Ultrasonic sensor (HC-SR04)

The circuit connections support motion detection and ultrasonic distance measurement.

### 2. Parent Node – Alert Interface

The Parent Node integrates:
- ESP32 development board
- Buzzer
- LED
- OLED display

The circuit supports audio-visual alerts and system status display.

### 3. Power Management

The project also includes a solar-powered arrangement consisting of:
- 6V solar panel
- CN3791 MPPT charging controller
- 1S Battery Management System
- 18650 Li-ion battery
- Regulated 5V supply

## Purpose

These diagrams help explain the hardware connections, sensor interfacing and overall circuit arrangement used in the project.
