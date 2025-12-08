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

## **Introduction**

### **Problem Statement**
Sistem deteksi kebakaran konvensional cenderung terlambat karena hanya mengandalkan sensor asap atau pengecekan manual. **FlameSense** dirancang untuk memberikan deteksi api, asap, dan suhu secara **real-time** dengan notifikasi otomatis melalui **IoT**.

### **Proposed Solution**
FlameSense mengintegrasikan:
- **Sensor api LM393**
- **Sensor asap/gas MQ-2**
- **Sensor suhu & kelembapan DHT22**
- **Relay + pompa air** untuk pemadaman otomatis
- **Buzzer & LED indikator**
- **Dashboard Blynk** untuk monitoring dan kontrol sistem

---

## **Acceptance Criteria**

| Kriteria | Target |
|---------|--------|
| Flame terdeteksi | jarak **10–50 cm** |
| Pembacaan MQ-2 | **ADC 0–4095** |
| Akurasi DHT22 | **±2°C** |
| Relay | mampu mengaktifkan pompa otomatis |
| Alarm | aktif ketika bahaya terdeteksi |
| Data sensor | tampil real-time di Blynk |
| Mode Pompa | manual & auto melalui aplikasi |

---

## **Roles and Responsibilities**

| Role | Person |
|------|--------|
| Introduction | Syahmi |
| Implementation | Iqbal, Matthew |
| Testing & Evaluation | Iqbal |
| Conclusion | Matthew |
| Hardware Assembly | All |
| Coding | Dean, Syahmi |
| Testing | Dean |
| Diagram | Syahmi |
| Documentation | Iqbal |
| README | Matthew |

---

## **Timeline**
- Hardware Design  
- Software Development  
- Hardware–Software Integration  
- Final Testing  

---

## **Implementation**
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

### **Hardware Design**
ESP32 dihubungkan dengan LM393, MQ-2, dan DHT22 sebagai sensor input, serta relay, pompa air, buzzer, dan LED sebagai aktuator. Semua wiring disesuaikan dengan level tegangan ESP32 untuk memastikan stabilitas dan keamanan.

### **Software Development**
Fitur utama:
- Pembacaan sensor secara periodik
- Pengiriman data ke dashboard Blynk
- Sistem kontrol otomatis untuk pompa & alarm
- Mode manual dan otomatis via Blynk
- Respons deteksi api real-time (**<30 ms**)

### **Hardware and Software Integration**
Setiap komponen diuji secara individual sebelum digabungkan. Setelah ESP32 terhubung ke WiFi, sistem diintegrasikan dengan Blynk untuk monitoring sensor, status pompa, dan kontrol manual.

---

## **Testing and Evaluation**

### **Testing**
Unit testing dilakukan pada:
- Relay, pompa, buzzer, LED
- Sensor flame LM393
- Sensor MQ-2
- Sensor DHT22  

Semua komponen berjalan responsif dan akurat.

### **Results**
Hasil pengujian menunjukkan bahwa sistem FlameSense berfungsi sesuai tujuan. Sistem mampu mendeteksi api secara cepat, di mana buzzer, LED, dan pompa air aktif secara otomatis ketika api terdeteksi dan mode Auto diaktifkan. Pembacaan sensor MQ-2 dan DHT22 dapat ditampilkan secara real-time melalui Blynk, dan perubahan kondisi lingkungan tercermin dengan akurat pada dashboard.

Pemantauan jarak jauh dan kontrol pompa dapat dilakukan melalui mode manual maupun otomatis tanpa delay yang mengganggu. Data sensor dikirim secara stabil dan responsivitas aktuator berjalan baik, membuktikan bahwa mekanisme deteksi dan kontrol telah bekerja efektif.

---

### **Evaluation**
Hasil evaluasi menunjukkan bahwa responsivitas sistem sangat baik, terutama pada sensor flame yang memicu alarm dan aktuator hampir seketika setelah api muncul. Integrasi IoT melalui Blynk juga terbukti stabil dengan pembaruan data dan kontrol perangkat yang berjalan real-time.

Namun, ditemukan kendala pada sensor DHT22 yang sesekali gagal memberikan nilai pembacaan, sehingga perlu dilakukan perbaikan pada interval pembacaan atau pengaturan komunikasi sensor. Meski demikian, sistem tetap memenuhi seluruh acceptance criteria dan dapat diandalkan sebagai prototipe pendeteksi kebakaran berbasis IoT.

---

## **Conclusion**
**FlameSense** berhasil menjadi sistem pendeteksi kebakaran berbasis IoT yang real-time, responsif, dan mudah dikontrol. Integrasi ESP32 dengan sensor flame, MQ-2, dan DHT22 menghadirkan deteksi multi-parameter yang akurat. Seluruh acceptance criteria terpenuhi, menjadikan sistem ini layak digunakan dan dikembangkan lebih lanjut dalam aplikasi keamanan lingkungan.

---
## **REFERENCES**

[1] Digilab, “Internet of Things | Digilab UI,” Digilabdte.com, 2018. Accessed: Dec. 8, 2025. [Online]. Available: https://learn.digilabdte.com/books/internet-of-things

[2] Sunfounder, “ESP32 Gas Sensor Project #arduino #electronics #arduinoproject #electricalengineer #esp32,” YouTube Shorts. Accessed: Dec. 8, 2025. [Online]. Available: https://www.youtube.com/shorts/v3bN3zMi1YQ

[3] Blynk, “Blynk Documentation,” Blynk.io, 2022. Accessed: Dec. 8, 2025. [Online]. Available: https://docs.blynk.io/en/

[4] D. Burman, “Cara menyalakan pompa air menggunakan push button dengan timer di ESP32,” YouTube, Nov. 02, 2024. Accessed: Dec. 8, 2025. [Online]. Available: https://www.youtube.com/watch?v=HD6S0mnLkBA

## **Appendices**

**Project Schematic** 

![Schematic](https://i.imgur.com/ukKMvBQ.png)

**Documentation** 

![Docum](https://i.imgur.com/r7x5x0H.png)
---
