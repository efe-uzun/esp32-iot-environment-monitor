# Wiring — ESP32 and DHT22

## Pin connections

| DHT22 pin | ESP32 pin |
|---|---|
| VCC | 3V3 |
| DATA | GPIO 4 |
| GND | GND |

Check the pin labels on your particular sensor module before connecting it. Bare DHT22 sensors and breakout modules may have different physical layouts.

## Pull-up resistor

A bare DHT22 typically requires a 4.7 kΩ–10 kΩ pull-up resistor between DATA and 3.3 V. Many breakout boards already include this resistor.

## Important notes

- Power the sensor from 3.3 V when connecting its data line directly to the ESP32.
- Connect all grounds together.
- Do not connect the sensor data line to 5 V logic.
- Disconnect USB power before changing wiring.
- GPIO 4 is the default data pin in `include/config.example.h`; update `DHT_PIN` if you use another suitable GPIO.
