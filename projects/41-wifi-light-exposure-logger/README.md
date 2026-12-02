# Project 41 — Wi-Fi Light Exposure Logger

## Overview

An ESP32 samples the kit's LDR light sensor once per second. The SSD1306 OLED shows the current bright or dark state and the total time spent above the sensor threshold. A phone connected to the ESP32's Wi-Fi network can view the same information and the latest 120 samples in a browser.

The LDR module's trimmer sets the brightness threshold. The timer estimates the total bright time from the digital samples. The history and timer start fresh whenever the ESP32 restarts.

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-based board |
| LDR light sensor module | 1 | LM393 comparator module rated for 3.3 V operation with a digital output (`DO`) |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C`, with 3.3 V power and logic support |
| Breadboard and jumper wires | 1 set | Use common 3.3 V and GND rails |
| USB data cable | 1 | Powers and programs the ESP32 |

## Circuit Connections

| Module | Pin | ESP32 |
| :--- | :--- | :--- |
| LDR | VCC | 3V3 |
| LDR | GND | GND |
| LDR | DO | GPIO 27 |
| SSD1306 | VCC (or VDD) | 3V3 |
| SSD1306 | GND | GND |
| SSD1306 | SDA | GPIO 21 |
| SSD1306 | SCL (or SCK) | GPIO 22 |

Match the pin labels printed on your modules. Power both modules from **3V3**. Leave the LDR's `AO` disconnected if your module has one.

## Circuit Diagram

![ESP32 wiring for the LDR module and SSD1306 OLED](assets/wifi-light-exposure-logger.png)

### Editable Cirkit Designer file

Open [41-wifi-light-exposure-logger.ckt](41-wifi-light-exposure-logger.ckt) using **File → Import → Import Local Cirkit File → Open As New File** in Cirkit Designer. The Arduino firmware is in the separate sketch below.

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package and the **Adafruit SSD1306** and **Adafruit GFX Library** libraries in Arduino IDE.
2. Open [41-wifi-light-exposure-logger.ino](41-wifi-light-exposure-logger.ino). Select **ESP32 Dev Module** and the board's serial port, then upload.
3. Connect your phone to **LightLogger-41** using password **lightlogger41**. Keep the phone connected if it reports no internet access.
4. Open `http://192.168.4.1` in the phone's browser. The ESP32 also prints its dashboard address in Serial Monitor at 115200 baud.
5. Cover the sensor, then uncover it. Adjust the module's trimmer until the state changes at the light level you want to log. If the two states are reversed, change `BRIGHT_LEVEL` from `HIGH` to `LOW` and upload again.

## Check the Build

- Shine a light on the sensor for about ten seconds. The OLED and dashboard should show **Bright**, and bright time should increase by about ten seconds.
- Cover the sensor. Both displays should show **Dark** within a few seconds. Bright time should stop increasing, and new blue bars should appear at the right end of the dashboard history.
- Restart the ESP32 and reconnect. Bright time and history should begin a new session.
