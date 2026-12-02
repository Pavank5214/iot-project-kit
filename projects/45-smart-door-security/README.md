# Project 45 — Smart Door Security

## Overview

An ESP32 monitors a doorway every 200 ms using a two-wire magnetic reed switch on `GPIO 4` (`INPUT_PULLUP`) and a PIR motion sensor on `GPIO 27`. The 0.96-inch SSD1306 OLED shows the door state (**OPEN** / **CLOSED**), motion state (**YES** / **NO**), and system state (**DISARMED**, **ARMED**, or **ALARM!**).

A built-in web server on the local Wi-Fi network lets you view live door and motion status and **ARM** or **DISARM** the alarm remotely (`POST /arm` and `POST /disarm`, auto-refreshing every 2 seconds). When armed, opening the door or triggering motion latches the alarm and drives a `2000` Hz buzzer tone until disarmed.

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-32 board |
| Magnetic Reed Switch (2-wire) | 1 | Connected between `GPIO 4` and `GND` using ESP32 internal `INPUT_PULLUP` (no external resistor) |
| PIR Motion Sensor | 1 | Digital motion output (`D`) on `GPIO 27`, powered from `5V` |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C` (3.3 V logic and power) |
| Piezo Buzzer | 1 | Driven from `GPIO 25` (`2000` Hz alarm tone) |
| Breadboard and jumper wires | 1 set | Share a common `GND` across ESP32, sensors, OLED, and buzzer |
| USB data cable | 1 | Powers and programs the ESP32 |

## Circuit Connections

| Module | Pin | ESP32 |
| :--- | :--- | :--- |
| Reed Switch | Terminal 1 | `GPIO 4` (`INPUT_PULLUP`: `LOW` = closed, `HIGH` = open) |
| Reed Switch | Terminal 2 | `GND` |
| PIR Sensor | `+` (VCC) | `5V` |
| PIR Sensor | `D` (OUT) | `GPIO 27` |
| PIR Sensor | `-` (GND) | `GND` |
| SSD1306 | `VDD` (or `VCC`) | `3V3` |
| SSD1306 | `GND` | `GND` |
| SSD1306 | `SDA` | `GPIO 21` |
| SSD1306 | `SCK` (or `SCL`) | `GPIO 22` |
| Buzzer | Positive (`+`) | `GPIO 25` |
| Buzzer | Negative (`-`) | `GND` |

## Circuit Diagram

![ESP32 wiring for the reed switch, PIR sensor, SSD1306 OLED, and buzzer](assets/smart-door-security.png)

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package and the **Adafruit SSD1306** and **Adafruit GFX Library** libraries in Arduino IDE.
2. Open [45-smart-door-security.ino](45-smart-door-security.ino) and replace `YOUR_WIFI` and `YOUR_PASSWORD` with your 2.4 GHz Wi-Fi credentials.
3. Select **ESP32 Dev Module** and your board's serial port, then upload the sketch.
4. Open the Serial Monitor at `115200` baud to read the assigned `IP Address: ...` once connected to Wi-Fi, then open `http://<ESP32-IP>` in a browser on the same network.

## Check the Build

- At startup, the OLED should show **DISARMED** with live `Door:` (`OPEN` / `CLOSED`) and `Motion:` (`YES` / `NO`) readings.
- Bring a magnet next to the reed switch; `Door:` should switch to **CLOSED** (`LOW`), and moving the magnet away should switch it back to **OPEN** (`HIGH`).
- Click **ARM** on the web page. The OLED and dashboard should show **ARMED** without sounding the buzzer while the door is closed and no motion is detected.
- Open the door or wave in front of the PIR sensor while armed. The state should latch to **ALARM!** / **ALARM ACTIVE** and sound the buzzer until you click **DISARM**.

