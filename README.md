# ESP32 Stasiun Cuaca

Sensor BME280 di ESP32 yang mengirim suhu, kelembapan, dan tekanan udara ke
**IOT Hub** setiap menit - langsung tampil di dashboard hub dan dashboard dapur STB.

```
ESP32 + BME280 ──Wi-Fi──► PC (iot-hub :8745) ──► dashboard
```

## Hardware

| Bagian | Contoh |
| --- | --- |
| MCU | ESP32 dev module |
| Sensor | BME280 (I2C, alamat 0x76 atau 0x77) |

Wiring BME280:

| BME280 | ESP32 |
| --- | --- |
| VIN | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## Setup

1. Pasang library: **Adafruit BME280 Library** + **Adafruit Unified Sensor**.
2. Sesuaikan bagian konfigurasi di `esp32_weather.ino`:
   - `WIFI_SSID` / `WIFI_PASS`
   - `HUB_HOST` = IP PC yang menjalankan iot-hub, `HUB_PORT` = 8745
   - `SENSOR_ID` = id sensor (tampil di dashboard hub)
3. Jalankan IOT Hub di PC (`Start-IotHub.bat`), lalu flash ESP32.

## Cara kerja

- Tiap 60 detik: baca BME280 → `POST /api/sensors/cuaca-dalam`
  dengan body `{"temp": 29.5, "hum": 61.2, "pressure": 1009.4}`.
- IOT Hub menyimpan nilai terakhir + riwayat, dashboard menampilkan kartu sensor.

## Batasan

- Firmware belum dikompilasi/diuji di perangkat oleh saya (tidak ada ESP32 fisik).
- Alamat I2C BME280 kadang 0x77 (ubah `BME_ADDR`).
- Jika sensor tidak ditemukan, pesan muncul di Serial Monitor (115200 baud).
