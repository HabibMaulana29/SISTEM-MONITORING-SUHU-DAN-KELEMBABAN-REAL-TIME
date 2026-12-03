#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// --- KONFIGURASI PIN & SENSOR ---
#define DHTPIN 4          // Pin D4 (GPIO 4) terhubung ke DAT DHT11
#define DHTTYPE DHT11     // Tipe sensor DHT11

#define SCREEN_WIDTH 128  // Lebar layar OLED (piksel)
#define SCREEN_HEIGHT 64  // Tinggi layar OLED (piksel)
#define OLED_RESET -1     // Reset pin (-1 jika berbagi pin reset ESP32)
#define OLED_ADDR 0x3C    // Alamat I2C default (ganti 0x3D jika layar blank)

DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pewaktu non-blokir (DHT11 butuh jeda minimal 2 detik per pembacaan)
unsigned long waktuSebelumnya = 0;
const unsigned long INTERVAL_BACA = 2000;

void setup() {
  Serial.begin(115200);
  
  // Inisialisasi jalur I2C secara eksplisit (SDA = 21, SCL = 22)
  Wire.begin(21, 22);
  
  // Inisialisasi sensor DHT11
  dht.begin();

  // Inisialisasi layar OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("GAGAL: OLED tidak terdeteksi. Cek kabel SDA/SCL atau alamat 0x3C/0x3D."));
    while (true); // Hentikan program jika layar gagal inisialisasi
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 25);
  display.println(F("Sistem Siap..."));
  display.display();
}

void loop() {
  unsigned long waktuSekarang = millis();

  if (waktuSekarang - waktuSebelumnya >= INTERVAL_BACA) {
    waktuSebelumnya = waktuSekarang;

    float kelembapan = dht.readHumidity();
    float suhu = dht.readTemperature(); // Celcius

    // Validasi pembacaan sensor
    if (isnan(kelembapan) || isnan(suhu)) {
      Serial.println(F("ERROR: Gagal membaca sensor DHT11! Cek pin D4 dan daya 3.3V."));
      tampilkanError("Sensor DHT11 Error!");
      return;
    }

    // Cetak ke Serial Monitor untuk debugging
    Serial.print(F("Suhu: "));
    Serial.print(suhu, 1);
    Serial.print(F(" C | Kelembapan: "));
    Serial.print(kelembapan, 1);
    Serial.println(F(" %"));

    // Perbarui tampilan OLED
    tampilkanData(suhu, kelembapan);
  }
}

void tampilkanData(float suhu, float kelembapan) {
  display.clearDisplay();

  // Header
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("MONITOR SUHU & LEMBAP"));
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  // Tampilan Suhu
  display.setCursor(0, 18);
  display.print(F("Suhu:"));
  display.setTextSize(2);
  display.setCursor(0, 28);
  display.print(suhu, 1);
  display.setTextSize(1);
  display.print(F(" o"));
  display.setTextSize(2);
  display.print(F("C"));

  // Tampilan Kelembapan
  display.setTextSize(1);
  display.setCursor(74, 18);
  display.print(F("Lembap:"));
  display.setTextSize(2);
  display.setCursor(74, 28);
  display.print((int)kelembapan);
  display.print(F("%"));

  display.display();
}

void tampilkanError(const char* pesan) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 25);
  display.println(pesan);
  display.display();
}