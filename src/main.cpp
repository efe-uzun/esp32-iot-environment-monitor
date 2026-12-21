#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#include "config.h"
#include "telemetry.h"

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
#ifndef WIFI_RETRY_INTERVAL_MS
#define WIFI_RETRY_INTERVAL_MS 10000UL
#endif
#ifndef MQTT_RETRY_INTERVAL_MS
#define MQTT_RETRY_INTERVAL_MS 5000UL
#endif

#define DHT_TYPE DHT22
#define DEVICE_NAME "esp32-environment-monitor"

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

unsigned long lastSensorRead = 0;
unsigned long lastMqttPublish = 0;
unsigned long lastWifiAttempt = 0;
unsigned long lastMqttAttempt = 0;

float latestTemperature = NAN;
float latestHumidity = NAN;
bool hasValidReading = false;
bool wifiWasConnected = false;

bool mqttEnabled() {
  return String(MQTT_HOST).length() > 0;
}

void startWiFiConnection() {
  if (WiFi.status() == WL_CONNECTED ||
      millis() - lastWifiAttempt < WIFI_RETRY_INTERVAL_MS) {
    return;
  }

  lastWifiAttempt = millis();
  Serial.println("Starting Wi-Fi connection attempt...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void connectToMqtt() {
  if (!mqttEnabled() || WiFi.status() != WL_CONNECTED ||
      mqttClient.connected() ||
      millis() - lastMqttAttempt < MQTT_RETRY_INTERVAL_MS) {
    return;
  }

  lastMqttAttempt = millis();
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
  Serial.println(connected ? "connected." : "failed; retry scheduled.");
}

void readSensor() {
  const float humidity = dht.readHumidity();
  const float temperature = dht.readTemperature();

  if (!isValidEnvironmentReading(temperature, humidity)) {
    Serial.println("DHT22 returned an invalid/out-of-range reading.");
    hasValidReading = false;
    return;
  }

  latestHumidity = humidity;
  latestTemperature = temperature;
  hasValidReading = true;

  Serial.printf("Temperature: %.1f C | Humidity: %.1f %%\n",
                latestTemperature, latestHumidity);
}

void publishReading() {
  if (!mqttEnabled() || !mqttClient.connected() || !hasValidReading) {
    return;
  }

  char topic[128];
  const int topicLength = snprintf(
    topic, sizeof(topic), "%s/telemetry", MQTT_BASE_TOPIC
  );
  if (topicLength < 0 || static_cast<size_t>(topicLength) >= sizeof(topic)) {
    Serial.println("MQTT topic is too long; publish skipped.");
    return;
  }

  char payload[192];
  if (!formatEnvironmentPayload(DEVICE_NAME, latestTemperature,
                                latestHumidity, payload, sizeof(payload))) {
    Serial.println("Could not format MQTT payload; publish skipped.");
    return;
  }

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

  if (mqttEnabled()) {
    mqttClient.setServer(MQTT_HOST, MQTT_PORT);
    mqttClient.setBufferSize(256);
  } else {
    Serial.println("MQTT disabled; set MQTT_HOST in config.h to enable it.");
  }

  // Wi-Fi and MQTT reconnect attempts are non-blocking and rate-limited.
  startWiFiConnection();
}

void loop() {
  const unsigned long now = millis();
  const bool wifiConnected = WiFi.status() == WL_CONNECTED;

  if (wifiConnected && !wifiWasConnected) {
    Serial.print("Wi-Fi connected. IP: ");
    Serial.println(WiFi.localIP());
  } else if (!wifiConnected && wifiWasConnected) {
    Serial.println("Wi-Fi connection lost.");
  }
  wifiWasConnected = wifiConnected;

  if (!wifiConnected) {
    startWiFiConnection();
  }

  if (mqttEnabled()) {
    connectToMqtt();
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
