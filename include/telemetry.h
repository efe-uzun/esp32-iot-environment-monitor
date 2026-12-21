#pragma once

#include <math.h>
#include <stddef.h>
#include <stdio.h>

struct EnvironmentReading {
  float temperatureC;
  float humidityPercent;
};

// DHT22 operating range: -40..80 C and 0..100 percent RH.
inline bool isValidEnvironmentReading(float temperatureC,
                                      float humidityPercent) {
  return isfinite(temperatureC) && isfinite(humidityPercent) &&
         temperatureC >= -40.0f && temperatureC <= 80.0f &&
         humidityPercent >= 0.0f && humidityPercent <= 100.0f;
}

// Formats a compact JSON telemetry payload. Device name is a compile-time
// identifier in this project and must not contain quotes or control chars.
inline bool formatEnvironmentPayload(const char* deviceName,
                                     float temperatureC,
                                     float humidityPercent,
                                     char* output,
                                     size_t outputSize) {
  if (deviceName == NULL || output == NULL || outputSize == 0 ||
      !isValidEnvironmentReading(temperatureC, humidityPercent)) {
    return false;
  }

  const int written = snprintf(
      output, outputSize,
      "{\"device\":\"%s\",\"temperature_c\":%.2f,\"humidity_percent\":%.2f}",
      deviceName, temperatureC, humidityPercent);
  return written >= 0 && static_cast<size_t>(written) < outputSize;
}
