# ESP32 IoT Environment Monitor

An ESP32-based environmental monitoring project that reads temperature and relative humidity from a DHT22 sensor, connects to Wi-Fi, and optionally publishes measurements to an MQTT broker.

This repository is being developed as a practical embedded-systems and IoT learning project.

## Features

- Temperature and relative-humidity measurement using a DHT22.
- Wi-Fi connectivity.
- JSON-formatted sensor readings.
- Optional MQTT publishing.
- Configurable sampling and publishing intervals.
- Credentials kept in a local, untracked configuration file.

## Hardware

- ESP32 development board.
- DHT22 (AM2302) temperature and humidity sensor.
- Breadboard and jumper wires.
- USB data cable.
- 10 kΩ pull-up resistor between DATA and 3.3 V if your DHT22 module does not include one.

## Wiring

| DHT22 | ESP32 |
|---|---|
| VCC | 3V3 |
| DATA | GPIO 4 |
| GND | GND |

See [docs/wiring.md](docs/wiring.md) for wiring notes.

## Software setup

1. Install [Visual Studio Code](https://code.visualstudio.com/).
2. Install the PlatformIO IDE extension.
3. Clone this repository and open its folder in VS Code.
4. Copy `include/config.example.h` to `include/config.h`.
5. Edit `include/config.h` and enter your Wi-Fi credentials.
6. If you want MQTT, set the broker address and port in the same file. Leave the broker host empty to run without MQTT.
7. Connect your ESP32 and select the correct PlatformIO upload port.
8. Build and upload the project.

PlatformIO installs the libraries declared in `platformio.ini`.

## MQTT

When enabled, the device publishes JSON measurements to:

`<MQTT_BASE_TOPIC>/telemetry`

Example payload:

```json
{
  "device": "esp32-environment-monitor",
  "temperature_c": 24.6,
  "humidity_percent": 48.2
}
```

See [docs/mqtt.md](docs/mqtt.md) for details.

## Configuration and security

- Never commit real Wi-Fi passwords, MQTT credentials, or private broker details.
- The local `include/config.h` file is ignored by Git.
- Use `include/config.example.h` as the template.

## Project status

**Stage 1 — Firmware foundation:** initial sensor, Wi-Fi, and optional MQTT implementation.

Planned improvements:
- Add an OLED display.
- Add sensor validation and reconnect diagnostics.
- Store measurements in a time-series database.
- Build a live web dashboard.
- Add unit tests for data formatting and sensor-independent logic.

## License

No license has been selected yet. All rights are reserved by default.
