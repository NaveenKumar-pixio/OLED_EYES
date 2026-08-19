# 🚀 IoT Flood & Rain Monitor \u2014 ESP8266

## 📝 Overview
✨ **AI Generated** ✨

Despite the folder name (`OLED_EYES`), the codebase in this directory is a complete **IoT Flood & Rain Monitor** designed for the ESP8266 microcontroller. 

This automated environmental safety system uses a digital rain sensor to detect precipitation and an HC-SR04 ultrasonic sensor to continuously measure water levels. If water rises beyond a critical threshold (default < 6cm) or rain is detected, the system immediately triggers a local piezoelectric buzzer to warn nearby individuals. 

Simultaneously, it updates a local 16x2 I2C LCD screen and hosts a beautiful, modern, mobile-responsive Web Dashboard. The dashboard auto-refreshes every 2 seconds, providing remote users on the same Wi-Fi network with real-time status updates on rain detection, flood warnings, and exact water distance measurements.

## 🛠️ Tech Stack
- **Type:** IoT Environmental Monitor
- **Microcontroller:** ESP8266
- **Sensors & Actuators:**
  - HC-SR04 Ultrasonic Sensor (Water level)
  - Digital Rain Drop Sensor
  - Piezo Buzzer (Alarm)
  - 16x2 LCD with I2C Backpack
- **Libraries:** `ESP8266WiFi`, `ESP8266WebServer`, `LiquidCrystal_I2C`, `NewPing`
- **Web UI:** Embedded HTML/CSS/JS with asynchronous JSON data fetching (`fetch` API).

## ⚙️ Setup & Usage
- **Hardware Wiring:**
  - **Rain Sensor:** Digital Pin D5
  - **Buzzer:** Digital Pin D6
  - **Ultrasonic Trigger:** D7
  - **Ultrasonic Echo:** D8
  - **I2C LCD:** SDA/SCL to standard ESP8266 I2C pins (usually D2/D1), Address `0x27`
- **Configuration:**
  - Open the `.ino` file and update `ssid` and `password` with your Wi-Fi credentials.
  - Adjust the `FLOOD_THRESHOLD` variable (default 6 cm) depending on your physical sensor placement over the water.
- **Operation:**
  1. Boot the ESP8266. It will display "IOT FLOOD MONITORING" on the LCD and attempt to connect to Wi-Fi.
  2. Once connected, the assigned IP address will be displayed on the LCD for 10 seconds.
  3. Enter this IP address into a web browser on your network to view the live dashboard.
  4. The system will now autonomously buzz and update the web UI/LCD if rain or flood conditions are met.

---
<div align="center">
  <h3>Developed by <b>Pixio Innovation</b></h3>
  <p><i>Coded By Navii</i></p>
</div>
