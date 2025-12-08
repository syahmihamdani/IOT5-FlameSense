# FLAMESENSE  
## Real-Time Fire Detection IoT System  
Final Project – Real Time System and Internet of Things  
Department of Electrical Engineering  
Universitas Indonesia  

---

## Group 5
| Name | Student ID |
|------|-------------|
| Ekananda Zhafif Dean | 2306264420 |
| Matthew Immanuel | 2306221024 |
| Muhammad Iqbal Alfajri | 2306250705 |
| Syahmi Hamdani | 2306220532 |

---

# Introduction
FlameSense adalah sistem pendeteksi kebakaran berbasis IoT yang dikembangkan menggunakan ESP32 dan FreeRTOS. Sistem ini memanfaatkan tiga sensor utama, yaitu LM393 sebagai pendeteksi api, MQ-2 sebagai pendeteksi asap atau gas mudah terbakar, serta DHT22 yang berfungsi untuk membaca suhu dan kelembapan lingkungan.

Keseluruhan data sensor dikirimkan secara real time melalui platform Blynk untuk memudahkan pemantauan dan pengendalian jarak jauh. Sistem juga dilengkapi aktuator berupa buzzer, LED indikator, dan relay untuk mengaktifkan pompa air sebagai respons terhadap kondisi bahaya.

Tujuan dari proyek ini adalah membangun sistem deteksi kebakaran yang responsif, mudah dipantau, serta mampu melakukan tindakan mitigasi otomatis.

---

# Implementation

## System Architecture
Sistem dikendalikan oleh ESP32 yang menjalankan beberapa task pada FreeRTOS.  
Task utama meliputi pembacaan sensor, pemrosesan status, dan pengiriman data ke Blynk melalui WiFi.

Komponen sistem:
- LM393 untuk deteksi api berdasarkan cahaya inframerah  
- MQ-2 untuk deteksi asap atau gas  
- DHT22 untuk suhu dan kelembapan  
- Relay untuk mengaktifkan pompa air  
- Buzzer dan LED sebagai indikator bahaya  
- Aplikasi Blynk untuk monitoring dan kontrol  

## Hardware Connections
| Component | ESP32 Pin |
|----------|-----------|
| LM393 Flame Sensor (DO) | GPIO 34 |
| MQ-2 (AO) | GPIO 35 |
| DHT22 | GPIO 4 |
| Buzzer | GPIO 27 |
| LED Indicator | GPIO 26 |
| Relay IN | GPIO 14 |

Catatan: Pompa air harus menggunakan power supply yang terpisah untuk mencegah gangguan pada ESP32.

## System Operation
ESP32 membaca ketiga sensor melalui task-task FreeRTOS secara paralel.  
Ketika pembacaan melampaui ambang batas tertentu, sistem mengaktifkan alarm dan pompa air melalui relay.  
Seluruh data dan status sistem dikirim secara real time ke dashboard Blynk.

---
