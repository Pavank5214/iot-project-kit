# Project 50 — Mini Smart Home

## Overview

An ESP32 brings together environmental monitoring, automated room lighting and cooling, a servo door lock, and PIR intrusion security in one Wi-Fi-controlled dashboard. Every 2 seconds it samples temperature and humidity from a DHT11 (`GPIO 4`) and ambient brightness from an LDR module (`AO` on `GPIO 34`), while continuously checking a PIR motion sensor (`GPIO 27`).

Automatic modes use hysteresis to prevent rapid switching:
- **Auto Light** (`GPIO 23`): turns **ON** below `30%` brightness and **OFF** above `45%`.
- **Auto Fan** (`GPIO 26`, active-LOW relay): turns **ON** at `>= 30 °C` and **OFF** at `<= 28 °C`.
- **Security Alarm** (`GPIO 25` buzzer): when armed, motion triggers a `2000` Hz alert until disarmed.

The 0.96-inch SSD1306 OLED updates every 250 ms, and the web dashboard (auto-refreshing every 3 seconds) lets you toggle the room light (`/light`), fan (`/fan`), servo door lock (`/door`), security arming (`/security`), and automatic modes (`/autolight`, `/autofan`).

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-32 board |
| External 5 V Power Supply | 1 | Powers the servo, PIR sensor, 5 V relay module, and DC fan (shares common `GND` with ESP32) |
| DHT11 Temperature & Humidity Sensor | 1 | 3-pin sensor powered from `3V3`, `DATA` on `GPIO 4` |
| LDR Light Sensor Module | 1 | LM393 module powered from `3V3`, analog output (`AO`) on `GPIO 34` |
| PIR Motion Sensor | 1 | Powered from `5V`, motion output (`D`) on `GPIO 27` |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C` (3.3 V logic and power) |
| SG90 Micro Servo Motor | 1 | Door lock actuator (`0°` locked, `90°` unlocked), signal on `GPIO 13` |
| 1-Channel 5 V Relay Module (`JQC-3F-T73`) | 1 | Low-level trigger (`RELAY_ON = LOW`) on `GPIO 26` with `10 kΩ` pull-up to `3V3` |
| 5 V DC Fan + Flyback Diode (`1N4007`) | 1 each | Switched via relay `COM`/`NO`; diode wired in reverse across fan terminals |
| Green LED + `220 Ω` Resistor | 1 each | Room light indicator driven by `GPIO 23` |
| Piezo Buzzer | 1 | Security alarm driven by `GPIO 25` |
| Breadboard and jumper wires | 1 set | Share a common `GND` across ESP32, external 5 V supply `-`, and all modules |
| USB data cable | 1 | Powers and programs the ESP32 |

## Circuit Connections

| Module | Pin / Wire | ESP32 / Circuit |
| :--- | :--- | :--- |
| External 5 V Supply | `+` (Positive) | Servo `VCC`, PIR `+`, Relay `DC+`, Relay `COM` |
| External 5 V Supply | `-` (Negative) | Common `GND` (ESP32 `GND` and all module grounds) |
| DHT11 | `VCC` (left) | `3V3` |
| DHT11 | `DATA` (middle) | `GPIO 4` |
| DHT11 | `GND` (right) | Common `GND` |
| LDR Module | `VCC` | `3V3` |
| LDR Module | `GND` | Common `GND` |
| LDR Module | `AO` | `GPIO 34` (`DO` left unconnected) |
| PIR Sensor | `+` (VCC) | External `5V +` |
| PIR Sensor | `D` (OUT) | `GPIO 27` |
| PIR Sensor | `-` (GND) | Common `GND` |
| SSD1306 OLED | `VDD` (or `VCC`) | `3V3` |
| SSD1306 OLED | `GND` | Common `GND` |
| SSD1306 OLED | `SDA` | `GPIO 21` |
| SSD1306 OLED | `SCK` (or `SCL`) | `GPIO 22` |
| SG90 Servo | Signal | `GPIO 13` |
| SG90 Servo | `VCC` / `GND` | External `5V +` / Common `GND` |
| Room Light LED | Anode (`+`) | `GPIO 23` through `220 Ω` resistor |
| Room Light LED | Cathode (`-`) | Common `GND` |
| Piezo Buzzer | Positive (`+`) / Negative (`-`) | `GPIO 25` / Common `GND` |
| 5 V Relay Module | `DC+` / `DC-` | External `5V +` / Common `GND` |
| 5 V Relay Module | `IN` | `GPIO 26`, plus `10 kΩ` pull-up resistor from `GPIO 26` to `3V3` |
| 5 V Relay Module | `COM` / `NO` | External `5V +` / DC Fan `+` (Fan `-` to `GND`, flyback diode cathode to Fan `+`, anode to `GND`) |

> [!IMPORTANT]
> Keep the `10 kΩ` pull-up resistor between `GPIO 26` and `3V3` so the active-LOW relay stays off while the ESP32 boots, and keep the flyback diode across the DC fan terminals to protect the relay contacts.

## Circuit Diagram

![ESP32 wiring for the Mini Smart Home sensors, relay fan, servo lock, LED, buzzer, and OLED](assets/mini-smart-home.png)

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package along with **DHT sensor library** (and **Adafruit Unified Sensor**), **ESP32Servo**, **Adafruit SSD1306**, and **Adafruit GFX Library** in Arduino IDE.
2. Open [50-mini-smart-home.ino](50-mini-smart-home.ino) and replace `YOUR_WIFI` and `YOUR_PASSWORD` with your 2.4 GHz Wi-Fi credentials.
3. Select **ESP32 Dev Module** and your board's serial port, then upload the sketch.
4. Open the Serial Monitor at `115200` baud to see the assigned `IP Address: ...` once connected to Wi-Fi, then open `http://<ESP32-IP>` in a browser on the same network.

## Check the Build

- Cover the LDR sensor (`< 30%` brightness) with **Automatic Light** `ON`; the LED on `GPIO 23` should turn **ON**, then turn **OFF** once brightness rises above `45%`.
- Click **Toggle Fan** (or warm the DHT11 to `>= 30 °C` with **Automatic Fan** `ON`); the relay should click and spin the 5 V fan.
- Click **Unlock** / **Lock** under Door Lock; the servo on `GPIO 13` should move between `90°` (**UNLOCKED**) and `0°` (**LOCKED**).
- Click **Arm** under Security and trigger the PIR sensor; the OLED and web page should show **SECURITY ALERT!** and the buzzer should sound until you click **Disarm**.

