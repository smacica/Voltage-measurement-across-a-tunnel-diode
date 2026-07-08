# 📉 Tunnel Diode Measurement & Logging Device

An Arduino-based, high-precision measuring device and data logger designed to capture and analyze the voltage characteristics of a tunnel diode. The system records high-resolution analog data, timestamps it in real-time, displays live metrics, and stores the results on an SD card for further analysis (such as plotting I-V characteristic curves).

## ✨ Features

- **High-Resolution Measurements:** Supports 16-bit (ADS1115) or 18-bit (MCP3424) ADC via I2C to precisely capture the subtle voltage drops and negative resistance regions of the tunnel diode.
- **Real-Time Timestamping:** Integrated DS3231 RTC ensures every measurement is accurately logged with a date and time.
- **Local Storage:** Automatic data logging to a Micro SD card in CSV format via SPI interface.
- **Live Display:** 1.3" OLED (128x64) screen provides crisp, real-time visual feedback of the current measurements.
- **I2C Diagnostics:** Built-in support for a BME280 environmental sensor to easily verify and troubleshoot the I2C communication bus before running diode tests.

---

## 🛠️ Hardware Components

The project is modular and utilizes the following components:

| Component | Description | Interface |
| :--- | :--- | :--- |
| **Microcontroller** | Any Arduino-compatible board (Uno, Nano, Mega, etc.) | - |
| **ADC Module** | ADS1115 (16-bit) OR MCP3424 (18-bit) | I2C |
| **RTC Module** | DS3231 with AT24C32 EEPROM | I2C |
| **Display** | 1.3" OLED LCD Module (128x64, SH1106/SSD1306) | I2C |
| **Storage** | Micro SD TF Card Reader Module | SPI |
| **Diagnostic Sensor** | BME280 Temperature/Humidity/Pressure Module | I2C |

---

## 🔌 Wiring Guide (General Arduino)

### I2C Bus Connection (Shared by ADC, RTC, OLED, and BME280)
* **VCC** ➡️ 3.3V / 5V (depending on module specifications)
* **GND** ➡️ GND
* **SDA** ➡️ Arduino SDA (Pin A4 on Uno/Nano)
* **SCL** ➡️ Arduino SCL (Pin A5 on Uno/Nano)

### SPI Connection (Micro SD Card Module)
* **VCC** ➡️ 5V / 3.3V
* **GND** ➡️ GND
* **MISO** ➡️ Arduino Pin 12 (Uno/Nano)
* **MOSI** ➡️ Arduino Pin 11 (Uno/Nano)
* **SCK** ➡️ Arduino Pin 13 (Uno/Nano)
* **CS (SS)** ➡️ Arduino Pin 10 (or any digital pin configured in code)

---

## 🚀 Getting Started

### 1. Prerequisites & Libraries
Ensure you have the following libraries installed in your Arduino IDE:
- `Wire.h` (Built-in for I2C)
- `SPI.h` (Built-in for SPI)
- `SD.h` (Built-in for SD Card)
- `Adafruit_ADS1X15` (If using ADS1115)
- `RTClib` (by Adafruit for DS3231)
- `U8g2` or `Adafruit_SSD1306` (For the 1.3" OLED)
- `Adafruit_BME280` (For I2C diagnostic testing)

### 2. Setup & Testing
1. **Verify I2C Communication:** Connect the BME280 sensor to the I2C lines and run an I2C scanner sketch to confirm its address (usually `0x76` or `0x77`). This ensures your hardware bus is working correctly.
2. **Connect the Core Modules:** Wire up the high-resolution ADC, RTC, OLED, and the SD Card module according to the wiring guide.
3. **Flash the Firmware:** Open the project `.ino` file, configure your specific ADC choice (ADS1115 or MCP3424), and upload it to your Arduino.
4. **Data Extraction:** Insert a FAT16/FAT32 formatted Micro SD card. The device will generate a data log file (e.g., `LOGGER.CSV`) which can be opened directly in Excel, MATLAB, or Python for plotting the tunnel diode's unique curves.

---

## 📝 License

This project is open-source and available under the [MIT License](LICENSE).
