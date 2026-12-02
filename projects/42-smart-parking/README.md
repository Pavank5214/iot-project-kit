# Project 42 — Smart Parking

## Overview

An ESP32 uses an HC-SR04 ultrasonic sensor to check whether a parking slot is **OCCUPIED** or **AVAILABLE** every 500 ms. The 0.96-inch SSD1306 OLED displays the current slot status and measured distance in centimetres, while a built-in web server lets any phone or computer on the same Wi-Fi network view the live slot status in a browser (auto-refreshing every 2 seconds).

When a vehicle or object is detected within `PARKING_DISTANCE` (default `20` cm, valid sensor range `2`–`400` cm), the status switches to **OCCUPIED**; beyond `20` cm it shows **AVAILABLE**, and out-of-range or timed-out readings show **UNKNOWN**.

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-32 board |
| HC-SR04 Ultrasonic Sensor | 1 | Powered from 5V; uses a resistor divider on `ECHO` |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C` (3.3 V logic and power) |
| Resistors (`1 kΩ` and `2 kΩ`) | 1 each | Voltage divider stepping 5 V `ECHO` down to ~3.3 V for ESP32 |
| Breadboard and jumper wires | 1 set | Share a common `GND` between ESP32, sensor, and OLED |
| USB data cable | 1 | Powers and programs the ESP32 |

## Circuit Connections

| Module | Pin | ESP32 / Connection |
| :--- | :--- | :--- |
| HC-SR04 | VCC | `5V` |
| HC-SR04 | GND | `GND` |
| HC-SR04 | TRIG | `GPIO 5` |
| HC-SR04 | ECHO | Through `1 kΩ` series resistor to `GPIO 18`, plus `2 kΩ` resistor from `GPIO 18` to `GND` |
| SSD1306 | VDD (or VCC) | `3V3` |
| SSD1306 | GND | `GND` |
| SSD1306 | SDA | `GPIO 21` |
| SSD1306 | SCK (or SCL) | `GPIO 22` |

> [!IMPORTANT]
> The HC-SR04 outputs a 5 V pulse on `ECHO`. Keep the `1 kΩ` / `2 kΩ` voltage divider in place so `GPIO 18` receives ~3.3 V instead of 5 V.

## Circuit Diagram

![ESP32 wiring for the HC-SR04 ultrasonic sensor and SSD1306 OLED](assets/smart-parking.png)

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package and the **Adafruit SSD1306** and **Adafruit GFX Library** libraries in Arduino IDE.
2. Open [42-smart-parking.ino](42-smart-parking.ino) and replace `YOUR_WIFI` and `YOUR_PASSWORD` with your 2.4 GHz Wi-Fi credentials.
3. Adjust `PARKING_DISTANCE` (default `20` cm) if you want a different detection threshold.
4. Select **ESP32 Dev Module** and your board's serial port, then upload the sketch.
5. Open the Serial Monitor at `115200` baud to see the assigned `IP Address: ...` once connected to Wi-Fi, then open `http://<ESP32-IP>` in a browser on the same network.

## Check the Build

- With no object in front of the HC-SR04 (more than `20` cm away), the OLED should show **AVAILABLE** with the measured distance, and the web page should show **AVAILABLE** in green.
- Place a hand or toy car within `20` cm of the sensor. Within 0.5 seconds the OLED should update to **OCCUPIED**, and the web dashboard should update to **OCCUPIED** in red on the next refresh.
- Cover or aim the sensor out of range (`< 2` cm or `> 400` cm) to confirm both the OLED and web dashboard fall back to **UNKNOWN**.

