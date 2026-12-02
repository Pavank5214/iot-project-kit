# Components Needed — Complete 50-Project Kit List 🧰

This is the complete **Bill of Materials (BOM)** for building all **50 projects** in the **IoT Learning Kit** (`01`–`50`), organized into:
1. [Master Kit Shopping List](#-master-kit-shopping-list-complete-bom) — total quantities needed if you build every project one at a time.
2. [Per-Project Components Breakdown](#-per-project-components-breakdown-projects-0150) — exact parts needed for each individual project.

---

## 🛒 Master Kit Shopping List (Complete BOM)

### 1. Microcontrollers, Power & Prototyping

| Component | Qty | Specifications / Notes | Used in Projects |
| :--- | :---: | :--- | :--- |
| **Arduino Uno R3** | 1 | ATmega328P board + USB-A to Type-B cable | 01–29 |
| **ESP32 Dev Module (30-Pin)** | 1 | ESP32-WROOM-32 dual-core 2.4 GHz Wi-Fi + Bluetooth + USB cable | 30–50 |
| **Solderless Breadboard** | 1 | 830 tie-points (or 400 tie-points) | 01–50 |
| **Jumper Wires (M-to-M)** | 40 | Male-to-Male DuPont prototyping wires | 01–50 |
| **Jumper Wires (M-to-F)** | 20 | Male-to-Female DuPont wires (for module headers) | 02–50 |
| **Jumper Wires (F-to-F)** | 10 | Female-to-Female DuPont wires (optional direct connects) | Optional |
| **External 5 V DC Power Supply** | 1 | 5 V 1 A / 2 A adapter or battery pack (share `GND` with ESP32) | 35, 36, 38, 47, 48, 50 |

### 2. Displays

| Component | Qty | Specifications / Notes | Used in Projects |
| :--- | :---: | :--- | :--- |
| **0.96" I2C OLED Display** | 1 | 128×64 SSD1306, I2C address `0x3C` (`VCC`/`VDD`, `GND`, `SCK`/`SCL`, `SDA`) | 03, 06–50 |
| **1-Digit 7-Segment Display** | 1 | **Common Cathode (CC)**, 10-pin through-hole | 04 |

### 3. Sensors & Input Modules

| Component | Qty | Specifications / Notes | Used in Projects |
| :--- | :---: | :--- | :--- |
| **DHT11 Temp & Humidity Sensor** | 1 | 3-pin module (`VCC`, `DATA`, `GND`; works at 3.3 V & 5 V) | 08, 09, 22, 30, 34, 36, 49, 50 |
| **HC-SR04 Ultrasonic Sensor** | 1 | 4-pin (`VCC`, `TRIG`, `ECHO`, `GND`); use `1 kΩ`/`2 kΩ` divider on `ECHO` for ESP32 | 10, 11, 14, 28, 38, 42, 43 |
| **PIR Motion Sensor (HC-SR501)** | 1 | 3-pin (`+`/VCC, `D`/OUT, `-`/GND) | 12, 23, 32, 45, 49, 50 |
| **Magnetic Reed Switch** | 1 | LM393 module or 2-wire reed switch + companion bar magnet | 13, 33, 45 |
| **Raindrop Sensor Module (YL-83)** | 1 | Rain sensing plate + LM393 comparator board (`AO`/`DO`) | 15, 39 |
| **Water Level Sensor Module** | 1 | Analog resistive depth probe (`S`, `+`, `-`) | 16 |
| **Water Leakage Sensor Module** | 1 | Moisture plate + LM393 comparator (`DO`) | 17 |
| **Soil Moisture Sensor Module** | 1 | 2-prong soil probe + LM393 comparator (`AO`) | 18, 34, 35 |
| **IR Flame Sensor Module** | 1 | 760–1100 nm photodiode + LM393 comparator (`DO`) | 19 |
| **MQ-2 Gas & Smoke Sensor** | 1 | Combustible gas / smoke module (`DO`) | 20 |
| **MQ-135 Air Quality Sensor** | 1 | Indoor VOC / gas module (`AO`, powered from `VIN` 5 V) | 40 |
| **LDR Light Sensor Module** | 1 | Photoresistor + LM393 comparator (`AO` & `DO`) | 21, 23, 24, 37, 41, 49, 50 |
| **RC522 RFID Reader + Cards/Tags** | 1 | 13.56 MHz SPI reader (3.3 V only) + 2–3 MIFARE cards/fobs | 27, 44 |
| **SW-520D Tilt Sensor Module** | 1 | Ball-switch inclination sensor + LM393 (`DO`) | 29 |
| **YF-S201 Water Flow Sensor** | 1 | 1–30 L/min Hall-effect pulse sensor (5 V; `1 kΩ`/`2 kΩ` divider on signal for ESP32) | 46 |
| **4×4 Matrix Membrane Keypad** | 1 | 16-key matrix, 8-pin header | 26 |
| **Tactile Pushbuttons** | 3 | 6×6 mm momentary switches | 03, 04, 06, 07, 25, 48 |

### 4. Actuators, Audio & Indicators

| Component | Qty | Specifications / Notes | Used in Projects |
| :--- | :---: | :--- | :--- |
| **Piezo Buzzer** | 1 | 5 V buzzer (`+` and `-` pins) | 07, 09, 11–15, 17, 19, 20, 29, 43, 45, 50 |
| **3-in-1 Traffic Light LED Module** | 1 | Integrated Red/Yellow/Green LED board with onboard resistors | 02, 11 |
| **5mm LEDs (Assorted)** | 5 | Red, Green, Yellow, White standard 5 mm LEDs | 01, 11, 21, 23, 24, 31, 37, 50 |
| **4-Pin RGB LED** | 1 | **Common Cathode** 5 mm RGB LED | 05 |
| **SG90 Micro Servo Motor** | 1 | 9 g 180° positional servo + horns | 25–28, 48, 50 |
| **5 V 1-Channel Relay Module** | 1 | Optocoupler-isolated `JQC-3F-T73` (active-LOW trigger) | 35, 36, 38, 50 |
| **5 V DC Cooling Fan** | 1 | 5 V brushless DC fan | 22, 36, 50 |
| **Mini Submersible Water Pump + Tubing** | 1 | 2.5–6 V DC pump + flexible silicone tubing | 35, 38 |

### 5. Passive & Protection Components

| Component | Qty | Specifications / Notes | Used in Projects |
| :--- | :---: | :--- | :--- |
| **220 Ω Resistors** | 10 | 1/4 W — current limiting for LEDs & 7-segment display | 01, 04, 05, 31, 37, 50 |
| **1 kΩ Resistors** | 5 | 1/4 W — 5 V to 3.3 V voltage divider top leg | 42, 43, 46 |
| **2 kΩ Resistors** | 5 | 1/4 W — 5 V to 3.3 V voltage divider bottom leg | 42, 43, 46 |
| **10 kΩ Resistors** | 5 | 1/4 W — 2:1 ADC divider (Project 47) & relay `IN` pull-up (Project 50) | 47, 50 |
| **100 Ω Resistor** | 1 | 1/4 W or 1/2 W — DC test load | 47 |
| **1.00 Ω Resistor** | 1 | 1/4 W or 1/2 W — low-side current-sense shunt | 47 |
| **Flyback Diode (`1N4007`)** | 1 | Reverse-bias inductive spike protection across DC fan | 50 |

---

## 📋 Per-Project Components Breakdown (Projects 01–50)

| # | Project | Controller | Components Needed |
| :-: | :--- | :---: | :--- |
| **01** | [LED Blinking](projects/01-led-blinking/) | Arduino Uno | 1× 5mm LED, (optional 220Ω resistor), breadboard & jumpers |
| **02** | [Traffic Light Controller](projects/02-traffic-light/) | Arduino Uno | 1× 3-LED Traffic Light Module, 4× jumper wires |
| **03** | [Rock Paper Scissors](projects/03-rock-paper-scissors/) | Arduino Uno | 1× 0.96" SSD1306 OLED, 3× tactile pushbuttons, breadboard & jumpers |
| **04** | [Electronic Die](projects/04-electronic-dice/) | Arduino Uno | 1× 1-Digit 7-Segment Display (CC), 1× pushbutton, 7× 220Ω resistors, breadboard & jumpers |
| **05** | [RGB Mood Lamp](projects/05-rgb-mood-lamp/) | Arduino Uno | 1× Common-Cathode RGB LED, 3× 220Ω resistors, breadboard & jumpers |
| **06** | [Digital Stopwatch](projects/06-digital-stopwatch/) | Arduino Uno | 1× 0.96" SSD1306 OLED, 3× tactile pushbuttons, breadboard & jumpers |
| **07** | [Buzzer Reaction Game](projects/07-buzzer-reaction-game/) | Arduino Uno | 1× 0.96" SSD1306 OLED, 1× pushbutton, 1× piezo buzzer, breadboard & jumpers |
| **08** | [Weather Monitor](projects/08-weather-monitor/) | Arduino Uno | 1× DHT11 sensor, 1× 0.96" SSD1306 OLED, breadboard & jumpers |
| **09** | [Temperature Alarm](projects/09-temperature-alarm/) | Arduino Uno | 1× DHT11 sensor, 1× piezo buzzer, 1× 0.96" SSD1306 OLED, breadboard & jumpers |
| **10** | [Digital Distance Meter](projects/10-distance-meter/) | Arduino Uno | 1× HC-SR04 ultrasonic sensor, 1× 0.96" SSD1306 OLED, breadboard & jumpers |
| **11** | [Smart Parking Indicator](projects/11-parking-indicator/) | Arduino Uno | 1× HC-SR04 sensor, 1× Traffic Light module (or 3× LEDs), 1× buzzer, 1× OLED |
| **12** | [Motion Alarm](projects/12-motion-alarm/) | Arduino Uno | 1× PIR motion sensor, 1× piezo buzzer, 1× 0.96" SSD1306 OLED, breadboard & jumpers |
| **13** | [Door Alarm](projects/13-door-alarm/) | Arduino Uno | 1× Magnetic reed switch + magnet, 1× piezo buzzer, 1× 0.96" SSD1306 OLED |
| **14** | [Touchless Doorbell](projects/14-touchless-doorbell/) | Arduino Uno | 1× HC-SR04 ultrasonic sensor, 1× piezo buzzer, 1× 0.96" SSD1306 OLED |
| **15** | [Rain Alarm](projects/15-rain-alarm/) | Arduino Uno | 1× Raindrop sensor module, 1× piezo buzzer, 1× 0.96" SSD1306 OLED |
| **16** | [Water Level Indicator](projects/16-water-level/) | Arduino Uno | 1× Water level sensor module, 1× 0.96" SSD1306 OLED, breadboard & jumpers |
| **17** | [Water Leakage Alarm](projects/17-water-leakage-alarm/) | Arduino Uno | 1× Water leak sensor module, 1× piezo buzzer, 1× 0.96" SSD1306 OLED |
| **18** | [Soil Moisture Meter](projects/18-soil-moisture/) | Arduino Uno | 1× Soil moisture sensor module, 1× 0.96" SSD1306 OLED, breadboard & jumpers |
| **19** | [Flame Alarm](projects/19-flame-alarm/) | Arduino Uno | 1× IR flame sensor module, 1× piezo buzzer, 1× 0.96" SSD1306 OLED |
| **20** | [Gas & Smoke Alarm](projects/20-gas-smoke-alarm/) | Arduino Uno | 1× MQ-2 gas/smoke sensor, 1× piezo buzzer, 1× 0.96" SSD1306 OLED |
| **21** | [Automatic Night Lamp](projects/21-night-lamp/) | Arduino Uno | 1× LDR light sensor module, 1× 5mm LED, 1× 0.96" SSD1306 OLED |
| **22** | [Automatic Fan](projects/22-automatic-fan/) | Arduino Uno | 1× DHT11 sensor, 1× 5 V DC fan / driver module, 1× 0.96" SSD1306 OLED |
| **23** | [Smart Room Light](projects/23-automatic-room-light/) | Arduino Uno | 1× PIR sensor, 1× LDR module, 1× 5mm LED, 1× 0.96" SSD1306 OLED |
| **24** | [Smart Street Light](projects/24-smart-street-light/) | Arduino Uno | 1× LDR light sensor module, 1× 5mm LED, 1× 0.96" SSD1306 OLED |
| **25** | [Smart Servo Door](projects/25-servo-door/) | Arduino Uno | 1× SG90 servo motor, 1× tactile pushbutton, 1× 0.96" SSD1306 OLED |
| **26** | [Keypad Door Lock](projects/26-keypad-door-lock/) | Arduino Uno | 1× 4×4 matrix keypad, 1× SG90 servo motor, 1× 0.96" SSD1306 OLED |
| **27** | [Smart RFID Door](projects/27-rfid-door/) | Arduino Uno | 1× RC522 RFID reader + cards/fobs, 1× SG90 servo motor, 1× 0.96" SSD1306 OLED |
| **28** | [Smart Touchless Dustbin](projects/28-smart-dustbin/) | Arduino Uno | 1× HC-SR04 ultrasonic sensor, 1× SG90 servo motor, 1× 0.96" SSD1306 OLED |
| **29** | [Tilt Alarm](projects/29-tilt-alarm/) | Arduino Uno | 1× SW-520D tilt sensor module, 1× piezo buzzer, 1× 0.96" SSD1306 OLED |
| **30** | [Wi-Fi Temperature Monitor](projects/30-wifi-temperature-monitor/) | ESP32 | 1× DHT11 sensor, 1× 0.96" SSD1306 OLED, USB cable |
| **31** | [Wi-Fi LED Controller](projects/31-wifi-led-control/) | ESP32 | 1× 5mm LED, 1× 220Ω resistor, 1× 0.96" SSD1306 OLED, USB cable |
| **32** | [Wi-Fi Motion Monitor](projects/32-wifi-motion-monitor/) | ESP32 | 1× HC-SR501 PIR sensor, 1× 0.96" SSD1306 OLED, USB cable |
| **33** | [Wi-Fi Door Monitor](projects/33-wifi-door-monitor/) | ESP32 | 1× Magnetic reed switch module + magnet, 1× 0.96" SSD1306 OLED, USB cable |
| **34** | [IoT Smart Plant Monitor](projects/34-wifi-plant-monitor/) | ESP32 | 1× Soil moisture sensor, 1× DHT11 sensor, 1× 0.96" SSD1306 OLED, USB cable |
| **35** | [Automatic Plant Watering](projects/35-automatic-water-pump/) | ESP32 | 1× Soil sensor, 1× 5 V relay, 1× mini water pump + tubing, 1× external 5 V supply, 1× OLED |
| **36** | [Wi-Fi Smart Fan](projects/36-wifi-smart-fan/) | ESP32 | 1× DHT11 sensor, 1× 5 V relay, 1× 5 V DC fan, 1× external 5 V supply, 1× OLED |
| **37** | [Smart Night Lamp](projects/37-smart-night-lamp/) | ESP32 | 1× LDR sensor module, 1× 5mm LED, 1× 220Ω resistor, 1× 0.96" SSD1306 OLED |
| **38** | [Smart Water Tank](projects/38-smart-water-tank/) | ESP32 | 1× HC-SR04 sensor, 1× 5 V relay, 1× DC water pump, 1× external DC supply, 1× OLED |
| **39** | [Wi-Fi Rain Monitor](projects/39-wifi-rain-monitor/) | ESP32 | 1× Raindrop sensor module (YL-83), 1× 0.96" SSD1306 OLED, USB cable |
| **40** | [Wi-Fi Air Quality Monitor](projects/40-wifi-air-quality-monitor/) | ESP32 | 1× MQ-135 air quality sensor, 1× 0.96" SSD1306 OLED, USB cable |
| **41** | [Wi-Fi Light Exposure Logger](projects/41-wifi-light-exposure-logger/) | ESP32 | 1× LM393 LDR module (3.3 V), 1× 0.96" SSD1306 OLED, USB cable |
| **42** | [Smart Parking](projects/42-smart-parking/) | ESP32 | 1× HC-SR04 sensor, 1× 1kΩ & 1× 2kΩ resistors, 1× 0.96" SSD1306 OLED |
| **43** | [IoT Dustbin](projects/43-iot-dustbin/) | ESP32 | 1× HC-SR04 sensor, 1× piezo buzzer, 1× 1kΩ & 1× 2kΩ resistors, 1× 0.96" SSD1306 OLED |
| **44** | [RFID Attendance](projects/44-rfid-attendance/) | ESP32 | 1× RFID-RC522 reader + cards/tags, 1× 0.96" SSD1306 OLED |
| **45** | [Smart Door Security](projects/45-smart-door-security/) | ESP32 | 1× 2-wire reed switch + magnet, 1× PIR sensor, 1× piezo buzzer, 1× 0.96" SSD1306 OLED |
| **46** | [Water Usage Monitor](projects/46-water-usage-monitor/) | ESP32 | 1× YF-S201 water flow sensor, 1× 1kΩ & 1× 2kΩ resistors, 1× 0.96" SSD1306 OLED |
| **47** | [DC Energy Monitor](projects/47-dc-energy-monitor/) | ESP32 | 1× 5 V DC supply, 1× 100Ω load, 1× 1.00Ω shunt, 2× 10kΩ resistors, 1× 0.96" SSD1306 OLED |
| **48** | [Smart Pet Feeder](projects/48-smart-pet-feeder/) | ESP32 | 1× SG90 servo motor, 1× external 5 V supply, 1× pushbutton, 1× 0.96" SSD1306 OLED |
| **49** | [Smart Classroom Monitor](projects/49-smart-classroom-monitor/) | ESP32 | 1× DHT11 sensor, 1× PIR sensor, 1× LDR module, 1× 0.96" SSD1306 OLED |
| **50** | [Mini Smart Home](projects/50-mini-smart-home/) | ESP32 | 1× external 5 V supply, 1× DHT11, 1× LDR, 1× PIR, 1× OLED, 1× SG90 servo, 1× 5 V relay, 1× 5 V fan, 1× 1N4007 diode, 1× LED, 1× 220Ω, 1× 10kΩ, 1× buzzer |
