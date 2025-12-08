/****************************************************************************
   FLAMESENSE - Sistem Deteksi Kebakaran + Sprinkler Otomatis + Blynk (FIXED)
****************************************************************************/

// Blynk Config 
#define BLYNK_TEMPLATE_ID "TMPL6Pbx6Gt9j"
#define BLYNK_TEMPLATE_NAME "FLAMESENSE"
#define BLYNK_AUTH_TOKEN "aQsm8hWAnCW8SfhHF90yv_JcqgU7pXBB"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "DHT.h"

// ---------------- WIFI + BLYNK ---------------------
char ssid[] = "DEAN SHOP_plus";
char pass[] = "D3ntraya";
char auth[] = BLYNK_AUTH_TOKEN;

// ---------------- PIN DEFINISI ---------------------
#define DHTPIN 4
#define DHTTYPE DHT22

#define FLAME_D0 32
#define FLAME_A0 33

#define MQ2_A0 34
#define MQ2_D0 35

#define BUZZER_PIN 25
#define LED_PIN 26
#define RELAY_PIN 27    // LOW = ON, HIGH = OFF

// ---------------- LIBRARY --------------------------
DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// ---------------- VARIABEL GLOBAL ------------------
int flameDigital;
int flameAnalog;

int gasAnalog;
int gasDigital;

float suhu, lembab;

bool autoMode = true;
bool pumpState = false;

// interval print
unsigned long lastPrint = 0;
const unsigned long printInterval = 2000;

// --------------------------------------------------
// 1. FUNGSI MEMBACA SENSOR
// --------------------------------------------------
void bacaSensor() {

  flameDigital = digitalRead(FLAME_D0); // LOW = api terdeteksi
  flameAnalog  = analogRead(FLAME_A0);

  gasAnalog    = analogRead(MQ2_A0);
  gasDigital   = digitalRead(MQ2_D0);

  suhu   = dht.readTemperature();
  lembab = dht.readHumidity();

  // normalisasi untuk Blynk LED
  // 0 = aman, 1 = bahaya
  int flameDanger = (flameDigital == LOW) ? 1 : 0;

  // KIRIM DATA KE BLYNK
  Blynk.virtualWrite(V1, flameDanger);  // FIX LED terbalik
  Blynk.virtualWrite(V7, flameAnalog);  // Graph flame analog
  Blynk.virtualWrite(V2, gasAnalog);    // Graph gas analog
  Blynk.virtualWrite(V3, suhu);
  Blynk.virtualWrite(V4, lembab);
  Blynk.virtualWrite(V5, pumpState);

  // print setiap 2 detik
  if (millis() - lastPrint >= printInterval) {
    lastPrint = millis();

    Serial.println("------ DATA SENSOR ------");
    Serial.print("Flame Digital: ");
    Serial.println(flameDigital == LOW ? "API TERDETEKSI!" : "AMAN");

    Serial.print("Flame Analog: ");
    Serial.println(flameAnalog);

    Serial.print("MQ2 Analog: ");
    Serial.println(gasAnalog);

    Serial.print("MQ2 Digital: ");
    Serial.println(gasDigital);

    Serial.print("Suhu: ");
    Serial.println(suhu);

    Serial.print("Kelembaban: ");
    Serial.println(lembab);

    Serial.println("-------------------------\n");
  }
}

// --------------------------------------------------
// 3. MODE OTOMATIS SISTEM
// --------------------------------------------------
void kontrolOtomatis() {

  if (!autoMode) return;

  // API
  if (flameDigital == LOW) {
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, HIGH);
    pumpState = true;
    return;
  }

  // GAS
  if (gasDigital == HIGH) {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, HIGH);
  }

  // SUHU TINGGI
  if (suhu > 55 && !isnan(suhu)) {
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, HIGH);
    pumpState = true;
    return;
  }

  // KONDISI AMAN
  digitalWrite(BUZZER_PIN, HIGH);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(RELAY_PIN, HIGH);
  pumpState = false;
}

// --------------------------------------------------
// 4. MANUAL CONTROL (Blynk V0)
// --------------------------------------------------
BLYNK_WRITE(V0)
{
  autoMode = false;
  int tombol = param.asInt();

  if (tombol == 1) {
    digitalWrite(RELAY_PIN, LOW);
    pumpState = true;
  } else {
    digitalWrite(RELAY_PIN, HIGH);
    pumpState = false;
  }
}

// --------------------------------------------------
// 5. AUTO/MANUAL SWITCH (V6)
// --------------------------------------------------
BLYNK_WRITE(V6)
{
  autoMode = param.asInt();
}

// --------------------------------------------------
// 6. SETUP
// --------------------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(FLAME_D0, INPUT);
  pinMode(MQ2_D0, INPUT);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();
  Blynk.begin(auth, ssid, pass);

  timer.setInterval(1500L, bacaSensor);       // STABIL UNTUK BLYNK
  timer.setInterval(700L, kontrolOtomatis);   // cepat
}

// --------------------------------------------------
// 7. LOOP
// --------------------------------------------------
void loop() {
  Blynk.run();
  timer.run();
}
