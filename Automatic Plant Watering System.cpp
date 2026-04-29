#include <ESP8266SSDP.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

char auth[] = "VdGpUgReamZowOB1ISc8WqMuj7XxWJwb"; // Enter your Auth token
char ssid[] = "CobaIoT"; // Enter your WIFI name
char pass[] = "coba1234"; // Enter your WIFI password

BlynkTimer timer;
bool Relay = 0;

// Define component pins
#define sensor A0 //Pin dari Sensor Soil
#define waterPump D1 //Pin dari Pompa Air
#define DHTPIN D2 // Pin dari DHT11 Sudah terhubung
#define DHTTYPE DHT11 // DHT Sensor yaitu DHT11

DHT dht(DHTPIN, DHTTYPE);

int moistThreshold = 50; // Batas kelembaban untuk menentukan tanah basah/kering

void setup() {
  pinMode(waterPump, OUTPUT);
  digitalWrite(waterPump, HIGH);

  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);

  dht.begin(); // Inisialisasi Dari Sensor Suhu

  // Memanggil Fungsi 
  timer.setInterval(100L, soilMoistureSensor);
  timer.setInterval(1000L, readTemperature);
}

// Dapatkan nilai tombol
BLYNK_WRITE(V1) {
  Relay = param.asInt();

  if (Relay == 1) {
    digitalWrite(waterPump, LOW);
  } else {
    digitalWrite(waterPump, HIGH);
  }
}

// Mendapatkan Nilai Dari Sensor Tanah
void soilMoistureSensor() {
  int value = analogRead(sensor);
  value = map(value, 0, 1024, 0, 100);
  // value = (value - 100) * -1;
  value = 100 - value;

  Blynk.virtualWrite(V0, value);

  if (value >= moistThreshold) {
      digitalWrite(waterPump, HIGH);
     Blynk.virtualWrite(V4, "Basah"); // Indikator tanah basah
      Blynk.virtualWrite(V3, "Kelembapan: " + String(value) + "%"); // Tampilkan kelembapan tanah
    
  } else {
      digitalWrite(waterPump, LOW);
      Blynk.virtualWrite(V4, "Kering"); // Indikator tanah kering
      Blynk.virtualWrite(V3, "Kelembapan: " + String(value) + "%");
    
  }
}

// Membaca Suhu dari DHT sensor
void readTemperature() {
  float temperature = dht.readTemperature();
  if (!isnan(temperature)) {
    Blynk.virtualWrite(V2, temperature);
  }
}

void loop() {
  Blynk.run(); // Menjalankan Blynk library
  timer.run(); // Menjalankan timer Blynk
}
