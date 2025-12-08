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

# 1. Overview
FlameSense adalah sistem pendeteksi kebakaran berbasis IoT yang menggunakan ESP32 dan FreeRTOS. Sistem ini memanfaatkan tiga sensor utama yaitu LM393 untuk deteksi api, MQ-2 untuk asap atau gas mudah terbakar, dan DHT22 untuk pengukuran suhu dan kelembapan.

Ketika terdeteksi kondisi bahaya, sistem akan mengaktifkan buzzer, LED indikator, serta relay yang mengendalikan pompa air. Seluruh data sensor dikirimkan secara real time ke aplikasi Blynk, sehingga pengguna dapat melakukan monitoring jarak jauh dan mengontrol pompa secara manual.

---

# 2. Features
1. Deteksi api menggunakan sensor LM393  
2. Deteksi asap atau gas menggunakan sensor MQ-2  
3. Monitoring suhu dan kelembapan menggunakan DHT22  
4. Aktivasi otomatis buzzer dan LED indikator  
5. Pengendalian pompa air menggunakan relay  
6. Pengiriman data sensor secara real time ke Blynk  
7. Kontrol manual pompa melalui aplikasi  
8. Mode otomatis atau manual yang dapat diganti dari Blynk  

---

# 3. System Architecture
Sistem terdiri dari ESP32 sebagai pengendali utama yang menjalankan task-task FreeRTOS untuk pembacaan sensor, pemrosesan data, dan pengiriman informasi ke Blynk melalui WiFi.  

Sensor LM393 mendeteksi nyala api berdasarkan intensitas inframerah. MQ-2 memberikan data tentang asap dan gas mudah terbakar. DHT22 menyediakan suhu dan kelembapan sebagai tambahan parameter lingkungan. Relay mengaktifkan pompa air sebagai sprinkler. Dashboard Blynk menampilkan seluruh data dan status operasional sistem.

---

# 4. Hardware Connections
| Component | ESP32 Pin |
|----------|-----------|
| LM393 Flame Sensor (DO) | GPIO 34 |
| MQ-2 (AO) | GPIO 35 |
| DHT22 | GPIO 4 |
| Buzzer | GPIO 27 |
| LED Indicator | GPIO 26 |
| Relay IN | GPIO 14 |

# 5. How the System Works
ESP32 membaca data dari LM393, MQ-2, dan DHT22 menggunakan task-task FreeRTOS yang berjalan paralel.  
Setiap hasil pembacaan dibandingkan dengan treshold tertentu untuk menentukan status aman atau bahaya.

Jika sensor mendeteksi api, asap berlebih, atau suhu tinggi, sistem secara otomatis:  
1. Mengaktifkan buzzer sebagai alarm  
2. Menyalakan LED indikator  
3. Mengaktifkan relay untuk menyalakan pompa air  

Data yang sama dikirim ke aplikasi Blynk sehingga pengguna dapat memantau kondisi dan menyalakan pompa secara manual bila diperlukan.  
Mode manual dan otomatis dapat dipilih langsung dari aplikasi untuk fleksibilitas pengoperasian.

---

