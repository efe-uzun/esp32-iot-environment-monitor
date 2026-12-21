# ESP32 IoT Environment Monitor

An ESP32-based IoT project for monitoring ambient temperature and relative humidity with a DHT22 sensor. The firmware connects to Wi-Fi and can optionally publish telemetry to an MQTT broker.

The repository includes reusable sensor-data validation and JSON formatting helpers, native C++ unit tests, a Python telemetry simulator, and an automated firmware build.

## Features

- DHT22 temperature and relative-humidity measurement.
- Wi-Fi station connection with non-blocking, rate-limited reconnect attempts.
- Optional MQTT publishing with reconnect throttling.
- JSON telemetry payloads.
- Sensor range and invalid-value validation.
- Hardware-free Python simulator (CSV or JSON Lines).
- Native C++ tests for validation and payload formatting.
- GitHub Actions build and test workflow.

## Hardware

- ESP32 development board.
- DHT22 (AM2302) sensor or breakout module.
- Breadboard and jumper wires.
- USB data cable.
- 10 kΩ pull-up resistor between DATA and 3.3 V if the sensor is a bare DHT22 and does not include one.

## Wiring

| DHT22 | ESP32 |
|---|---|
| VCC | 3V3 |
| DATA | GPIO 4 |
| GND | GND |

See [docs/wiring.md](docs/wiring.md). Check the pinout of the exact sensor module before connecting it.

## Repository structure

```text
.
├── .github/workflows/build.yml
├── docs/
│   ├── mqtt.md
│   ├── testing.md
│   └── wiring.md
├── include/
│   ├── config.example.h
│   └── telemetry.h
├── src/main.cpp
├── test/test_environment_telemetry/test_main.cpp
├── tests/test_simulator.py
└── tools/simulate.py
```

## Build firmware

1. Install [Visual Studio Code](https://code.visualstudio.com/) and the PlatformIO IDE extension.
2. Clone this repository and open it in VS Code.
3. Copy `include/config.example.h` to `include/config.h`.
4. Set your Wi-Fi credentials in the local `config.h` file.
5. Optionally set `MQTT_HOST`, port, and credentials. Leave `MQTT_HOST` empty to disable MQTT.
6. Build with PlatformIO:

```bash
pio run -e esp32dev
```

When the ESP32 and sensor are available, upload the firmware and open the serial monitor at 115200 baud.

## MQTT

When enabled, telemetry is published to:

`<MQTT_BASE_TOPIC>/telemetry`

Example:

```json
{"device":"esp32-environment-monitor","temperature_c":24.6,"humidity_percent":48.2}
```

See [docs/mqtt.md](docs/mqtt.md). The example uses unencrypted MQTT and is intended for a trusted local network, not a public broker.

## Run without hardware

Generate synthetic telemetry with Python 3:

```bash
python tools/simulate.py --duration 60 --interval 5
python tools/simulate.py --duration 60 --interval 5 --format jsonl
```

These are simulated values, not physical sensor measurements.

## Tests

Run native C++ tests:

```bash
pio test -e native
```

Run Python simulator tests:

```bash
python -m unittest discover -s tests -v
```

GitHub Actions builds the ESP32 firmware and runs both test suites on pushes to `main`.

## Project status

**Software implementation:** firmware, Wi-Fi/MQTT reconnection logic, sensor validation, JSON telemetry formatting, simulator, tests, and CI.

**Hardware validation:** pending a physical ESP32 + DHT22 setup. No physical sensor measurements or end-to-end MQTT hardware results are claimed.

## Security

- Never commit real Wi-Fi or MQTT credentials.
- `include/config.h` is excluded by `.gitignore`.
- Do not expose an unauthenticated MQTT broker to the public internet.

## License

No open-source license has been selected. All rights reserved by default.
