# IoT-Based Battery Monitoring Using NodeMCU ESP8266 and KiwisIoT

## Project Overview

The IoT-Based Battery Monitoring System is designed to measure battery voltage using a NodeMCU ESP8266 and a 3-pin voltage sensor module.

The NodeMCU reads the battery voltage, calculates the corresponding voltage value, and sends the readings to the KiwisIoT platform through Wi-Fi.

Users can remotely monitor battery voltage using the KiwisIoT dashboard.

## Features

- Real-time battery voltage measurement.
- NodeMCU ESP8266-based monitoring.
- 3-pin voltage sensor interface.
- Wireless data transmission.
- KiwisIoT dashboard integration.
- Serial Monitor voltage display.
- Simple and low-cost implementation.

## Hardware Requirements

| No. | Component | Quantity |
|---|---|---:|
| 1 | NodeMCU ESP8266 | 1 |
| 2 | 3-Pin Voltage Sensor Module (S, +, −) | 1 |
| 3 | 3.7V Li-ion Battery | 1 |
| 4 | USB Cable | 1 |
| 5 | Jumper Wires | 1 set |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Library
- KiwisIoT Account
- Wi-Fi Connection

## Circuit Connections

### Voltage Sensor

| Sensor Pin | Connection |
|---|---|
| S | NodeMCU A0 |
| + | Battery Positive (+) |
| − | Battery Negative (−) and NodeMCU GND |

### NodeMCU Power

| NodeMCU Pin | Connection |
|---|---|
| USB | Computer or USB power source |
| GND | Common Ground |

**Important:** The connection table assumes the `+` and `−` pins are battery measurement inputs. Verify the pin functions of your actual module. Never connect battery positive directly to A0. Check the sensor output voltage and the NodeMCU ADC input limit before connecting.

## Working Principle

1. The voltage sensor measures the connected battery voltage.
2. The sensor provides a scaled analog output.
3. The NodeMCU reads the analog signal through A0.
4. The program calculates the battery voltage.
5. The voltage is displayed on the Serial Monitor.
6. The reading is transmitted to KiwisIoT using Wi-Fi.

## KiwisIoT Dashboard Configuration

| Channel | Parameter | Unit |
|---|---|---|
| 0 | Battery Voltage | V |

## Arduino Code

```cpp
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// WiFi Configuration
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// KiwisIoT Configuration
const char* topic = "YOUR_KIWISIOT_TOPIC";

KiwisIoT kiwisiot(ssid, password, topic);

#define VOLTAGE_PIN A0

// Assumes NodeMCU A0 range = 3.3V
// and voltage sensor ratio = 5:1
const float ADC_MAX_VALUE = 1023.0;
const float A0_MAX_VOLTAGE = 3.3;
const float SENSOR_RATIO = 5.0;

unsigned long previousMillis = 0;
const unsigned long interval = 2000;

float batteryVoltage = 0.0;

void setup() {
  Serial.begin(115200);

  Serial.println();
  Serial.println("IoT Battery Monitoring");
  Serial.println("System Starting...");

  kiwisiot.begin();

  Serial.println("System Ready");
}

void loop() {
  kiwisiot.run();

  if (millis() - previousMillis >= interval) {
    previousMillis = millis();

    int sensorValue = analogRead(VOLTAGE_PIN);

    float sensorVoltage =
      (sensorValue / ADC_MAX_VALUE) * A0_MAX_VOLTAGE;

    batteryVoltage = sensorVoltage * SENSOR_RATIO;

    Serial.println("-------------------------");

    Serial.print("ADC Reading: ");
    Serial.println(sensorValue);

    Serial.print("Battery Voltage: ");
    Serial.print(batteryVoltage, 2);
    Serial.println(" V");

    kiwisiot.send("0", batteryVoltage);
  }
}
```

**Calibration:** The example assumes a 5:1 sensor ratio and a NodeMCU board with a 3.3V A0 input range. Verify both values for your hardware and calibrate against a multimeter.

## Installation and Setup

1. Install Arduino IDE.
2. Install ESP8266 board support.
3. Install the KiwisIoT library.
4. Connect the voltage sensor to the battery and NodeMCU.
5. Enter your Wi-Fi credentials.
6. Enter your KiwisIoT topic.
7. Select NodeMCU 1.0 (ESP-12E Module).
8. Select the correct COM port.
9. Upload the program.
10. Open Serial Monitor at 115200 baud.
11. Monitor battery voltage on KiwisIoT.

## Expected Output

**Serial Monitor:**

```text
IoT Battery Monitoring
System Starting...
System Ready

-------------------------
ADC Reading: 230
Battery Voltage: 3.71 V
```

*Example output only; actual readings depend on the battery, sensor, and calibration.*

**KiwisIoT Dashboard:**
- Battery voltage displayed in volts.
- Live updates through Wi-Fi.
- Remote voltage monitoring.

## Applications

- IoT battery-powered devices.
- Portable electronic systems.
- Solar-powered projects.
- Embedded system applications.
- Battery voltage monitoring projects.

## Future Improvements

- Low-voltage warning notifications.
- Battery voltage history and data logging.
- Multiple battery monitoring.
- Mobile dashboard integration.
- Battery charging status monitoring using suitable additional hardware.

## Project Links:https://www.hackster.io/prakatheesh2105/iot-based-battery-monitoring-using-nodemcu-and-kiwisiot-3aeef6

- **KiwisIoT Platform:** https://kiwisiot.in/
- **GitHub – KiwisIoT Projects:** https://github.com/Kiwistron/KiwisIoT-Projects
