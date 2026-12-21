# Hardware-free simulation and tests

## Python telemetry simulator

Python 3 is sufficient; no third-party packages are required.

Generate CSV telemetry:

```bash
python tools/simulate.py --duration 60 --interval 5
```

Generate one JSON object per line:

```bash
python tools/simulate.py --duration 60 --interval 5 --format jsonl
```

The simulator generates synthetic temperature and humidity values. It does not read a physical DHT22 sensor.

## Native C++ unit tests

The validation and MQTT JSON formatting helpers are isolated from ESP32-specific code.

```bash
pio test -e native
```

The tests cover DHT22 value boundaries, invalid floating-point values, JSON payload formatting, and insufficient output buffer handling.

## Firmware build

```bash
pio run -e esp32dev
```

A successful build validates compilation only. Sensor accuracy, Wi-Fi connectivity, and broker delivery still require the physical hardware and network configuration.
