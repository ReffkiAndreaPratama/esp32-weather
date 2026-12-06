# ESP32 Stasiun Cuaca

**Stasiun cuaca dalam ruangan mungil: BME280 di ESP32 mengirim suhu, kelembapan, dan
tekanan udara ke [IOT Hub](https://github.com/ReffkiAndreaPratama/iot-hub) setiap menit.**

```
ESP32 + BME280 ──Wi-Fi──► PC (iot-hub :8745) ──► dashboard
```

Bacaan langsung tampil di dashboard hub (dan dashboard lain yang terhubung).

![Platform: ESP32](https://img.shields.io/badge/platform-ESP32-E7352C)
![Arduino: BME280](https://img.shields.io/badge/libraries-Adafruit%20BME280%20%C2%B7%20Unified%20Sensor-00979D)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

## Hardware

| Bagian | Contoh |
| --- | --- |
| MCU | ESP32 dev module |
| Sensor | BME280 (I2C, alamat 0x76 atau 0x77) |

Wiring:

| BME280 | ESP32 |
| --- | --- |
| VIN | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## Setup

1. Pasang library lewat Library Manager Arduino IDE: **Adafruit BME280 Library** +
   **Adafruit Unified Sensor**.
2. Salin `config.example.h` menjadi `config.h` lalu isi:

   ```powershell
   Copy-Item config.example.h config.h
   ```

   - `WIFI_SSID` / `WIFI_PASS`
   - `HUB_HOST` = IP PC yang menjalankan iot-hub, `HUB_PORT` = 8745
   - `SENSOR_ID` = id sensor yang tampil di dashboard hub
   - `BME_ADDR` jika sensormu di 0x77
3. Jalankan IOT Hub di PC (`Start-IotHub.bat`), lalu flash ESP32.

`config.h` diabaikan git - kredensial Wi-Fi-mu tidak pernah masuk repo.

## Cara kerja

- Tiap 60 detik: baca BME280 → `POST /api/sensors/cuaca-dalam` dengan
  `{"temp": 29.5, "hum": 61.2, "pressure": 1009.4}`.
- IOT Hub menyimpan nilai terakhir + riwayat; dashboard menampilkan kartu sensor.
- Wi-Fi disambung ulang otomatis tiap pengiriman; log serial (115200 baud) menampilkan
  tiap POST beserta status HTTP-nya.

## Struktur project

```
esp32_weather.ino     sketch firmware
config.example.h      template - salin ke config.h (diabaikan git)
.github/workflows/    CI: kompilasi sketch dengan arduino-cli
```

## Cek build

GitHub Actions memasang core ESP32 dan library-nya, lalu menjalankan
`arduino-cli compile`. Langkah yang sama bisa dipakai lokal dengan
[arduino-cli](https://arduino.github.io/arduino-cli/).

## Batasan

- Firmware belum diuji di perangkat asli (tidak ada ESP32 fisik).
- Alamat I2C BME280 bisa berbeda - ubah `BME_ADDR` jika sensor tidak ditemukan.
- Jika sensor tidak ada, pesan muncul di Serial Monitor.

## Troubleshooting

**Sensor tidak ditemukan.** Jalankan I2C scan, cek wiring SDA/SCL, dan coba `BME_ADDR 0x77`.

**POST gagal (bukan 200).** Pastikan IOT Hub jalan dan firewall mengizinkan port 8745;
log serial menampilkan URL dan status code.

## Lisensi

[MIT](LICENSE) © Reffki Andrea Pratama

English: [README.md](README.md)
