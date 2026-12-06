// ============================================================
//  ESP32 Stasiun Cuaca Dalam Ruangan
//  Sensor BME280 -> kirim suhu/kelembapan/tekanan ke IOT Hub
//  (project iot-hub) setiap menit, lalu tampil di dashboard.
//
//  Library (Library Manager):
//    - Adafruit BME280 Library
//    - Adafruit Unified Sensor
//
//  Wiring BME280 (I2C):
//    VIN -> 3V3, GND -> GND, SDA -> GPIO21, SCL -> GPIO22
// ============================================================

#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

// ---------- konfigurasi ----------
#define WIFI_SSID "ISI_SSID_WIFI"
#define WIFI_PASS "ISI_PASSWORD_WIFI"

#define HUB_HOST "192.168.1.36"   // PC yang menjalankan iot-hub
#define HUB_PORT 8745
#define SENSOR_ID "cuaca-dalam"   // id sensor di hub

#define I2C_SDA 21
#define I2C_SCL 22
#define BME_ADDR 0x76             // 0x77 jika alamat berbeda

#define READ_INTERVAL_MS 60000UL  // kirim tiap 60 detik

// ---------- state ----------
Adafruit_BME280 bme;
unsigned long lastReadAt = 0;
bool bmeReady = false;

// ---------------------------------------------------------- wifi
bool ensureWifi() {
  if (WiFi.status() == WL_CONNECTED) return true;
  Serial.print("Menghubungkan Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Terhubung, IP: ");
    Serial.println(WiFi.localIP());
    return true;
  }
  Serial.println("Wi-Fi gagal");
  return false;
}

// ---------------------------------------------------------- kirim ke hub
bool sendReading(float temp, float hum, float pressure) {
  if (!ensureWifi()) return false;

  HTTPClient http;
  String url = "http://" + String(HUB_HOST) + ":" + String(HUB_PORT) + "/api/sensors/" + SENSOR_ID;
  http.begin(url);
  http.addHeader("Content-Type", "application/json");

  String body = "{\"temp\":" + String(temp, 1) +
                ",\"hum\":" + String(hum, 1) +
                ",\"pressure\":" + String(pressure, 1) + "}";

  int code = http.POST(body);
  http.end();

  Serial.print("POST ");
  Serial.print(url);
  Serial.print(" -> ");
  Serial.println(code);
  return code == 200;
}

// ---------------------------------------------------------- main
void setup() {
  Serial.begin(115200);
  delay(300);

  Wire.begin(I2C_SDA, I2C_SCL);
  bmeReady = bme.begin(BME_ADDR, &Wire);
  if (!bmeReady) {
    Serial.println("BME280 tidak ditemukan - cek wiring/alamat (0x76/0x77).");
  }

  ensureWifi();
}

void loop() {
  if (millis() - lastReadAt >= READ_INTERVAL_MS) {
    lastReadAt = millis();

    if (!bmeReady) {
      bmeReady = bme.begin(BME_ADDR, &Wire);
    }

    if (bmeReady) {
      float temp = bme.readTemperature();
      float hum = bme.readHumidity();
      float pressure = bme.readPressure() / 100.0F;  // hPa

      if (isnan(temp) || isnan(hum) || isnan(pressure)) {
        Serial.println("Bacaan sensor tidak valid");
      } else {
        Serial.printf("Suhu %.1f C, lembap %.1f %%, tekanan %.1f hPa\n", temp, hum, pressure);
        sendReading(temp, hum, pressure);
      }
    }
  }
  delay(100);
}
