# Project 48 — Smart Pet Feeder

## Overview

An ESP32 automates a servo-actuated pet food dispenser (`GPIO 13`) on a configurable timer (`feedingInterval = 60000` ms by default for demo), opening the gate from `0°` to `90°` for `2000` ms per feeding cycle. You can also trigger an immediate feed using the physical pushbutton on `GPIO 4` (`INPUT_PULLUP`) or from a browser over Wi-Fi.

The 0.96-inch SSD1306 OLED displays the auto-feed mode (**ON** / **OFF**), total feed count, countdown to the next feeding (or **DISPENSING FOOD** / **Manual Mode**), and gate status (**READY** / **OPEN**), while the web portal provides **Feed Now** (`POST /feed`) and **Enable / Disable Auto Feed** (`POST /auto`) controls.

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-32 board |
| SG90 Micro Servo Motor | 1 | Powered from external 5 V supply; signal on `GPIO 13` |
| External 5 V Power Supply | 1 | Dedicated 5 V source for the servo (shares common `GND` with ESP32) |
| Tactile Pushbutton | 1 | Connected between `GPIO 4` and `GND` using internal `INPUT_PULLUP` |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C` (3.3 V logic and power) |
| Breadboard and jumper wires | 1 set | Share a common `GND` across ESP32, 5 V supply `-`, servo, button, and OLED |
| USB data cable | 1 | Powers and programs the ESP32 |

## Circuit Connections

| Module | Pin / Wire | ESP32 / Circuit |
| :--- | :--- | :--- |
| External 5 V Supply | `+` (Positive) | Servo `VCC` (red wire) |
| External 5 V Supply | `-` (Negative) | Common `GND` (ESP32 `GND`, servo `GND`, button leg, OLED `GND`) |
| SG90 Servo | Signal (orange wire) | `GPIO 13` |
| SG90 Servo | `VCC` (red wire) | External `5V +` |
| SG90 Servo | `GND` (brown wire) | Common `GND` |
| Pushbutton | Terminal 1 | `GPIO 4` (`INPUT_PULLUP`) |
| Pushbutton | Terminal 2 | Common `GND` |
| SSD1306 | `VDD` (or `VCC`) | `3V3` |
| SSD1306 | `GND` | Common `GND` |
| SSD1306 | `SDA` | `GPIO 21` |
| SSD1306 | `SCK` (or `SCL`) | `GPIO 22` |

> [!IMPORTANT]
> Always connect the negative (`-`) terminal of the external 5 V servo supply to the ESP32 `GND` so the PWM control signal on `GPIO 13` has a common reference.

## Circuit Diagram

![ESP32 wiring for the SG90 servo, pushbutton, external 5 V supply, and SSD1306 OLED](assets/smart-pet-feeder.png)

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package along with the **ESP32Servo**, **Adafruit SSD1306**, and **Adafruit GFX Library** libraries in Arduino IDE.
2. Open [48-smart-pet-feeder.ino](48-smart-pet-feeder.ino) and replace `YOUR_WIFI` and `YOUR_PASSWORD` with your 2.4 GHz Wi-Fi credentials.
3. Adjust `CLOSED_ANGLE`, `OPEN_ANGLE`, `DISPENSE_TIME`, or `feedingInterval` to match your feeder mechanism and schedule.
4. Select **ESP32 Dev Module** and your board's serial port, then upload the sketch.
5. Open the Serial Monitor at `115200` baud to see the assigned `IP Address: ...` once connected to Wi-Fi, then open `http://<ESP32-IP>` in a browser on the same network.

## Check the Build

- At startup, the servo should hold `0°` (`READY`) and the OLED should count down `Next Feed: ...s` with `Auto Feed: ON`.
- Press the pushbutton on `GPIO 4` or click **Feed Now** in the browser. The servo should rotate to `90°` for 2 seconds (`DISPENSING FOOD`), return to `0°`, and increment `Feed Count`.
- Wait 60 seconds with `Auto Feed: ON` to confirm automatic dispensing triggers on schedule, then click **Disable Auto Feed** to switch to `Manual Mode`.

