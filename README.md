# ECO SENSE – Environmental Monitoring & Alert System

An IoT-based environmental monitoring system that tracks air quality, temperature, humidity, 
and noise levels in real time, with automated fan control and email alerts for hazardous conditions.

## Overview
Built as a team project, ECO SENSE uses an ESP8266 microcontroller connected to multiple sensors 
to continuously monitor environmental conditions. When pollution or high temperature is detected, 
the system automatically activates a fan and sends an email alert to notify users.

## Features
- 🌡️ Real-time temperature and humidity monitoring via DHT11
- 💨 Air quality / gas detection via MQ-135 sensor
- 🔊 Ambient sound level detection
- 🌀 Automated fan control (via L298N motor driver) triggered by threshold breaches
- 📧 Email alerts via SMTP when hazardous conditions are detected
- 💨 Wind speed measurement using interrupt-driven pulse counting with debounce logic

## Tech Stack
- **Microcontroller:** ESP8266, Arduino Uno
- **Language:** C/C++ (Embedded C)
- **Sensors:** DHT11 (temperature/humidity), MQ-135 (air quality), Sound Sensor, Anemometer
- **Communication:** WiFi, SMTP (email alerts)
- **Hardware:** L298N Motor Driver

## How It Works
1. The ESP8266 connects to WiFi and continuously reads sensor data at regular intervals
2. Sensor readings are compared against predefined threshold values
3. If gas/pollution levels or temperature exceed safe limits, the fan is automatically activated
4. An email alert is sent via SMTP to notify the user of the environmental hazard
5. A separate Arduino-based module measures wind speed using an interrupt-driven anemometer 
   with debounce logic for accurate readings

## Team Project
Developed as a 4-month team project (Jan–Apr 2026).

## Note
Credentials (WiFi SSID, password, email credentials) have been removed from the source code 
for security. Replace placeholder values in the code with your own before deployment.