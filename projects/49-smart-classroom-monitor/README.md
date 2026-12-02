# Project 49 — Smart Classroom Monitor

## Overview

An ESP32 monitors classroom comfort every 2 seconds using a DHT11 temperature and humidity sensor (`GPIO 4`), an LDR light sensor module (`AO` on `GPIO 34`), and a PIR motion sensor (`GPIO 27`). It classifies ambient lighting (**DIM**, **NORMAL**, **BRIGHT**) and evaluates overall classroom condition (**COMFORTABLE**, **TOO HOT**, **TOO COLD**, **HIGH HUMIDITY**, **LOW HUMIDITY**, **LOW LIGHT**, or **SENSOR ERROR**).

Live readings appear on the 0.96-inch SSD1306 OLED and on a 4-card web dashboard served over local Wi-Fi (auto-refreshing every 2 seconds).

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-32 board |
| DHT11 Temperature & Humidity Sensor | 1 | 3-pin sensor powered from `3V3`, `DATA` on `GPIO 4` |
| PIR Motion Sensor | 1 | Digital motion output (`D`) on `GPIO 27`, powered from `5V` |
| LDR Light Sensor Module | 1 | LM393 module powered from `3V3`, analog output (`AO`) on `GPIO 34` |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C` (3.3 V logic and power) |
| Breadboard and jumper wires | 1 set | Share a common `GND` across ESP32, sensors, and OLED |
| USB data cable | 1 | Powers and programs the ESP32 |

## Circuit Connections

| Module | Pin | ESP32 |
| :--- | :--- | :--- |
| DHT11 | `VCC` (left pin) | `3V3` |
| DHT11 | `DATA` (middle pin) | `GPIO 4` |
| DHT11 | `GND` (right pin) | `GND` |
| PIR Sensor | `+` (VCC) | `5V` |
| PIR Sensor | `D` (OUT) | `GPIO 27` |
| PIR Sensor | `-` (GND) | `GND` |
| LDR Module | `VCC` | `3V3` |
| LDR Module | `GND` | `GND` |
| LDR Module | `AO` | `GPIO 34` (`DO` left unconnected) |
| SSD1306 | `VDD` (or `VCC`) | `3V3` |
| SSD1306 | `GND` | `GND` |
| SSD1306 | `SDA` | `GPIO 21` |
| SSD1306 | `SCK` (or `SCL`) | `GPIO 22` |

## Circuit Diagram

![ESP32 wiring for the DHT11, PIR sensor, LDR module, and SSD1306 OLED](assets/smart-classroom-monitor.png)

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package along with the **DHT sensor library** (and **Adafruit Unified Sensor**), **Adafruit SSD1306**, and **Adafruit GFX Library** libraries in Arduino IDE.
2. Open [49-smart-classroom-monitor.ino](49-smart-classroom-monitor.ino) and replace `YOUR_WIFI` and `YOUR_PASSWORD` with your 2.4 GHz Wi-Fi credentials.
3. Select **ESP32 Dev Module** and your board's serial port, then upload the sketch.
4. Open the Serial Monitor at `115200` baud to see the assigned `IP Address: ...` once connected to Wi-Fi, then open `http://<ESP32-IP>` in a browser on the same network.

## Check the Build

- Under normal indoor light and comfort (`18–30 °C`, `30–70%` RH, `>= 30%` light), the OLED should show live temperature, humidity, `Light: NORMAL` (or `BRIGHT`), and `Motion:`, while the web page highlights **COMFORTABLE** in green.
- Cover the LDR sensor (`< 30%`). `Light` should switch to **DIM** and Classroom Condition should show **LOW LIGHT** in red.
- Move your hand in front of the PIR sensor to confirm `Motion` updates to **YES** / **DETECTED**.
- Unplug the DHT11 data wire temporarily to verify **DHT SENSOR ERROR** appears on the OLED and **SENSOR ERROR** appears on the web dashboard.

