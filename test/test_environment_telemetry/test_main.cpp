#include <unity.h>
#include <math.h>
#include <string.h>
#include "telemetry.h"

void test_valid_dht22_reading_is_accepted() {
  TEST_ASSERT_TRUE(isValidEnvironmentReading(23.5f, 48.0f));
  TEST_ASSERT_TRUE(isValidEnvironmentReading(-40.0f, 0.0f));
  TEST_ASSERT_TRUE(isValidEnvironmentReading(80.0f, 100.0f));
}

void test_invalid_sensor_values_are_rejected() {
  TEST_ASSERT_FALSE(isValidEnvironmentReading(NAN, 40.0f));
  TEST_ASSERT_FALSE(isValidEnvironmentReading(20.0f, NAN));
  TEST_ASSERT_FALSE(isValidEnvironmentReading(80.1f, 50.0f));
  TEST_ASSERT_FALSE(isValidEnvironmentReading(-40.1f, 50.0f));
  TEST_ASSERT_FALSE(isValidEnvironmentReading(20.0f, 100.1f));
  TEST_ASSERT_FALSE(isValidEnvironmentReading(20.0f, -0.1f));
}

void test_json_payload_is_formatted() {
  char output[160];
  TEST_ASSERT_TRUE(formatEnvironmentPayload(
      "test-device", 21.25f, 55.5f, output, sizeof(output)));
  TEST_ASSERT_EQUAL_STRING(
      "{\"device\":\"test-device\",\"temperature_c\":21.25,\"humidity_percent\":55.50}",
      output);
}

void test_payload_rejects_small_buffer() {
  char output[8];
  TEST_ASSERT_FALSE(formatEnvironmentPayload(
      "test-device", 21.25f, 55.5f, output, sizeof(output)));
}

void setup() {
  UNITY_BEGIN();
  RUN_TEST(test_valid_dht22_reading_is_accepted);
  RUN_TEST(test_invalid_sensor_values_are_rejected);
  RUN_TEST(test_json_payload_is_formatted);
  RUN_TEST(test_payload_rejects_small_buffer);
  UNITY_END();
}

void loop() {}
