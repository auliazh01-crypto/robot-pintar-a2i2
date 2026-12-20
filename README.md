# Robot Pintar A2I2

Robot beroda berbasis **ESP32** yang dikendalikan lewat **Bluetooth** tanpa internet, dibuat untuk Project UAS Machine Learning dan AI / Advanced Internet of Things, Magister Teknik Informatika, Universitas Pamulang (UNPAM), 2026.

Kelompok penyusun:

- Arfian Syah
- Akh Eka
- Irpa Mekarina
- Irham Azhari Aulia

## Fitur

- Kendali gerak (maju, mundur, belok kiri, belok kanan) lewat aplikasi Android **Arduino Bluetooth UNPAM**, driver motor L298N dan dua motor DC
- Nama Bluetooth robot: **ESP32-Speaker**, PIN **1234**
- Bluetooth A2DP: musik dari HP keluar lewat speaker MAX98357A
- Layar OLED menampilkan wajah robot dengan 12 ekspresi yang mengikuti kondisi lampu LED
- Perintah suara Bahasa Indonesia, misalnya "maju", "belok kiri", "nyalakan lampu"
- Sensor jarak ultrasonik di depan: halangan kurang dari 20 cm membuat robot berhenti otomatis, buzzer berbunyi, dan wajah robot terkejut
- Lampu LED (nyala, mati, blink), relay, servo, LED RGB, dan dimmer
- Baterai lithium isi ulang

## Isi repo

| File | Keterangan |
| --- | --- |
| `RobotPintarA2I2_v1.2.21_38pin.ino` | Sketch Arduino untuk ESP32 Dev Module 38 pin (Bluetooth saja: A2DP + SPP, OLED, motor L298N) |
| `Aplikasi_robot.apk` | Aplikasi Android pengendali robot |
| `wiring-diagram.jpg` | Diagram wiring robot |
| `buku-panduan.pdf` | Buku panduan penggunaan |

## Cara upload sketch

1. Buka `RobotPintarA2I2_v1.2.21_38pin.ino` di Arduino IDE.
2. Pilih board **ESP32 Dev Module**.
3. Install library yang dibutuhkan (antara lain Adafruit SSD1306 dan Adafruit GFX untuk OLED).
4. Upload ke ESP32, lalu sambungkan HP ke Bluetooth **ESP32-Speaker** (PIN 1234) lewat aplikasi pengendali.
