# 🍺 ESP32 Kombucha Temperature Controller

A smart fermentation controller designed to keep Kombucha (or other ferments) at the perfect temperature. This project uses an **ESP32** to monitor liquid temperature and control a heating pad via a **PID algorithm**, ensuring stable temperatures without the wild swings associated with standard thermostats.

It features a **Web Interface** accessible via WiFi to monitor the status in real-time.

## 🌟 Features
*   **PID Control:** Uses Proportional-Integral-Derivative logic to pulse the heater, maintaining a stable temperature (default ~24°C).
*   **Web Dashboard:** View real-time Temperature, Relay Status, and Uptime via a phone or computer browser.
*   **Safety Cut-offs:** Automatically disables the heater if temperature readings are unreasonable (below 5°C or above 40°C), preventing accidents if the sensor fails.
*   **Dual Modes:** Can switch between PID mode and simple Threshold (Bang-Bang) mode.

## 🔌 Hardware Requirements

| Component | Description |
| :--- | :--- |
| **Microcontroller** | ESP32 Development Board (e.g., ESP32 DevKit V1) |
| **Temperature Sensor** | DS18B20 (Waterproof probe recommended for liquids) |
| **Actuator** | 5V Relay Module (to switch the heating pad) |
| **Heating Element** | Kombucha heating belt or seedling mat |
| **Resistor** | 4.7kΩ Pull-up resistor (for DS18B20) |
| **Power Supply** | 5V Micro USB for ESP32 |

### ⚡ Wiring / Pinout

The pins are defined at the top of the script.

| ESP32 Pin | Component Pin | Notes |
| :--- | :--- | :--- |
| **GPIO 4** | DS18B20 Data | Requires 4.7kΩ pull-up resistor between Data and 3.3V |
| **GPIO 5** | Relay IN | Controls the heating element |
| **3V3** | DS18B20 VCC | |
| **GND** | GND | Common ground for Sensor and Relay |
| **VIN/5V** | Relay VCC | Power for the Relay coil |

## 💻 Software & Libraries

This project uses the Arduino IDE. You must install the following libraries via the **Library Manager** or by downloading the `.zip`:

1.  **OneWire** (by Paul Stoffregen)
2.  **DallasTemperature** (by Miles Burton)
3.  **ESPAsyncWebServer** (by Hristo Gochkov)
    *   *Note: This also requires **AsyncTCP** to be installed.*
4.  **PID_v1_bc** (or standard `PID` by Brett Beauregard)
    *   *Note: If you use the standard PID library, change `#include <PID_v1_bc.h>` to `#include <PID_v1.h>` in the code.*

## ⚙️ Configuration & Constants

Before uploading, check the top of the `.ino` file to configure your network and settings.

### 1. WiFi Credentials (IMPORTANT)
**You must change these lines** to match your home network, or the ESP32 will not connect.
```cpp
const char* ssid = "YOUR_WIFI_NAME";       
const char* password = "YOUR_WIFI_PASSWORD"; 
```

### 2. Temperature Settings
| Constant | Default | Description |
| :--- | :--- | :--- |
| `tempThresholdLow` | `22.0` | Lower limit for simple ON/OFF mode. |
| `tempThresholdHigh` | `26.0` | Upper limit for simple ON/OFF mode. |
| **PID Setpoint** | `24.0` | Calculated automatically as the average of the Low/High thresholds. |

### 3. PID Tuning
If the heater oscillates too much or reacts too slowly, adjust these values:
```cpp
double Kp = 30; // Proportional (Reaction to current error)
double Ki = 2;  // Integral (Reaction to accumulated error/offset)
double Kd = 0;  // Derivative (Prediction of future error)
```

### 4. Control Loop
```cpp
#define TIMESTEP_MS 2000 // Reads sensor and updates PID every 2 seconds
```

## 🚀 Installation

1.  Clone this repository.
2.  Open the `.ino` file in Arduino IDE.
3.  Select your board: **Tools > Board > DOIT ESP32 DEVKIT V1** (or your specific model).
4.  Edit the `ssid` and `password` variables.
5.  Upload the code.
6.  Open the **Serial Monitor** (Baud Rate: **115200**).
7.  Note the IP address printed (e.g., `192.168.1.50`).
8.  Enter that IP address in your web browser to view the dashboard.

## ⚠️ Safety Warning

*   **Mains Voltage:** This project involves a relay switching 110V/220V for a heating mat. Ensure high-voltage wiring is enclosed in a proper case and isolated from the low-voltage ESP32.

## 📊 Serial Output Data
The device outputs CSV data over Serial for debugging or logging:
```text
Temperature, RelayState(0/1), PID_Output(0-255)
```
Example:
```text
23.50,1,145.00
```

## 📄 License
[MIT License](LICENSE)