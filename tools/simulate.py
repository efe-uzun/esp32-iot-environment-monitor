#!/usr/bin/env python3
"""Hardware-free DHT22 environment telemetry simulator."""

import argparse
import csv
import json
import math
import sys


def generate_samples(duration_s: int, interval_s: int):
    if duration_s <= 0 or interval_s <= 0:
        raise ValueError("duration and interval must be positive integers")
    times = list(range(0, duration_s + 1, interval_s))
    if times[-1] != duration_s:
        times.append(duration_s)

    for second in times:
        temperature = 22.0 + 2.0 * math.sin(second * math.pi / 30.0)
        humidity = 48.0 + 8.0 * math.sin(second * math.pi / 45.0 + 0.4)
        yield {
            "time_s": second,
            "device": "esp32-environment-monitor-simulator",
            "temperature_c": temperature,
            "humidity_percent": humidity,
        }


def main():
    parser = argparse.ArgumentParser(
        description="Generate synthetic DHT22 temperature and humidity telemetry."
    )
    parser.add_argument("--duration", type=int, default=60)
    parser.add_argument("--interval", type=int, default=5)
    parser.add_argument("--format", choices=("csv", "jsonl"), default="csv")
    args = parser.parse_args()

    rows = list(generate_samples(args.duration, args.interval))
    if args.format == "jsonl":
        for row in rows:
            print(json.dumps(row, separators=(",", ":")))
        return

    writer = csv.DictWriter(sys.stdout, fieldnames=list(rows[0].keys()))
    writer.writeheader()
    writer.writerows(rows)


if __name__ == "__main__":
    main()
