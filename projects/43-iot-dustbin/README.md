# Project 43 — IoT Dustbin

## Overview

An ESP32 measures the remaining headspace inside a dustbin every second using an HC-SR04 ultrasonic sensor and converts it into a fill percentage from `0%` to `100%`. The 0.96-inch SSD1306 OLED displays the fill percentage, a progress bar, and the bin status (**EMPTY**, **AVAILABLE**, **NEARLY FULL**, **FULL**, or **SENSOR ERROR**), while a buzzer sounds a short alert tone whenever the bin reaches `90%` or higher.

A built-in web server serves a live dashboard on the local Wi-Fi network (auto-refreshing every 2 seconds) showing the fill percentage, remaining capacity, colour-coded progress bar, and bin status.

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-32 board |
| HC-SR04 Ultrasonic Sensor | 1 | Mounted under the bin lid; powered from 5 V with a resistor divider on `ECHO` |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C` (3.3 V logic and power) |
| Piezo Buzzer | 1 | Driven directly from `GPIO 25` (`2000` Hz tone when bin is full) |
| Resistors (`1 kΩ` and `2 kΩ`) | 1 each | Voltage divider stepping 5 V `ECHO` down to ~3.3 V for ESP32 |
| Breadboard and jumper wires | 1 set | Share a common `GND` across ESP32, sensor, OLED, and buzzer |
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
| Buzzer | Positive (`+`) | `GPIO 25` |
| Buzzer | Negative (`-`) | `GND` |

> [!IMPORTANT]
> The HC-SR04 outputs a 5 V pulse on `ECHO`. Keep the `1 kΩ` / `2 kΩ` voltage divider in place so `GPIO 18` receives ~3.3 V instead of 5 V.

## Circuit Diagram

![ESP32 wiring for the HC-SR04 ultrasonic sensor, SSD1306 OLED, and buzzer](assets/iot-dustbin.png)

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package and the **Adafruit SSD1306** and **Adafruit GFX Library** libraries in Arduino IDE.
2. Open [43-iot-dustbin.ino](43-iot-dustbin.ino) and replace `YOUR_WIFI` and `YOUR_PASSWORD` with your 2.4 GHz Wi-Fi credentials.
3. Calibrate `EMPTY_DISTANCE` (default `30.0` cm) and `FULL_DISTANCE` (default `3.0` cm) to match your bin's height and sensor mounting clearance.
4. Select **ESP32 Dev Module** and your board's serial port, then upload the sketch.
5. Open the Serial Monitor at `115200` baud to see the assigned `IP Address: ...` once connected to Wi-Fi, then open `http://<ESP32-IP>` in a browser on the same network.

## Check the Build

- Point the sensor at an empty bin bottom (`~30` cm away). The OLED and web dashboard should show **EMPTY** near `0%` with `100%` remaining capacity.
- Bring a flat surface closer (`~10` cm away, ~`74%`). The OLED progress bar should grow and the status should change to **AVAILABLE** (`20%`–`69%`) and then **NEARLY FULL** (`70%`–`89%`, amber bar on the web page).
- Move the target within `~5` cm (`>= 90%`). Both displays should show **FULL** (red bar on the web page) and the buzzer should emit a `2000` Hz beep every second until capacity clears.
- Block or aim the sensor out of valid range (`< 2` cm or `> 400` cm) to confirm **SENSOR ERROR** appears and the buzzer stays silent.

