# ESP32-S3 SHT30 Wi-Fi Dashboard

## Project Overview

This project is an ESP32-S3 based IoT temperature and humidity monitoring
system. It reads environmental data from an SHT30 sensor through I2C
communication and displays real-time readings on a browser-based web dashboard
over Wi-Fi.

## Features

- Reads temperature and humidity from an SHT30 sensor
- Uses I2C communication with SDA on GPIO 8 and SCL on GPIO 9
- Connects the ESP32-S3 to Wi-Fi
- Hosts a local HTTP web server on port 80
- Displays live sensor readings in a browser
- Refreshes the dashboard every 2 seconds
- Shows humidity status as Comfortable, Humid, or High Humidity Warning

## Hardware Components

- ESP32-S3 development board
- SHT30 temperature and humidity sensor
- Breadboard
- Jumper wires
- USB data cable
- Computer with Arduino IDE

## Wiring Table

| SHT30 Pin | ESP32-S3 Pin |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 8 |
| SCL | GPIO 9 |

## System Architecture

```text
SHT30 Sensor
     |
     | I2C (SDA GPIO 8, SCL GPIO 9)
     v
ESP32-S3
     |
     | Wi-Fi / HTTP port 80
     v
Web Browser Dashboard
```

## How It Works

1. The ESP32-S3 starts I2C communication on GPIO 8 and GPIO 9.
2. The SHT30 sensor is initialized at I2C address `0x44`.
3. The board connects to the configured Wi-Fi network.
4. A local HTTP server starts on port 80.
5. When a browser requests the ESP32-S3 IP address, the board reads the sensor.
6. Temperature, humidity, and humidity status are inserted into an HTML page.
7. The browser reloads the page every 2 seconds to display fresh readings.

Humidity status is calculated using these ranges:

| Relative Humidity | Status |
| --- | --- |
| Below 70% | Comfortable |
| 70% to below 80% | Humid |
| 80% or higher | High Humidity Warning |

## Arduino Libraries Required

- `WiFi.h` (included with the ESP32 Arduino core)
- `Wire.h` (included with Arduino)
- Adafruit SHT31 Library
- Adafruit BusIO, if requested by the Arduino Library Manager

## Setup Instructions

1. Install the Arduino IDE.
2. Add ESP32 board support through the Arduino Boards Manager.
3. Install the **Adafruit SHT31 Library** through the Library Manager.
4. Install **Adafruit BusIO** if it is not installed automatically.
5. Connect the SHT30 sensor using the wiring table above.
6. Open `firmware/esp32_sht30_wifi_dashboard.ino`.
7. Replace the Wi-Fi placeholders locally:

   ```cpp
   const char* ssid = "YOUR_WIFI_NAME";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```

8. Select the correct ESP32-S3 board and serial port.
9. Upload the sketch and open Serial Monitor at `115200` baud.
10. Open the displayed local IP address in a browser on the same network.

> Security note: never commit your real Wi-Fi name or password to GitHub.

## Dashboard Screenshot

![ESP32-S3 SHT30 web dashboard](images/web_dashboard.png)

> Image checklist: add or replace `images/web_dashboard.png` with your final
> dashboard screenshot before publishing.

## Hardware Setup

![ESP32-S3 and SHT30 hardware setup](images/hardware_setup.jpg)

> Image checklist: add or replace `images/hardware_setup.jpg` with your final
> hardware photo before publishing.

## Future Improvements

- Update dashboard values with JavaScript without reloading the whole page
- Add historical charts and data logging
- Add configurable humidity thresholds
- Add Wi-Fi provisioning instead of hard-coded credentials
- Add MQTT or cloud dashboard integration
- Add a custom enclosure and portable power source

## Skills Demonstrated

- ESP32-S3 firmware development with Arduino
- I2C sensor communication
- Wi-Fi network connectivity
- Embedded HTTP server development
- Dynamic HTML generation
- Sensor validation and status logic
- Serial Monitor debugging
- Technical documentation and GitHub project organization

## Upload to GitHub

Run these commands from the project root after replacing `YOUR_USERNAME`:

```bash
git init
git add .
git commit -m "Initial commit: add ESP32-S3 SHT30 Wi-Fi dashboard"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/esp32-sht30-wifi-dashboard.git
git push -u origin main
```
