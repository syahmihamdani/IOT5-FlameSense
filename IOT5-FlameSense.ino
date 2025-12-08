/****************************************************************************
    FLAMESENSE - Sistem Deteksi Kebakaran + Sprinkler Otomatis + Blynk + FreeRTOS
    Modul: Task Management, Queue, Synchronization (Mutex), WiFi, Blynk, Software Timer.
****************************************************************************/

// ==== Konfigurasi Blynk ====
#define BLYNK_TEMPLATE_ID   "TMPL6Pbx6Gt9j"
#define BLYNK_TEMPLATE_NAME "FLAMESENSE"
#define BLYNK_AUTH_TOKEN    "aQsm8hWAnCW8SfhHF90yv_JcqgU7pXBB"

// ==== Library ====
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "DHT.h"

// ==== Konfigurasi WiFi ====
char ssid[] = "DEAN SHOP_plus";
char pass[] = "D3ntraya";

// ==== Pin Definisi ====
#define DHTPIN        4
#define DHTTYPE       DHT22

#define FLAME_D0      32
#define FLAME_A0      33

#define MQ2_A0        34
#define MQ2_D0        35

#define BUZZER_PIN    25    // Aktif LOW
#define RELAY_PIN     27    // Aktif LOW
#define LED_PIN       26    // Aktif HIGH

// ==== Threshold ====
#define TEMP_THRESHOLD    55.0
#define QUEUE_LENGTH      1

// ==== Global Variables & Timer ====
unsigned long lastPrint = 0;
const unsigned long printInterval = 2000;
unsigned long lastWiFiCheck = 0;
const unsigned long wifiCheckInterval = 5000; // Cek WiFi tiap 5 detik
BlynkTimer timer; 

// ===== Struct Data Sensor =====
typedef struct {
  int flameD;
  int flameA;
  int gasA;
  int gasD;
  float temp;
  float hum;
} SensorData_t;

// ==== RTOS Handles ====
QueueHandle_t sensorQueue;
SemaphoreHandle_t dataMutex;

// ==== Global Flags ====
volatile bool autoMode = true;
volatile bool pumpState = false;

// ==== Data Buffer ====
SensorData_t lastSensorData;

// ==== Objek Sensor ====
DHT dht(DHTPIN, DHTTYPE);

// ==== Fungsi Helper ====
void safeWrite(int pin, int val) {
  if (digitalRead(pin) != val) {
    digitalWrite(pin, val);
  }
}

// ==========================================
// 1. TASK SENSOR (Baca Data)
// ==========================================
void taskSensor(void *pv) {
  SensorData_t sd;

  for (;;) {
    // Baca Raw Data
    sd.flameD = digitalRead(FLAME_D0);
    sd.flameA = analogRead(FLAME_A0);
    sd.gasA   = analogRead(MQ2_A0);
    sd.gasD   = digitalRead(MQ2_D0);
    
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    
    sd.temp = t; // Simpan nilai mentah, biarkan timer/print handle isnan
    sd.hum  = h;

    // Kirim ke Queue
    xQueueOverwrite(sensorQueue, &sd);
    
    // Simpan ke global untuk dikirim Timer ke Blynk
    if (xSemaphoreTake(dataMutex, pdMS_TO_TICKS(100))) {
      lastSensorData = sd;
      xSemaphoreGive(dataMutex);
    }

    vTaskDelay(pdMS_TO_TICKS(1000)); // Baca tiap 1 detik
  }
}

// ==========================================
// 2. TASK CONTROL (Logika Otomatis)
// ==========================================
void taskControl(void *pv) {
  SensorData_t sd;

  for (;;) {
    if (xQueueReceive(sensorQueue, &sd, pdMS_TO_TICKS(200))) {
      
      // HANYA JALANKAN LOGIKA JIKA AUTO MODE AKTIF
      if (autoMode) {
        bool fireDetected = (sd.flameD == LOW);
        bool highTemp     = (!isnan(sd.temp) && sd.temp > TEMP_THRESHOLD);
        bool gasLeak      = (sd.gasD == HIGH);

        // Prioritas 1: API atau SUHU PANAS
        if (fireDetected || highTemp) {
          safeWrite(RELAY_PIN, LOW);   // Pompa ON
          safeWrite(BUZZER_PIN, LOW);  // Buzzer ON
          safeWrite(LED_PIN, HIGH);    // LED ON
          pumpState = true;
          
          if (fireDetected) Blynk.logEvent("fire_alert");
        }
        // Prioritas 2: GAS BOCOR
        else if (gasLeak) {
          safeWrite(RELAY_PIN, HIGH);  // Pompa OFF
          safeWrite(BUZZER_PIN, LOW);  // Buzzer ON
          safeWrite(LED_PIN, HIGH);    // LED ON
          pumpState = false;
        }
        // Kondisi Aman
        else {
          safeWrite(RELAY_PIN, HIGH);  // Pompa OFF
          safeWrite(BUZZER_PIN, HIGH); // Buzzer OFF
          safeWrite(LED_PIN, LOW);     // LED OFF
          pumpState = false;
        }
      }
    }
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

// ==========================================
// 3. SOFTWARE TIMER (Kirim ke Blynk & Print Serial)
// ==========================================
void sendSensorDataToBlynk() {
  SensorData_t sd;
  
  // Ambil data terbaru dengan aman
  if (xSemaphoreTake(dataMutex, pdMS_TO_TICKS(100))) {
    sd = lastSensorData;
    xSemaphoreGive(dataMutex);

    // --- MAPPING VIRTUAL PIN BLYNK ---
    Blynk.virtualWrite(V1, (sd.flameD == LOW) ? 1 : 0); // Flame Digital
    Blynk.virtualWrite(V7, sd.flameA); // Flame Analog
    Blynk.virtualWrite(V2, sd.gasA);   // Gas Analog
    Blynk.virtualWrite(V3, sd.temp);   // Suhu
    Blynk.virtualWrite(V4, sd.hum);    // Kelembaban
    Blynk.virtualWrite(V5, pumpState ? 1 : 0); // Status Pompa

    // --- PRINT SERIAL MONITOR (Output Disesuaikan) ---
    if (millis() - lastPrint >= printInterval) {
      lastPrint = millis();
      
      Serial.println();
      Serial.println("====================================");
      Serial.println("         DATA SENSOR FLAMESENSE     ");
      Serial.println("====================================");

      Serial.print("Flame Digital     : ");
      Serial.println(sd.flameD == LOW ? "API TERDETEKSI!" : "AMAN");

      Serial.print("Flame Analog      : ");
      Serial.println(sd.flameA);

      Serial.print("MQ2 Analog        : ");
      Serial.println(sd.gasA);

      Serial.print("MQ2 Digital       : ");
      Serial.println(sd.gasD == HIGH ? "GAS TERDETEKSI!" : "AMAN");

      Serial.print("Suhu (C)          : ");
      if (isnan(sd.temp)) {
        Serial.println("ERROR");
      } else {
        Serial.println(sd.temp);
      }

      Serial.print("Kelembaban (%)    : ");
      if (isnan(sd.hum)) {
        Serial.println("ERROR");
      } else {
        Serial.println(sd.hum);
      }

      Serial.print("Status Pompa      : ");
      Serial.println(pumpState ? "AKTIF" : "MATI");

      Serial.print("Mode              : ");
      Serial.println(autoMode ? "OTOMATIS" : "MANUAL");

      Serial.println("====================================\n");
    }
  }
}

// ==========================================
// 4. BLYNK HANDLERS
// ==========================================

// V0: Tombol Manual Pompa
BLYNK_WRITE(V0) {
  autoMode = false;
  int val = param.asInt();
  
  if (val == 1) {
    safeWrite(RELAY_PIN, LOW);
    pumpState = true;
  } else {
    safeWrite(RELAY_PIN, HIGH);
    pumpState = false;
  }
  
  Blynk.virtualWrite(V6, 0); // Update UI Switch Auto ke posisi OFF
}

// V6: Switch Mode Auto/Manual
BLYNK_WRITE(V6) {
  autoMode = param.asInt();
  
  if (autoMode) {
    // Tambahan: Pastikan pompa mati jika kondisi aman saat masuk mode auto
    if (!pumpState) {
      safeWrite(RELAY_PIN, HIGH);
    }
  }
}

// ==========================================
// SETUP & LOOP
// ==========================================
void setup() {
  Serial.begin(115200);

  // Output Header Saat Setup
  Serial.println("\n====================================");
  Serial.println("    FLAMESENSE - SYSTEM STARTED");
  Serial.println("====================================");
  Serial.print("Menghubungkan ke WiFi: ");
  Serial.println(ssid);

  pinMode(FLAME_D0, INPUT);
  pinMode(MQ2_D0, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // Default OFF
  safeWrite(RELAY_PIN, HIGH);
  safeWrite(BUZZER_PIN, HIGH);
  safeWrite(LED_PIN, LOW);

  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Tampilkan status WiFi setelah koneksi
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WiFi] BERHASIL TERHUBUNG!");
    Serial.print("[WiFi] IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("[WiFi] Signal Strength: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    Serial.println("\n[WiFi] GAGAL TERHUBUNG!");
  }
  Serial.println("====================================\n");

  // RTOS Init
  sensorQueue = xQueueCreate(QUEUE_LENGTH, sizeof(SensorData_t));
  dataMutex   = xSemaphoreCreateMutex();

  // Timer Init (Software Timer Modul)
  timer.setInterval(2000L, sendSensorDataToBlynk);

  // Create Tasks
  xTaskCreatePinnedToCore(taskSensor,  "SENSOR", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(taskControl, "CONTROL", 4096, NULL, 1, NULL, 1);
}

void loop() {
  Blynk.run();
  timer.run();
}
