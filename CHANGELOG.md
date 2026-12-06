# Changelog

All notable changes to the ESP32 Weather Station are documented here.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## 1.0.0 - 2026-12-06

First public release.

### Added

- BME280 indoor weather station firmware: temperature, humidity and pressure pushed to
  IOT Hub every 60 seconds, with automatic Wi-Fi reconnect and serial logging.
- `config.example.h` template - Wi-Fi credentials and hub address now live in a
  gitignored `config.h`.
- CI build check with arduino-cli (ESP32 core, Adafruit BME280, Unified Sensor).
- English and Indonesian documentation.
