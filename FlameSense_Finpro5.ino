/****************************************************************************
   FLAMESENSE - Sistem Deteksi Kebakaran + Sprinkler Otomatis + Blynk (REALTIME)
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

// AKTIF LOW
#define BUZZER_PIN 25     // LOW = ON
#define RELAY_PIN 27      // LOW = ON

// LED aktif-HIGH
#define LED_PIN 26

// ---------------- LIBRARY --------------------------
DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// ---------------- VARIABEL GLOBAL ------------------
int flameDigital, flameAnalog;
int gasAnalog, gasDigital;
float suhu, lembab;

bool autoMode = true;
bool pumpState = false;

// interval print
unsigned long lastPrint = 0;
const unsigned long printInterval = 2000;

// --------------------------------------------------
void safeWrite(int pin, int value) {
  if (digitalRead(pin) != value) digitalWrite(pin, value);
}

// --------------------------------------------------
// BACA SENSOR
// --------------------------------------------------
void bacaSensor() {

  flameDigital = digitalRead(FLAME_D0);
  flameAnalog  = analogRead(FLAME_A0);

  gasAnalog    = analogRead(MQ2_A0);
  gasDigital   = digitalRead(MQ2_D0);

  suhu   = dht.readTemperature();
  lembab = dht.readHumidity();

  int flameDanger = (flameDigital == LOW) ? 1 : 0;

  Blynk.virtualWrite(V1, flameDanger);
  Blynk.virtualWrite(V7, flameAnalog);
  Blynk.virtualWrite(V2, gasAnalog);
  Blynk.virtualWrite(V3, suhu);
  Blynk.virtualWrite(V4, lembab);
  Blynk.virtualWrite(V5, pumpState);

  // print data
  if (millis() - lastPrint >= printInterval) {
    lastPrint = millis();
    Serial.println();
    Serial.println("====================================");
    Serial.println("        DATA SENSOR FLAMESENSE      ");
    Serial.println("====================================");

    Serial.print("Flame Digital   : ");
    Serial.println(flameDigital == LOW ? "API TERDETEKSI!" : "AMAN");

    Serial.print("Flame Analog    : ");
    Serial.println(flameAnalog);

    Serial.print("MQ2 Analog      : ");
    Serial.println(gasAnalog);

    Serial.print("MQ2 Digital     : ");
    Serial.println(gasDigital);

    Serial.print("Suhu (C)        : ");
    Serial.println(suhu);

    Serial.print("Kelembaban (%)  : ");
    Serial.println(lembab);

    Serial.println("====================================\n");
  }
}

// --------------------------------------------------
// MODE OTOMATIS – *TIDAK digunakan untuk flame cepat*
// --------------------------------------------------
void kontrolOtomatis() {
  if (!autoMode) return;

  // GAS / SUHU masih normal timer-based
  if (gasDigital == HIGH) {
    safeWrite(BUZZER_PIN, LOW);
    safeWrite(LED_PIN, HIGH);
  }

  if (suhu > 55 && !isnan(suhu)) {
    safeWrite(RELAY_PIN, LOW);
    safeWrite(BUZZER_PIN, LOW);
    safeWrite(LED_PIN, HIGH);
    pumpState = true;
    return;
  }

  // kondisi aman
  safeWrite(BUZZER_PIN, HIGH);
  safeWrite(LED_PIN, LOW);
  safeWrite(RELAY_PIN, HIGH);
  pumpState = false;
}

// --------------------------------------------------
// MANUAL PUMP
// --------------------------------------------------
BLYNK_WRITE(V0)
{
  autoMode = false;
  int tombol = param.asInt();

  if (tombol == 1) {
    safeWrite(RELAY_PIN, LOW);
    pumpState = true;
  } else {
    safeWrite(RELAY_PIN, HIGH);
    pumpState = false;
  }
}

// AUTO / MANUAL SWITCH
BLYNK_WRITE(V6)
{
  autoMode = param.asInt();
}

// --------------------------------------------------
// SETUP
// --------------------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(FLAME_D0, INPUT);
  pinMode(MQ2_D0, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  safeWrite(RELAY_PIN, HIGH);
  safeWrite(BUZZER_PIN, HIGH);
  safeWrite(LED_PIN, LOW);

  dht.begin();
  Blynk.begin(auth, ssid, pass);

  timer.setInterval(1200L, bacaSensor);
  timer.setInterval(2000L, kontrolOtomatis);
}

// --------------------------------------------------
// LOOP – REALTIME FLAME RESPONSE
// --------------------------------------------------
void loop() {

  // ---------------- REALTIME API DETEKSI (<30 ms) ----------------
  if (autoMode && digitalRead(FLAME_D0) == LOW) {
    safeWrite(RELAY_PIN, LOW);
    safeWrite(BUZZER_PIN, LOW);
    safeWrite(LED_PIN, HIGH);
    pumpState = true;
  }

  Blynk.run();
  timer.run();
}
