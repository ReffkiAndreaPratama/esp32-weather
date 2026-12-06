# ESP32 Weather Station

**A tiny indoor weather station: BME280 on an ESP32 pushes temperature, humidity and
pressure to [IOT Hub](https://github.com/ReffkiAndreaPratama/iot-hub) every minute.**

```
ESP32 + BME280 ──Wi-Fi──► PC (iot-hub :8745) ──► dashboard
```

The readings show up live on the hub dashboard (and any other dashboard connected to it).

![Platform: ESP32](https://img.shields.io/badge/platform-ESP32-E7352C)
![Arduino: BME280](https://img.shields.io/badge/libraries-Adafruit%20BME280%20%C2%B7%20Unified%20Sensor-00979D)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

## Hardware

| Part | Example |
| --- | --- |
| MCU | ESP32 dev module |
| Sensor | BME280 (I2C, address 0x76 or 0x77) |

Wiring:

| BME280 | ESP32 |
| --- | --- |
| VIN | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## Setup

1. Install the libraries in the Arduino IDE Library Manager: **Adafruit BME280 Library**
   + **Adafruit Unified Sensor**.
2. Copy `config.example.h` to `config.h` and fill it in:

   ```powershell
   Copy-Item config.example.h config.h
   ```

   - `WIFI_SSID` / `WIFI_PASS`
   - `HUB_HOST` = IP of the PC running iot-hub, `HUB_PORT` = 8745
   - `SENSOR_ID` = sensor id shown on the hub dashboard
   - `BME_ADDR` if your sensor is at 0x77
3. Run IOT Hub on the PC (`Start-IotHub.bat`), then flash the ESP32.

`config.h` is ignored by git - your Wi-Fi credentials never end up in the repo.

## How it works

- Every 60 seconds: read the BME280 → `POST /api/sensors/cuaca-dalam` with
  `{"temp": 29.5, "hum": 61.2, "pressure": 1009.4}`.
- IOT Hub stores the latest value plus history; the dashboard shows a sensor card.
- Wi-Fi is (re)connected automatically on each send; the serial log (115200 baud) shows
  each POST and its HTTP status.

## Project structure

```
esp32_weather.ino     firmware sketch
config.example.h      template - copy to config.h (gitignored)
.github/workflows/    CI: compiles the sketch with arduino-cli
```

## Build check

GitHub Actions installs the ESP32 core and the libraries, then runs
`arduino-cli compile`. The same steps work locally with
[arduino-cli](https://arduino.github.io/arduino-cli/).

## Limitations

- The firmware has not been tested on real hardware (no physical ESP32).
- BME280 I2C addresses vary - change `BME_ADDR` if the sensor is not found.
- If the sensor is missing, a message appears on the Serial Monitor.

## Troubleshooting

**Sensor not found.** Run an I2C scan, check SDA/SCL wiring, and try `BME_ADDR 0x77`.

**POST fails (not 200).** Check that IOT Hub runs and the firewall allows port 8745;
the serial log prints the URL and status code.

## License

[MIT](LICENSE) © Reffki Andrea Pratama

Bahasa Indonesia: [README.id.md](README.id.md)
