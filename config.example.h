// ============================================================
//  Konfigurasi ESP32 Stasiun Cuaca
//
//  Salin file ini menjadi config.h lalu isi nilainya:
//      Copy-Item config.example.h config.h
//
//  config.h berisi kredensial Wi-Fi dan diabaikan git.
// ============================================================
#pragma once

// ---------- Wi-Fi ----------
#define WIFI_SSID "ISI_SSID_WIFI"
#define WIFI_PASS "ISI_PASSWORD_WIFI"

// ---------- IOT Hub tujuan ----------
#define HUB_HOST "192.168.1.36"   // IP PC yang menjalankan iot-hub
#define HUB_PORT 8745
#define SENSOR_ID "cuaca-dalam"   // id sensor di hub

// ---------- Sensor BME280 (I2C) ----------
#define I2C_SDA 21
#define I2C_SCL 22
#define BME_ADDR 0x76             // 0x77 jika alamat berbeda

// ---------- Interval ----------
#define READ_INTERVAL_MS 60000UL  // kirim tiap 60 detik
