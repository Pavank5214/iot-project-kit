# Project 44 — RFID Attendance

## Overview

An ESP32 reads 13.56 MHz RFID cards and key fobs using an MFRC522 reader module to mark student attendance. When a tag is tapped, the 0.96-inch SSD1306 OLED displays **PRESENT**, **ALREADY**, or **UNKNOWN** for 2 seconds before returning to **SCAN CARD**, while a built-in web server shows the live attendance summary (total students, present count, absent count, and per-student status table) in any browser on the same Wi-Fi network.

## Hardware Required

| Component | Quantity | Notes |
| :--- | :---: | :--- |
| ESP32 Dev Module (30-pin) | 1 | ESP32-WROOM-32 board |
| RFID-RC522 Module + Cards/Tags | 1 | 13.56 MHz SPI reader powered from **3V3** (do not connect to 5 V) |
| 0.96-inch I²C OLED | 1 | 128 × 64 SSD1306, address `0x3C` (3.3 V logic and power) |
| Breadboard and jumper wires | 1 set | Share a common `GND` across ESP32, RC522, and OLED |
| USB data cable | 1 | Powers and programs the ESP32 |

## Circuit Connections

| Module | Pin | ESP32 |
| :--- | :--- | :--- |
| RFID-RC522 | `3.3V` | `3V3` |
| RFID-RC522 | `RST` | `GPIO 27` |
| RFID-RC522 | `GND` | `GND` |
| RFID-RC522 | `IRQ` | Not connected |
| RFID-RC522 | `MISO` | `GPIO 19` |
| RFID-RC522 | `MOSI` | `GPIO 23` |
| RFID-RC522 | `SCK` | `GPIO 18` |
| RFID-RC522 | `SDA` (SS) | `GPIO 5` |
| SSD1306 | `VDD` (or `VCC`) | `3V3` |
| SSD1306 | `GND` | `GND` |
| SSD1306 | `SDA` | `GPIO 21` |
| SSD1306 | `SCK` (or `SCL`) | `GPIO 22` |

> [!IMPORTANT]
> The MFRC522 is a 3.3 V device. Power it from the ESP32 **3V3** pin only.

## Circuit Diagram

![ESP32 wiring for the RFID-RC522 reader and SSD1306 OLED](assets/rfid-attendance.png)

## Setup & Configuration

1. Install the **esp32 by Espressif Systems** boards package along with the **MFRC522**, **Adafruit SSD1306**, and **Adafruit GFX Library** libraries in Arduino IDE.
2. Open [44-rfid-attendance.ino](44-rfid-attendance.ino) and replace `YOUR_WIFI` and `YOUR_PASSWORD` with your 2.4 GHz Wi-Fi credentials.
3. Select **ESP32 Dev Module** and your board's serial port, then upload the sketch.
4. Open the Serial Monitor at `115200` baud. Tap each RFID card on the reader to print its `Card UID:` in uppercase hex, then replace the placeholder UIDs (`"A1B2C3D4"`, `"11223344"`, `"55667788"`) and names in the `students[]` array and upload again.
5. Note the `IP Address: ...` printed in Serial Monitor once Wi-Fi connects, and open `http://<ESP32-IP>` in a browser on the same network (the page auto-refreshes every 2 seconds).

## Check the Build

- At startup, the OLED should show **SCAN CARD** / `Ready for attendance`, and the web dashboard should list all students as **Absent** in red.
- Tap a registered card once. The OLED should show **PRESENT** with the student's name for 2 seconds, and the dashboard should update that student to **Present** in green.
- Tap the same registered card again. The OLED should display **ALREADY** and `<name> - Present` without duplicating the count.
- Tap an unregistered card. The OLED should display **UNKNOWN** / `Card not registered`.

