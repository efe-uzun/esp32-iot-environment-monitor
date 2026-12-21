#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#include "config.h"

#ifndef DHT_PIN
#define DHT_PIN 4
#endif

#ifndef SENSOR_INTERVAL_MS
#define SENSOR_INTERVAL_MS 5000UL
#endif

#ifndef MQTT_PUBLISH_INTERVAL_MS
#define MQTT_PUBLISH_INTERVAL_MS 15000UL
#endif

#ifndef MQTT_BASE_TOPIC
#define MQTT_BASE_TOPIC "home/esp32-environment-monitor"
#endif

#define DHT_TYPE DHT22
#define DEVICE_NAME "esp32-environment-monitor"

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

unsigned long lastSensorRead = 0;
unsigned long lastMqttPublish = 0;

float latestTemperature = NAN;
float latestHumidity = NAN;
bool hasValidReading = false;

bool mqttEnabled() {
  return String(MQTT_HOST).length() > 0;
}

void connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.print("Connecting to Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const unsigned long startedAt = millis();
  while (WiFi.status() != WL_CONNECTED &&
         millis() - startedAt < 20000UL) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.print("Wi-Fi connected. IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println();
    Serial.println("Wi-Fi connection timed out; will retry.");
  }
}

void connectToMqtt() {
  if (!mqttEnabled() || WiFi.status() != WL_CONNECTED ||
      mqttClient.connected()) {
    return;
  }

  String clientId = String(DEVICE_NAME) + "-" +
                    String(static_cast<uint32_t>(ESP.getEfuseMac()), HEX);

  Serial.print("Connecting to MQTT...");

  bool connected;
  if (String(MQTT_USERNAME).length() > 0) {
    connected = mqttClient.connect(
      clientId.c_str(), MQTT_USERNAME, MQTT_PASSWORD
    );
  } else {
    connected = mqttClient.connect(clientId.c_str());
  }

  Serial.println(connected ? "connected." : "failed.");
}

void readSensor() {
  const float humidity = dht.readHumidity();
  const float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("DHT22 read failed; check wiring and sensor power.");
    hasValidReading = false;
    return;
  }

  latestHumidity = humidity;
  latestTemperature = temperature;
  hasValidReading = true;

  Serial.printf("Temperature: %.1f °C | Humidity: %.1f %%\n",
                latestTemperature, latestHumidity);
}

void publishReading() {
  if (!mqttEnabled() || !mqttClient.connected() || !hasValidReading) {
    return;
  }

  char topic[128];
  snprintf(topic, sizeof(topic), "%s/telemetry", MQTT_BASE_TOPIC);

  char payload[192];
  snprintf(
    payload,
    sizeof(payload),
    "{\"device\":\"%s\",\"temperature_c\":%.2f,\"humidity_percent\":%.2f}",
    DEVICE_NAME,
    latestTemperature,
    latestHumidity
  );

  if (mqttClient.publish(topic, payload)) {
    Serial.print("MQTT published: ");
    Serial.println(payload);
  } else {
    Serial.println("MQTT publish failed.");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("ESP32 IoT Environment Monitor starting...");

  dht.begin();
  connectToWiFi();

  if (mqttEnabled()) {
    mqttClient.setServer(MQTT_HOST, MQTT_PORT);
    connectToMqtt();
  } else {
    Serial.println("MQTT disabled; set MQTT_HOST in config.h to enable it.");
  }
}

void loop() {
  const unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {
    connectToWiFi();
  }

  if (mqttEnabled()) {
    if (!mqttClient.connected()) {
      connectToMqtt();
    }
    mqttClient.loop();
  }

  if (now - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = now;
    readSensor();
  }

  if (now - lastMqttPublish >= MQTT_PUBLISH_INTERVAL_MS) {
    lastMqttPublish = now;
    publishReading();
  }

  delay(10);
}
