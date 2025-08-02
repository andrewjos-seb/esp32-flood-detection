# 🌊 ESP32 Flood Detection System

An IoT project to detect floods using an ESP32, water level sensors, and Blynk. When water is detected, the system alerts through the Blynk app and a buzzer. A manual reset button is also provided.

## 📦 Features

- Dual water level sensors
- Blynk integration for real-time flood alerts
- Buzzer alarm on water detection
- Manual reset button
- Monitors sensor states via Blynk V1 and V2

## 🛠 Hardware Used

- ESP32 Dev Board
- 2x Water Level Sensors
- Push Button
- Buzzer
- Blynk Mobile App

## 🔐 Setup

1. Create a `secrets.h` file with:
```cpp
#define WIFI_SSID "YourWiFi"
#define WIFI_PASS "YourPassword"
#define BLYNK_AUTH "YourBlynkAuthToken"
