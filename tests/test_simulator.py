import unittest

from tools.simulate import generate_samples


class EnvironmentSimulatorTests(unittest.TestCase):
    def test_generates_expected_number_of_samples(self):
        self.assertEqual(len(list(generate_samples(20, 5))), 5)

    def test_temperature_and_humidity_stay_in_sensor_range(self):
        for row in generate_samples(120, 5):
            self.assertGreaterEqual(row["temperature_c"], -40.0)
            self.assertLessEqual(row["temperature_c"], 80.0)
            self.assertGreaterEqual(row["humidity_percent"], 0.0)
            self.assertLessEqual(row["humidity_percent"], 100.0)

    def test_final_sample_is_included(self):
        rows = list(generate_samples(12, 5))
        self.assertEqual(rows[-1]["time_s"], 12)

    def test_invalid_arguments_raise(self):
        with self.assertRaises(ValueError):
            list(generate_samples(0, 5))
        with self.assertRaises(ValueError):
            list(generate_samples(10, 0))


if __name__ == "__main__":
    unittest.main()
