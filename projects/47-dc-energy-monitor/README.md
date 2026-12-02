# Project 47 — DC Energy Monitor

## Overview

An ESP32 measures DC voltage, current, power, and cumulative energy (`Wh`) once per second using two 12-bit ADC channels with 32-sample averaging. `GPIO 35` (`ADC_11db`) reads the supply voltage through a `10 kΩ` / `10 kΩ` divider (`DIVIDER_RATIO = 2.0`), while `GPIO 34` (`ADC_0db`) measures the voltage drop across a `1.00 Ω` low-side shunt resistor in series with a `100 Ω` test load.

The 0.96-inch SSD1306 OLED and Serial Monitor display live load voltage (`V`), current (`mA`), power (`W`), and energy (`Wh`), while a built-in web server presents a 4-card dashboard on your local Wi-Fi network (auto-refreshing every 2 seconds) with a **Reset Energy** button (`POST /reset`).

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-32 board |
| 5 V DC Power Supply | 1 | External 5 V DC source for the monitored load circuit (shares common `GND` with ESP32) |
| `100 Ω` Resistor | 1 | Test DC load |
| `1.00 Ω` Resistor | 1 | Low-side current-sense shunt resistor |
| `10.0 kΩ` Resistors | 2 | 2:1 voltage divider feeding `GPIO 35` |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C` (3.3 V logic and power) |
| Breadboard and jumper wires | 1 set | Share a common `GND` across ESP32, DC supply `-`, dividers, and OLED |
| USB data cable | 1 | Powers and programs the ESP32 |

## Circuit Connections

| Node / Module | Connection | ESP32 / Circuit |
| :--- | :--- | :--- |
| 5 V DC Supply | `-` (Negative) | Common `GND` (ESP32 `GND`, shunt low side, bottom `10 kΩ` divider leg) |
| 5 V DC Supply | `+` (Positive) | Top of `100 Ω` load resistor and top of first `10 kΩ` divider resistor |
| Voltage Divider | Midpoint between the two `10 kΩ` resistors | `GPIO 35` (`VOLTAGE_PIN`) |
| Current Shunt | Junction between `100 Ω` load and `1.00 Ω` shunt | `GPIO 34` (`CURRENT_PIN`) |
| Current Shunt | Other side of `1.00 Ω` shunt | Common `GND` |
| SSD1306 | `VDD` (or `VCC`) | `3V3` |
| SSD1306 | `GND` | `GND` |
| SSD1306 | `SDA` | `GPIO 21` |
| SSD1306 | `SCK` (or `SCL`) | `GPIO 22` |

> [!NOTE]
> `GPIO 34` uses `ADC_0db` attenuation for finer resolution on small shunt drops (up to ~0.95 V), and `GPIO 35` uses `ADC_11db` behind the 2:1 divider. Do not exceed ~6 V on the monitored supply with `10 kΩ` / `10 kΩ` resistors so `GPIO 35` stays within 3.3 V.

## Circuit Diagram

![ESP32 wiring for the DC shunt current sense, voltage divider, and SSD1306 OLED](assets/dc-energy-monitor.png)

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package and the **Adafruit SSD1306** and **Adafruit GFX Library** libraries in Arduino IDE.
2. Open [47-dc-energy-monitor.ino](47-dc-energy-monitor.ino) and replace `YOUR_WIFI` and `YOUR_PASSWORD` with your 2.4 GHz Wi-Fi credentials.
3. Adjust `SHUNT_RESISTANCE` or `DIVIDER_RATIO` if you change resistor values.
4. Select **ESP32 Dev Module** and your board's serial port, then upload the sketch.
5. Open the Serial Monitor at `115200` baud to see live readings and the assigned `IP Address: ...`, then open `http://<ESP32-IP>` in a browser on the same network.

## Check the Build

- With the 5 V supply connected across the `100 Ω` load + `1.00 Ω` shunt, the OLED, Serial Monitor, and web dashboard should report roughly `4.95 V` load voltage, `~49.5 mA` current, `~0.245 W` power, and steadily increasing `Wh` energy.
- Disconnect the 5 V supply `+` lead. Voltage, current, and power should drop near zero and energy accumulation should pause.
- Click **Reset Energy** on the web page. The `Energy` card and OLED readout should reset to `0.0000 Wh`.

