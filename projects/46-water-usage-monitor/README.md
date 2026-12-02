# Project 46 — Water Usage Monitor

## Overview

An ESP32 counts rising-edge pulses from a YF-S201 Hall-effect water flow sensor on `GPIO 27` using a hardware interrupt and converts them into flow rate (`L/min`) and cumulative water consumption (`L`) every second (using `calibrationFactor = 7.5`). The 0.96-inch SSD1306 OLED displays live flow rate and total litres used, while a built-in web server shows the same telemetry on any browser on the local Wi-Fi network (auto-refreshing every 2 seconds) with a **Reset Usage** button (`POST /reset`).

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-32 board |
| YF-S201 Water Flow Sensor | 1 | 1–30 L/min Hall-effect flow sensor powered from `5V` |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C` (3.3 V logic and power) |
| Resistors (`1 kΩ` and `2 kΩ`) | 1 each | Voltage divider stepping the 5 V sensor pulse signal down to ~3.3 V for ESP32 |
| Breadboard and jumper wires | 1 set | Share a common `GND` across ESP32, flow sensor, and OLED |
| USB data cable | 1 | Powers and programs the ESP32 |

## Circuit Connections

| Module | Pin / Wire | ESP32 / Connection |
| :--- | :--- | :--- |
| YF-S201 | Red (`VCC`) | `5V` |
| YF-S201 | Black (`GND`) | `GND` |
| YF-S201 | Yellow (`SIGNAL`) | Through `1 kΩ` series resistor to `GPIO 27`, plus `2 kΩ` resistor from `GPIO 27` to `GND` |
| SSD1306 | `VDD` (or `VCC`) | `3V3` |
| SSD1306 | `GND` | `GND` |
| SSD1306 | `SDA` | `GPIO 21` |
| SSD1306 | `SCK` (or `SCL`) | `GPIO 22` |

> [!IMPORTANT]
> When the YF-S201 is powered from `5V`, its pulse output can reach 5 V. Keep the `1 kΩ` / `2 kΩ` voltage divider in place so `GPIO 27` sees ~3.3 V.

## Circuit Diagram

![ESP32 wiring for the YF-S201 water flow sensor and SSD1306 OLED](assets/water-usage-monitor.png)

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package and the **Adafruit SSD1306** and **Adafruit GFX Library** libraries in Arduino IDE.
2. Open [46-water-usage-monitor.ino](46-water-usage-monitor.ino) and replace `YOUR_WIFI` and `YOUR_PASSWORD` with your 2.4 GHz Wi-Fi credentials.
3. Select **ESP32 Dev Module** and your board's serial port, then upload the sketch.
4. Open the Serial Monitor at `115200` baud to see the assigned `IP Address: ...` once connected to Wi-Fi, then open `http://<ESP32-IP>` in a browser on the same network.

## Check the Build

- With no water (or air) passing through the YF-S201, the OLED should show `0.0 L/min` and the web page should show `No Flow Detected`.
- Blow air gently or run water in the direction of the arrow printed on the sensor housing. Flow rate (`L/min`) and total consumption (`L`) should rise on the OLED and web dashboard (`Water Flowing`).
- Click **Reset Usage** on the web page. Total water consumption should immediately reset to `0.00 L`.

