# MQTT configuration

MQTT publishing is optional. The firmware reads the sensor and connects to Wi-Fi even when MQTT is disabled.

## Enable MQTT

In your local, untracked `include/config.h` file, set:

```cpp
#define MQTT_HOST "192.168.1.10"
#define MQTT_PORT 1883
#define MQTT_USERNAME ""
#define MQTT_PASSWORD ""
#define MQTT_BASE_TOPIC "home/esp32-environment-monitor"
```

Replace the host with the address of a broker reachable from the ESP32 on your network. Configure credentials if your broker requires them.

## Topic

The firmware publishes to:

`<MQTT_BASE_TOPIC>/telemetry`

For the example base topic, this is:

`home/esp32-environment-monitor/telemetry`

## Example payload

```json
{
  "device": "esp32-environment-monitor",
  "temperature_c": 24.6,
  "humidity_percent": 48.2
}
```

The example uses an unencrypted MQTT connection. Use it only on a trusted network for initial experiments; do not expose an unauthenticated broker to the public internet.
