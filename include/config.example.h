#pragma once

// Copy this file to config.h and enter your local settings.
// Do not commit config.h: it is excluded by .gitignore.

#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// Leave MQTT_HOST empty ("") to disable MQTT publishing.
#define MQTT_HOST ""
#define MQTT_PORT 1883
#define MQTT_USERNAME ""
#define MQTT_PASSWORD ""

// Topic prefix; the firmware publishes to <prefix>/telemetry.
#define MQTT_BASE_TOPIC "home/esp32-environment-monitor"

// DHT22 data pin.
#define DHT_PIN 4

// Sensor sampling interval.
#define SENSOR_INTERVAL_MS 5000UL

// MQTT publishing interval.
#define MQTT_PUBLISH_INTERVAL_MS 15000UL
