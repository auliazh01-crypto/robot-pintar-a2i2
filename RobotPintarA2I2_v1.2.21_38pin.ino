/*
  ============================================================
  Robot AI Pintar v1.2.21 (varian 38 pin) — BLUETOOTH SAJA
  (speaker + OLED mata + motor L298N)
  Board: ESP32 Dev Module 38 pin (19 pin per sisi)

  VERSI BLUETOOTH SAJA — tanpa WiFi, tanpa web, tanpa TTS/AI:
  - BLUETOOTH A2DP: HP putar musik/YouTube, suara keluar dari
    speaker MAX98357A. Volume diatur dari tombol volume HP.
    Nama Bluetooth: "ESP32-Speaker".
  - BLUETOOTH SPP: perintah dari HP lewat aplikasi terminal
    Bluetooth (mis. "Serial Bluetooth Terminal"): kendalikan
    LED D2, ganti ekspresi, cek status. Ketik HELP untuk
    daftar perintah. Nama perangkat SAMA "ESP32-Speaker"
    (satu perangkat, dua profil: A2DP musik + SPP perintah).
  - OLED 1.3": layar sambutan UNPAM di awal (3 layar,
    5 detik tiap layar; layar 3 judul "ROBOT PINTAR A2I2"),
    lalu wajah robot (12 ekspresi mengikuti LED D2:
    LED nyala = ekspresi positif/senyum, LED mati =
    ekspresi negatif; ganti tiap 10 detik, kedip mata
    tiap 3 detik) + label "BT" dan titik status Bluetooth
    (nyala bila HP tersambung). Saat Bluetooth konek, OLED
    menampilkan "Bluetooth Terhubung" selama 4 detik; saat
    Bluetooth terputus sesudah pernah tersambung, OLED
    menampilkan "Bluetooth Terputus" selama 4 detik.
    Perintah LED ON/OFF eksplisit ("1"/"0", LED ON/OFF/T,
    tombol BOOT) LANGSUNG menampilkan layar jawaban selama
    3 detik: wajah positif/negatif menjawab "Led D2 sudah
    menyala" / "Led D2 sudah mati" dengan mulut bergerak
    (buka-tutup tiap 160 ms), lalu kembali ke wajah normal.
    Perintah arah motor dari aplikasi (tombol Controller:
    atas=maju, bawah=mundur, kiri=belok kiri, kanan=belok
    kanan; Terminal/Voice juga MAJU/MUNDUR/KIRI/KANAN/
    BELOK KIRI/BELOK KANAN) langsung layar jawaban 3 detik
    mulut bergerak + teks "Maju" / "Mundur" / "Belok
    kanan" / "Belok kiri" wajah SENANG. Tombol arah
    ditahan mengulang perintah yang sama tiap 200 ms:
    jawaban/mulut diperpanjang TANPA memicu suara ulang.
    Melepas tombol arah mengirim "S" yang DIAM: tidak ada
    jawaban "Berhenti", tidak memotong jawaban arah yang
    sedang tampil. Hanya berhenti EKSPLISIT (tombol Stop
    aplikasi mengirim STOP, atau Terminal/Voice BERHENTI/
    STOP) yang menjawab "Berhenti" wajah NORMAL + mulut
    bergerak; "S" sesudahnya tetap diam dan tidak
    membatalkan jawaban itu. Sejak v1.2.14 perintah arah
    itu JUGA menggerakkan motor L298N (ENA D32, IN1 D19,
    IN2 D18, ENB D33, IN3 D17, IN4 D16; kiri/kanan putar
    di tempat seperti sketch Motor Bluetooth v1.2).
    Pengaman jog 1,2 detik: motor hanya jalan selama
    perintah arah diulang (tombol ditahan mengulang tiap
    200 ms); ketuk/Terminal sekali = jalan 1,2 detik lalu
    berhenti sendiri diam; "S"/STOP/putus Bluetooth =
    motor berhenti. Kecepatan slider aplikasi digit 2-9
    memetakan PWM 100-255 (minimum anti-stall; digit 0/1
    tetap LED OFF/ON, tidak diubah), belok putar di
    tempat 70% kecepatan lurus. Sinkron roda v1.2.18:
    polaritas motor kiri dibalik di program
    (BALIK_MOTOR_A=true, Motor A=roda kiri OUT1/OUT2,
    Motor B=roda kanan OUT3/OUT4) karena gejala roda
    kanan maju tetapi kiri mundur saat perintah maju;
    trim kecepatan per motor TRIM_MOTOR_A/B (persen)
    untuk meluruskan jalan. Stabilitas v1.2.17:
    ramp PWM bertahap tiap 20 ms (naik penuh +-300 ms,
    berhenti +-100 ms), perintah ulangan yang sama hanya
    me-refresh jog tanpa menulis ulang pin/PWM, ganti
    arah berlawanan jeda berhenti +-100 ms dulu, dan
    halangan sensor butuh 2 bacaan median <20 cm
    berurutan (debounce) supaya tidak false-trigger.
    Perintah
    motor tidak mengubah LED. Tidak ada layar pertanyaan/notifikasi
    perintah. Status scr=7 dikirim seketika pada perintah
    baru supaya APK v1.42 memulai suara dan mulut virtual
    pada pemicu yang sama; jeda yang tersisa hanya latensi
    Bluetooth sekitar 0,1-0,3 detik. Perintah berkedip
    (BLINK/BLINK5) juga langsung layar jawaban 3 detik
    wajah SENANG + mulut bergerak + teks "Lampu
    berkedip"; kedip LED tetap berjalan sesudah jawaban
    selesai sampai dihentikan (BLINK5 berhenti sendiri
    sesudah 5x). BLINK STOP/BLINK OFF benar-benar
    menghentikan kedip (LED D2 mati, ekspresi negatif)
    dan juga menjawab mulut bergerak + teks "Lampu
    berkedip mati" wajah NORMAL.
  - OLED VIRTUAL DI APK (sejak v1.2.5): status OLED dikirim
    ke aplikasi ArduinoBluetoothUNPAM v1.42 lewat Bluetooth
    SPP (tanpa internet), supaya menu OLED di aplikasi
    mengikuti OLED asli: layar sambutan/wajah/Bluetooth
    Terhubung/Terputus/jawaban LED/motor, ekspresi, kedip,
    LED D2, musik, dan jarak sensor depan (dist=<cm>,
    -1 = tanpa gema) untuk ditampilkan APK v1.42 di bawah
    kotak OLED virtual; jarak TIDAK lagi tampil di OLED
    fisik (dihapus v1.2.16, hanya di APK). Jawaban
    halangan sensor memakai scr=8 (lihat wiring sensor).
    Baris status dikirim saat berubah + heartbeat 1 detik,
    hanya saat aplikasi (klien SPP) tersambung.
  - LED D2 bawaan board (GPIO2) HANYA dikontrol APK/
    perintah SPP dan tombol BOOT; LED tidak nyala/mati
    sendiri karena status Bluetooth. Saat boot LED MATI.
    Bluetooth konek/putus dan musik tidak mengubah LED.
    Tombol BOOT tekan singkat = toggle LED ON/OFF manual.
  - ROBOT TIDAK BISA BICARA di versi ini — suara butuh
    internet (Google TTS) dan WiFi dihapus. Ini konsekuensi
    versi Bluetooth saja, bukan bug.

  KENAPA DIBUAT (baca dulu):
  v1.1.0/v1.1.1 (Bluetooth + WiFi + web + TTS bersamaan)
  CRASH LOOP di board tanpa PSRAM ini: heap bebas sesudah
  start hanya ~25 KB; saat Mode Pintar mau bicara, alokasi
  DMA I2S gagal ("allocate DMA buffer failed"), OOM, "TTS:
  setPinout gagal", lalu "Guru Meditation Error: Core 1
  panic'ed (StoreProhibited)" -> reboot terus. v1.2.0
  membuang semua yang memakan memori (WiFi, web, TTS, Mode
  Pintar) sehingga heap lega dan robot stabil.

  WIRING OLED 1.3" SH1106 (128x64, I2C, alamat 0x3C):
    VCC  -> 3V3 (JANGAN 5V)
    GND  -> GND
    SCL  -> D22
    SDA  -> D21
  WIRING MAX98357A (I2S):
    VIN  -> 5V (ADAPTER TERPISAH, lihat daya di bawah)
    GND  -> GND (common ground)
    SD   -> 3V3
    DIN  -> D4
    BCLK -> D23
    LRC  -> D5
    Speaker 4 ohm 3W -> OUT+ / OUT-
    GAIN tidak disambung (9 dB).
  LED D2 bawaan board (GPIO2) — tanpa kabel.
  Bluetooth internal (tanpa kabel), nama "ESP32-Speaker".
  WIRING L298N (driver motor, sejak v1.2.14):
    ENA -> D32   IN1 -> D19   IN2 -> D18
    ENB -> D33   IN3 -> D17   IN4 -> D16
    OUT1/OUT2 -> Motor A, OUT3/OUT4 -> Motor B
    +12V -> baterai motor 6-12V (BUKAN dari ESP32)
    GND  -> GND baterai DAN GND ESP32 (wajib common)
    Jumper ENA/ENB DILEPAS (kecepatan PWM dari ESP32).
    Jumper 5V kuning TETAP untuk baterai 6-12V.
    +5V regulator L298N -> VIN ESP32 HANYA sesudah diukur
    +-5V; JANGAN baterai langsung ke VIN.
  WIRING BUZZER + SENSOR JARAK HY-SRF05 (v1.2.14):
    Buzzer (modul aktif) -> D13, GND -> GND.
    HY-SRF05 VCC -> 5V, GND -> GND, TRIG -> D15,
    ECHO -> D35 lewat pembagi tegangan 1k+2k
    (ECHO 5V, D35 maks 3,3V — divider WAJIB).
    Sensor menghadap DEPAN mobil: halangan <20 cm
    buzzer menyala terus, bebas >25 cm buzzer mati
    (histeresis 20/25 cm, konstanta di kode).
    Halangan masuk <20 cm (sekali per kejadian): buzzer
    menyala terus selama halangan, motor BERHENTI, OLED
    fisik menjawab wajah TERKEJUT + mulut bergerak +
    teks "Berhenti ada halangan" 3 detik, dan status
    scr=8 dikirim seketika supaya APK v1.42 bersuara
    "Berhenti ada halangan" + mulut virtual bersamaan.
    Selama halangan tetap <20 cm tidak mengulang;
    bebas >25 cm buzzer mati dan halangan berikutnya
    memicu lagi. Perintah gerak berikutnya dari user
    tetap dihormati. Jarak TIDAK tampil di OLED fisik,
    hanya di OLED APK (field dist).
    D12 (strapping) tetap kosong.
  TANPA WiFi/web/hosting di v1.2.18.

  DAYA AMPLIFIER WAJIB DIPISAH (baca CARA-PASANG):
    Adapter 5V 2A sendiri untuk MAX98357A + common ground
    + elco 470uF dekat modul. Bila amplifier ikut rel 5V
    NodeMCU, tegangan drop saat speaker berbunyi -> brownout
    -> robot mati/reset. Program tidak bisa menahan
    masalah daya ini.

  LIBRARY YANG DIBUTUHKAN (pasang sekali saja):
  - "ESP32-A2DP" v1.8.12
  - "U8g2" by olikraus
  (Tidak perlu lagi ESP32-audioI2S di v1.2.18.)

  BOARD: ESP32 Dev Module 38 pin
  Core: ESP32 3.3.12 (teruji compile)
  Partition Scheme: Default (1,25 MB) — program ini kecil
  karena tanpa WiFi/web/TTS. Bila compile bilang "Sketch
  too big", ganti ke Huge APP (3MB No OTA/1MB SPIFFS).

  Dibangun dari: Robot AI Pintar v1.1.1 (gabungan BT+WiFi).
  v1.2.0: WiFi, web, TTS, Mode Pintar DIHAPUS total —
  Bluetooth A2DP + SPP saja, OLED wajah + BT, LED D2
  dikendalikan lewat perintah Bluetooth SPP dan tombol BOOT.
  v1.2.1: parser SPP tambah "1"/"0" (panel LED aplikasi
  ArduinoBluetoothUNPAM v1.23) — tombol power kirim 1 = LED
  nyala, 0 = LED mati; perintah lama tetap jalan.
  v1.2.2: layar sambutan UNPAM di awal (Selamat Datang di
  UNPAM / S2 - Teknik Informatika / Kelas IoT - Semester 3,
  lalu Nama Mahasiswa AKH EKA ARFIAN IRHAM IRPA + ROBOT
  PINTAR A2I2), masing-masing 5 detik; OLED menampilkan
  "Bluetooth Terhubung" 4 detik saat Bluetooth konek.
  Tetap Bluetooth saja tanpa WiFi; wajah, SPP, LED, dan
  BOOT tidak berubah.
  v1.2.3: "ROBOT PINTAR A2I2" pindah ke layar sambutan 3
  tersendiri (judul besar, 5 detik) sesudah layar Nama
  Mahasiswa, sebelum wajah. Layar "Bluetooth Terhubung"
  saat Bluetooth konek tetap. Selain itu tidak berubah.
  v1.2.4: OLED juga menampilkan "Bluetooth Terputus"
  selama 4 detik saat Bluetooth berubah dari tersambung
  menjadi terputus. Layar status terakhir menang bila
  konek/terputus berurutan cepat, dan layar status tidak
  memotong sambutan. Selain itu tidak berubah.
  v1.2.5: status OLED dikirim ke aplikasi lewat Bluetooth
  SPP untuk OLED virtual di menu OLED aplikasi v1.30
  (tanpa internet). Format baris:
  OLED scr=<0-5> expr=<0-11> blink=<0|1> led=<0|1> music=<0|1>
  scr: 0=sambutan1, 1=sambutan2, 2=sambutan3, 3=wajah,
  4=Bluetooth Terhubung, 5=Bluetooth Terputus.
  Dikirim saat status berubah + heartbeat 1 detik, hanya
  saat klien SPP tersambung. OLED asli, wajah, SPP masuk,
  LED, dan BOOT tidak berubah.
  v1.2.6: ekspresi otomatis mengikuti keadaan LED D2 yang
  stabil. LED nyala (manual nyala, AUTO + Bluetooth media
  tersambung, atau BLINK/BLINK5 yang diperintah) memakai
  ekspresi positif NORMAL/SENANG/LUCU/TERKEJUT/KEDIP/CINTA.
  LED mati (manual mati atau AUTO + Bluetooth belum
  tersambung) memakai ekspresi negatif SEDIH/MARAH/KESAL/
  TIDUR/JULING/NGANTUK. Ekspresi berganti acak dalam
  kelompoknya tiap 10 detik dan langsung berganti saat
  keadaan LED berubah. Musik + LED nyala = SENANG; musik +
  LED mati tetap negatif. Kedip mata tetap tiap 3 detik.
  Ekspresi manual/AUTO OFF tetap dihormati. Wajah, sambutan,
  layar Bluetooth, SPP, LED, BOOT, dan status OLED ke APK
  tidak berubah.
  v1.2.7: mode LED otomatis DIHAPUS. LED D2 saat boot MATI
  dan hanya berubah karena perintah APK/SPP ("1"/"0",
  LED ON/OFF/T, BLINK/BLINK5/BLINK STOP) atau tombol BOOT
  tekan singkat. Status Bluetooth dan musik tidak mengubah
  LED; layar Bluetooth Terhubung/Terputus dan titik BT di
  OLED tetap mengikuti koneksi media. Ekspresi mengikuti
  LED yang dikontrol itu (nyala/blink diperintah = positif,
  mati = negatif, ganti tiap 10 detik, kedip mata tiap
  3 detik). Perintah LED AUTO tidak lagi menghidupkan mode
  otomatis dan tidak mengubah LED. Selain itu tidak berubah.
  v1.2.8: layar pertanyaan lalu jawaban OLED sesuai LED
  D2. Perintah LED ON/OFF eksplisit menampilkan pertanyaan
  2,5 detik, lalu jawaban wajah positif/negatif + mulut
  bergerak tiap 160 ms + teks "Led D2 sudah menyala" /
  "Led D2 sudah mati" 3,5 detik, lalu wajah normal.
  BLINK/boot tidak memicu; sambutan tidak dipotong. Status
  OLED ke APK diperluas dengan layar pertanyaan/jawaban.
  Aturan LED v1.2.7 tetap: LED dikontrol APK/perintah,
  "1" ON positif, "0" OFF negatif. Selain itu tidak berubah.
  v1.2.9: timing pertanyaan/jawaban dipercepat supaya
  mulut bareng suara speaker dari APK v1.35. Pertanyaan
  menjadi 1,5 detik dan jawaban menjadi 3 detik; toggle
  mulut tetap tiap 160 ms. APK v1.35 menunda suara sampai
  fase jawaban (scr=7). Perilaku lain tetap v1.2.8.
  v1.2.10: layar pertanyaan/notifikasi perintah DIHAPUS.
  Perintah LED ON/OFF eksplisit langsung menampilkan
  layar jawaban wajah positif/negatif + mulut bergerak
  tiap 160 ms + teks "Led D2 sudah menyala" / "Led D2
  sudah mati" selama 3 detik. Status scr=7 dikirim
  seketika saat perintah diterima (di luar sambutan),
  sehingga APK v1.35 memulai suara dan mulut virtual pada
  pemicu yang sama; jeda tersisa hanya latensi Bluetooth
  sekitar 0,1-0,3 detik. Baris SPP lama dari APK untuk
  frasa pertanyaan diterima dan diabaikan diam-diam demi
  kompatibilitas. scr=6 tidak lagi dipakai/dikirim.
  Aturan LED manual, sambutan, layar Bluetooth, wajah,
  dan perilaku lain tetap.
  v1.2.11: mulut berbicara juga untuk perintah motor
  aplikasi F/B/L/R/S (tombol Controller, Terminal, Voice)
  dan kata terminal MAJU/MUNDUR/KANAN/KIRI/BERHENTI/STOP:
  langsung layar jawaban 3 detik mulut bergerak tiap
  160 ms + teks "Maju"/"Mundur"/"Belok kanan"/"Belok
  kiri" wajah SENANG, "Berhenti" wajah NORMAL; scr=7
  seketika memicu suara + mulut virtual APK v1.36 bareng
  mulut fisik. Hanya respons mulut/teks — tidak ada
  penggerak motor L298N di sketch ini dan LED tidak
  berubah oleh perintah motor. Perintah terbaru (LED
  atau motor) menggantikan jawaban berjalan; sambutan
  tidak dipotong. Selain itu tetap v1.2.10.
  v1.2.12: perbaikan tombol Controller (pasangan APK
  v1.37). "S" dari melepas tombol arah kini DIAM: tidak
  ada jawaban "Berhenti", tidak ada pemicu suara scr=7,
  dan jawaban arah yang sedang tampil tidak dipotong
  (selesai 3 detik lalu wajah normal). Berhenti
  eksplisit STOP/BERHENTI tetap menjawab "Berhenti"
  wajah NORMAL + mulut bergerak + scr=7 seketika; "S"
  sesudah STOP diam dan tidak membatalkannya.
  Pengulangan arah yang sama saat tombol ditahan
  (tiap 200 ms) hanya memperpanjang jawaban/mulut,
  tanpa scr=7 pemicu suara berulang; arah berbeda atau
  perintah baru tetap jawaban baru + scr=7. Selain itu
  tetap v1.2.11.
  v1.2.13: perbaikan blink (pasangan APK v1.38).
  BLINK/BLINK5 kini juga layar jawaban 3 detik wajah
  SENANG + mulut bergerak tiap 160 ms + teks "Lampu
  berkedip" + scr=7 seketika, supaya mulut bareng suara
  APK (sebelumnya mulut diam, suara jalan sendiri).
  Kedip LED tetap berjalan sesudah jawaban selesai
  sampai dihentikan; BLINK5 berhenti sendiri sesudah
  5x. BLINK STOP dan BLINK OFF (juga BLINKSTOP/
  BLINKOFF, tidak peka huruf besar/kecil) benar-benar
  menghentikan kedip: mode blink mati, LED D2 mati,
  ekspresi mengikuti LED mati (negatif), dan menjawab
  mulut bergerak + teks "Lampu berkedip mati" wajah
  NORMAL + scr=7 seketika. Selain itu tetap v1.2.12.
  v1.2.14: penggerak motor L298N ditambahkan (pasangan
  APK tetap v1.38, tidak diubah). ENA D32, IN1 D19,
  IN2 D18, ENB D33, IN3 D17, IN4 D16 — tidak bentrok
  OLED D21/D22, MAX98357A D4/D23/D5, LED D2. F/MAJU
  kedua motor maju, B/MUNDUR mundur, L/KIRI dan
  R/KANAN putar di tempat (semantik sketch Motor
  Bluetooth v1.2). Pengaman jog 0,8 detik: perintah
  arah harus diulang (tombol ditahan 200 ms) supaya
  motor terus jalan; tanpa pengulangan motor berhenti
  sendiri diam. "S" lepas tombol = motor berhenti
  diam; STOP/BERHENTI = motor berhenti + jawaban
  "Berhenti"; putus Bluetooth SPP = motor berhenti
  diam; boot motor berhenti. Kecepatan PWM LEDC
  1000 Hz 8 bit, awal 200/255; slider aplikasi digit
  2-9 mengatur kecepatan (map ke 0-255), digit 0/1
  tetap LED OFF/ON sesuai aturan. Buzzer D13 +
  HY-SRF05 TRIG D15/ECHO D35 (divider 1k+2k wajib)
  langsung diimplementasikan: sensor depan mobil,
  ukur non-blocking interrupt ECHO tiap 100 ms,
  halangan <20 cm buzzer menyala, >25 cm mati
  (histeresis, konstanta JARAK_HALANGAN_CM/
  JARAK_BEBAS_CM mudah diganti); tanpa suara/mulut
  OLED otomatis karena halangan. D12 strapping
  tetap kosong. Jawaban mulut/
  teks/suara arah, Stop, LED, blink persis v1.2.13.
  v1.2.15: jarak HY-SRF05 ditampilkan di OLED fisik
  (pasangan APK v1.40). Layar wajah normal menampilkan
  baris kecil "Jarak: N cm" di pojok bawah (tanpa gema
  "Jarak: -- cm"), digambar sesudah gambarWajah() yang
  tetap verbatim, gambar ulang hanya bila nilai cm
  berubah dan maks 4x/detik. Layar jawaban/sambutan/
  Bluetooth tanpa baris jarak. Protokol status ke APK
  tambah field dist=<cm bulat|-1>, dikirim saat berubah
  >=1 cm dibatasi maks 4x/detik + heartbeat; pemicu
  jawaban scr=7 tetap seketika. Pengukuran non-blocking,
  buzzer histeresis <20 ON >25 OFF, motor, LED, blink,
  dan perilaku lain persis v1.2.14.
  v1.2.16: halangan sensor dijawab buzzer + mulut +
  suara (pasangan APK v1.41). Baris jarak di OLED
  fisik DIHAPUS (jarak hanya tampil di OLED APK lewat
  field dist yang tetap dikirim). Halangan masuk
  <20 cm, sekali per kejadian: buzzer menyala terus
  selama halangan (histeresis OFF >25 cm tetap),
  motor berhenti, layar jawaban 3 detik wajah
  TERKEJUT + mulut bergerak tiap 160 ms + teks
  "Berhenti ada halangan", status scr=8 BARU dikirim
  seketika sebagai pemicu APK v1.41 bersuara
  "Berhenti ada halangan" + mulut virtual bersamaan.
  Selama halangan tetap <20 cm tidak mengulang;
  sesudah bebas >25 cm halangan berikutnya memicu
  lagi. Jawaban halangan menggantikan jawaban perintah
  yang sedang tampil; sambutan tidak dipotong (antre,
  buzzer tetap bunyi seketika). Perintah user
  sesudahnya menggantikan jawaban halangan, perintah
  gerak berikutnya tetap dihormati. Selain itu persis
  v1.2.15.
  v1.2.17: stabilkan gerakan motor L298N (pasangan APK
  tetap v1.42, tidak diubah). Ramp PWM bertahap tiap
  20 ms menuju target (naik penuh +-300 ms, berhenti
  S/STOP/halangan turun singkat +-100 ms, putus SPP
  seketika), tidak melonjak saat mulai/berhenti/ganti
  kecepatan. Perintah arah ulangan yang sama saat
  tombol ditahan hanya me-refresh timer jog; pin IN/PWM
  ditulis hanya bila berubah (cache), jadi tidak glitch
  tiap 200 ms. Jog timeout 0,8 -> 1,2 detik supaya jeda
  Bluetooth sesaat tidak membuat motor tersendat; ketuk
  sekali jalan 1,2 detik. Ganti arah berlawanan
  (maju<->mundur, kiri<->kanan) ramp turun + jeda
  berhenti +-100 ms sebelum arah baru; ganti arah lain
  ramp turun ke pelan dulu. Belok putar di tempat 70%
  kecepatan lurus. Digit slider 2-9 memetakan PWM
  100-255 (minimum anti-stall), awal tetap 200.
  Sensor: jarak median 3 bacaan + debounce 2 bacaan
  <20 cm berurutan sebelum buzzer/motor berhenti/
  jawaban halangan; bacaan tidak masuk akal (<1 cm
  atau >450 cm, ECHO melayang) diabaikan. Histeresis
  20/25 dan sekali per kejadian tetap. Selain itu
  Histeresis
  20/25 dan sekali per kejadian tetap. Selain itu
  persis v1.2.16.
  v1.2.18: sinkronkan roda kanan-kiri (pasangan APK
  tetap v1.42, tidak diubah). Gejala di v1.2.17: saat
  perintah maju roda kanan maju tetapi roda kiri
  mundur, robot berputar — polaritas motor kiri
  terbalik terhadap asumsi kode (motor terpasang
  cermin / kabel OUT tertukar). Perbaikan di program:
  konstanta BALIK_MOTOR_A=true membalik tanda Motor A
  (roda kiri, OUT1/OUT2) di terapkanPinMotor(),
  BALIK_MOTOR_B=false (roda kanan, OUT3/OUT4), jadi
  F kedua roda maju, B kedua mundur, L putar kiri
  (kiri mundur + kanan maju), R putar kanan (kiri
  maju + kanan mundur). JANGAN juga menukar kabel OUT
  motor kiri, nanti terbalik dua kali. Bila hasil tes
  malah terbalik (kedua roda mundur saat F, atau
  kanan mundur kiri maju), tukar konstanta menjadi
  BALIK_MOTOR_A=false dan BALIK_MOTOR_B=true. Trim
  kecepatan per motor TRIM_MOTOR_A/TRIM_MOTOR_B
  (persen, bawaan 100/100): PWM ENA/ENB dihitung
  terpisah; bila robot belok sendiri ke kiri saat
  maju, turunkan TRIM_MOTOR_B (kanan) atau naikkan
  TRIM_MOTOR_A (kiri) sedikit, mis. 95, dan
  sebaliknya. Selain itu persis v1.2.17.
  v1.2.19 (varian 38 pin): hasil tes hardware 18 Des
  2026 — belok kanan/kiri tertukar dan maju/mundur
  zigzag (roda belakang kanan dan depan kiri berlawanan
  arah). Polaritas ditukar sesuai petunjuk v1.2.18:
  BALIK_MOTOR_A=false, BALIK_MOTOR_B=true. Sekarang
  F kedua roda maju, B kedua mundur, L putar kiri,
  R putar kanan. JANGAN menukar kabel OUT. Selain itu
  persis v1.2.18 varian 38 pin.
  v1.2.20 (varian 38 pin): hasil tes v1.2.19 belok
  sudah benar tetapi maju/mundur tertukar. Tanda arah
  F/B dibalik di terapkanPinMotor(), L/R tidak diubah.
  Wiring sama persis, jangan pindah kabel. Selain itu
  persis v1.2.19.
  v1.2.21 (varian 38 pin): hasil tes v1.2.20 maju
  sedikit belok kanan, mundur belok kiri — roda kiri
  lebih cepat dari kanan. TRIM_MOTOR_A (kiri) diturunkan
  100 -> 92 supaya maju/mundur lurus. Bila masih belok
  kanan turunkan lagi (mis. 88); bila jadi belok kiri
  naikkan (mis. 96). Wiring sama persis. Selain itu
  persis v1.2.20.
  PINOUT ESP32 38 pin (19 pin per sisi, atas ke bawah;
  antena di ATAS, port USB di BAWAH; tulisan pin ada di
  BELAKANG board)
  KIRI (atas ke bawah) | KANAN (atas ke bawah)
  ---------------------+----------------------
  3V3                  | GND
  EN                   | D23
  VP (36)              | D22
  VN (39)              | TX0 (1)
  D34                  | RX0 (3)
  D35                  | D21
  D32                  | GND
  D33                  | D19
  D25                  | D18
  D26                  | D5
  D27                  | D17
  D14                  | D16
  D12                  | D4
  GND                  | D0 (BOOT)
  D13                  | D2 (LED)
  SD2 (JANGAN)         | D15
  SD3 (JANGAN)         | SD1 (JANGAN)
  GND                  | SD0 (JANGAN)
  VIN (5V)             | CLK (JANGAN)
  ------------------------------------------------------------
  NOMOR GPIO SAMA PERSIS dengan board 30 pin — program
  tidak berubah, hanya posisi fisik pin yang beda.
  WIRING DI BOARD 38 PIN INI:
    OLED:        VCC->3V3  GND->GND  SCL->D22  SDA->D21
    MAX98357A:   BCLK->D23  LRC->D5  DIN->D4  SD->3V3
                 VIN->5V adapter terpisah, GND common
    L298N:       ENA->D32  IN1->D19  IN2->D18
                 ENB->D33  IN3->D17  IN4->D16
    Buzzer:      -> D13
    HY-SRF05:    TRIG->D15, ECHO->D35 (divider 1k+2k)
    Baterai 2x18650: merah (+) -> VIN (pojok bawah
    kiri) DAN terminal +12V L298N; hitam (-) -> GND
    ESP32 DAN GND L298N (common ground wajib)
  Pin SD2/SD3/SD0/SD1/CLK jalur flash internal:
  JANGAN disambung apa pun.
  Folder sketch harus bernama sama:
  robot-ai-pintar-v1.2.21-38pin
  ============================================================
*/

#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "ESP_I2S.h"
#include "BluetoothA2DPSink.h"
#include <BluetoothSerial.h>
#include <freertos/FreeRTOS.h>  // tugas OLED core 0
#include <freertos/task.h>

// Nama Bluetooth yang muncul di HP (A2DP + SPP, satu perangkat).
#define NAMA_BLUETOOTH "ESP32-Speaker"

// Pin I2S ke MAX98357A
#define PIN_BCLK 23   // BCLK
#define PIN_LRC   5   // LRC (WS)
#define PIN_DIN   4   // DIN (data)

// Tombol BOOT board (GPIO0) — tekan singkat = toggle LED D2
#define PIN_BOOT 0

// LED D2 bawaan board
#define LED_D2 2

// L298N driver motor (v1.2.14) — tidak bentrok OLED
// D21/D22, MAX98357A DIN D4/BCLK D23/LRC D5, LED D2.
#define PIN_ENA 32
#define PIN_IN1 19
#define PIN_IN2 18
#define PIN_ENB 33
#define PIN_IN3 17
#define PIN_IN4 16

// Buzzer + sensor jarak HY-SRF05 (v1.2.14). D12
// strapping tetap kosong.
#define PIN_BUZZER 13        // buzzer modul aktif (HIGH = bunyi)
#define PIN_HYSRF05_TRIG 15  // HY-SRF05 TRIG
#define PIN_HYSRF05_ECHO 35  // HY-SRF05 ECHO via divider 1k+2k (input saja)
// Ambang halangan (cm) — ganti di sini bila perlu.
// Histeresis: buzzer ON bila jarak < JARAK_HALANGAN_CM,
// OFF bila > JARAK_BEBAS_CM, di antaranya tetap.
const float JARAK_HALANGAN_CM = 20.0;
const float JARAK_BEBAS_CM = 25.0;
const unsigned long INTERVAL_UKUR_MS = 100;  // ukur tiap 100 ms

// ---------- Bluetooth ----------
I2SClass i2s;
BluetoothA2DPSink a2dp_sink(i2s);
BluetoothSerial SerialBT;   // SPP: perintah dari HP
bool btTerhubung = false;
bool sedangMemutar = false;
int volumeBT = 80;  // 0-127 (dari HP)
bool btJalan = false;     // true = A2DP sudah start (I2S0 milik BT)

// ---------- OLED ----------
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

const int MK = 32, MN = 96, MY = 22;
const int MULUT_X = 64, MULUT_Y = 48;

const char* namaEkspresi[] = {
  "NORMAL", "SENANG", "SEDIH", "MARAH", "KESAL", "LUCU",
  "TERKEJUT", "TIDUR", "KEDIP", "CINTA", "JULING", "NGANTUK"
};
const int JUMLAH_EKSPRESI = 12;

// ---------- Keadaan ----------
volatile int ekspresi = 0;
bool autoMode = true;              // true = ekspresi ikut LED, ganti tiap 10 detik
unsigned long tGanti = 0;
unsigned long intervalGanti = 10000;

bool ledState = false;             // LED D2 dikontrol APK/perintah/BOOT; boot MATI
bool ledStabilSebelumnya = false;  // keadaan LED terkontrol terakhir (untuk ekspresi)

volatile bool kedipAktif = false;
unsigned long kedipSelesai = 0;
unsigned long kedipBerikutnya = 0; // millis() kedip mata berikutnya (tiap 3 detik)
unsigned long kedipCount = 0;

// Mulut bergerak hanya saat layar jawaban LED
// (v1.2.10): di-toggle tiap 160 ms oleh tugas OLED, dan
// dikembalikan false sesudah jawaban selesai supaya wajah
// normal gambarWajah() tidak bermulut terbuka terus.
volatile bool mulutBuka = false;

volatile bool perluGambar = true;

// ---------- Layar OLED (v1.2.4, jawaban LED v1.2.10) ----------
// Urutan layar: sambutan 1 (5 detik) -> sambutan 2 (5 detik)
// -> sambutan 3 "ROBOT PINTAR A2I2" (5 detik) -> wajah. Bila
// Bluetooth konek, layar "Bluetooth Terhubung" tampil 4 detik;
// bila Bluetooth terputus sesudah pernah tersambung, layar
// "Bluetooth Terputus" tampil 4 detik. Keduanya lalu kembali
// ke wajah. Layar status tidak memotong sambutan: bila status
// berubah saat sambutan, layar status TERAKHIR tampil sesudah
// sambutan selesai.
// v1.2.10: perintah LED ON/OFF eksplisit LANGSUNG masuk
// layar jawaban wajah + mulut bergerak (3 detik), tanpa
// layar pertanyaan/notifikasi perintah. Perintah terbaru
// menang (jawaban dimulai lagi). Jawaban tidak memotong
// sambutan (antre sesudahnya); status Bluetooth yang
// berubah saat jawaban tampil sesudah jawaban selesai.
enum LayarOled {
  LAYAR_SAMBUTAN_1,
  LAYAR_SAMBUTAN_2,
  LAYAR_SAMBUTAN_3,
  LAYAR_BT_TERHUBUNG,
  LAYAR_BT_TERPUTUS,
  LAYAR_JAWAB,
  LAYAR_WAJAH
};
volatile int layar = LAYAR_SAMBUTAN_1;
volatile unsigned long layarMulai = 0;  // millis() layar ini mulai tampil
volatile int mintaLayarStatusBT = -1;   // -1 tidak ada, 1 terhubung, 0 terputus
volatile unsigned long urutanLayarStatusBT = 0;  // naik tiap status BT berubah
volatile bool jawabanLedOn = false;     // LED hasil perintah pemicu jawaban
// Jenis jawaban layar scr=7 (v1.2.11): LED atau motor.
// Sejak v1.2.14 perintah motor juga menggerakkan L298N.
enum JenisJawaban {
  JAWAB_LED, JAWAB_MAJU, JAWAB_MUNDUR,
  JAWAB_KANAN, JAWAB_KIRI, JAWAB_BERHENTI,
  JAWAB_BLINK, JAWAB_BLINK_MATI, JAWAB_HALANGAN
};
volatile int jawabanJenis = JAWAB_LED;
volatile unsigned long urutanJawaban = 0; // naik tiap jawaban BARU (pemicu scr=7/8)
// v1.2.12: jawaban baru sudah diminta tetapi belum mulai
// tampil (mis. antre sambutan / tugas OLED belum jalan).
// Pengulangan arah yang sama saat itu tidak memicu lagi.
volatile bool jawabanAntre = false;
// v1.2.12: naik tiap pengulangan arah yang sama saat
// tombol ditahan — hanya memperpanjang jawaban/mulut,
// TANPA urutanJawaban baru, jadi tanpa scr=7 pemicu
// suara berulang.
volatile unsigned long urutanPerpanjangJawaban = 0;
volatile bool siklusEkspresiUlang = false;  // jawaban selesai: siklus 10 detik mulai lagi
// Pemicu jawaban LED (dipanggil dari loop(): perintah SPP
// LED ON/OFF/"1"/"0"/toggle dan tombol BOOT). Tugas OLED
// langsung menampilkan layar jawaban; perintah terbaru
// menang. Tidak ada layar pertanyaan/notifikasi perintah.
void mulaiJawabanLed(bool ledOn) {
  jawabanJenis = JAWAB_LED;
  jawabanLedOn = ledOn;
  jawabanAntre = true;
  urutanJawaban++;
}

// Pemicu jawaban motor (v1.2.11, diperbaiki v1.2.12):
// langsung layar jawaban mulut bergerak, perintah
// terbaru menang. LED tidak diubah.
// Pengulangan ARAH yang sama (tombol ditahan, aplikasi
// mengulang tiap 200 ms) saat jawaban arah itu sedang
// tampil/antre hanya memperpanjang jawaban/mulut —
// tidak ada urutanJawaban baru, jadi tidak ada scr=7
// pemicu suara berulang. Arah berbeda, berhenti
// eksplisit, atau jawaban belum aktif = jawaban baru.
void mulaiJawabanMotor(int jenis) {
  bool arah = (jenis == JAWAB_MAJU || jenis == JAWAB_MUNDUR ||
               jenis == JAWAB_KANAN || jenis == JAWAB_KIRI);
  if (arah && jawabanJenis == jenis &&
      (layar == LAYAR_JAWAB || jawabanAntre)) {
    urutanPerpanjangJawaban++;  // perpanjang saja, diam soal suara
    return;
  }
  jawabanJenis = jenis;
  jawabanAntre = true;
  urutanJawaban++;
}

// Pemicu jawaban blink (v1.2.13): BLINK/BLINK5 dan
// BLINK STOP/BLINK OFF langsung layar jawaban mulut
// bergerak, sama seperti LED/motor. Satu perintah
// eksplisit = satu jawaban baru + scr=7 seketika.
// jawabanLedOn diisi hasil akhir LED (berkedip = nyala,
// berkedip mati = mati) supaya status led saat jawaban
// stabil, tidak ikut fase kedip sesaat.
void mulaiJawabanBlink(bool berkedipMati) {
  jawabanJenis = berkedipMati ? JAWAB_BLINK_MATI : JAWAB_BLINK;
  jawabanLedOn = !berkedipMati;
  jawabanAntre = true;
  urutanJawaban++;
}

// Pemicu jawaban halangan sensor (v1.2.16): dipanggil
// jagaSensor() hanya pada tepi masuk halangan <20 cm.
// Layar jawaban TERKEJUT + mulut bergerak + teks
// "Berhenti ada halangan"; status scr=8 (bukan 7)
// dikirim seketika supaya APK v1.41 bersuara teks yang
// sama + mulut virtual bersamaan. Menggantikan jawaban
// perintah yang sedang tampil; sambutan tidak dipotong
// (antre seperti jawaban lain).
void mulaiJawabanHalangan() {
  jawabanJenis = JAWAB_HALANGAN;
  jawabanAntre = true;
  urutanJawaban++;
}

// Ekspresi + teks layar jawaban menurut jenisnya.
// Teks persis sama dengan suara APK v1.41.
int ekspresiJawaban() {
  switch (jawabanJenis) {
    case JAWAB_LED:        return jawabanLedOn ? 1 : 2;  // SENANG / SEDIH
    case JAWAB_BERHENTI:   return 0;                      // NORMAL
    case JAWAB_BLINK_MATI: return 0;                      // NORMAL
    case JAWAB_HALANGAN:   return 6;                      // TERKEJUT
    default:               return 1;                      // SENANG (gerak/berkedip)
  }
}
const char* teksJawaban() {
  switch (jawabanJenis) {
    case JAWAB_MAJU:     return "Maju";
    case JAWAB_MUNDUR:   return "Mundur";
    case JAWAB_KANAN:    return "Belok kanan";
    case JAWAB_KIRI:     return "Belok kiri";
    case JAWAB_BERHENTI:   return "Berhenti";
    case JAWAB_BLINK:      return "Lampu berkedip";
    case JAWAB_BLINK_MATI: return "Lampu berkedip mati";
    case JAWAB_HALANGAN:   return "Berhenti ada halangan";
    default:             return jawabanLedOn ? "Led D2 sudah menyala"
                                              : "Led D2 sudah mati";
  }
}

void segitigaIsi(int x1, int y1, int x2, int y2, int x3, int y3) {
  int ymin = min(y1, min(y2, y3));
  int ymax = max(y1, max(y2, y3));
  for (int y = ymin; y <= ymax; y++) {
    int xa = x1, xb = x1;
    if (y2 != y1) xa = x1 + (x2 - x1) * (y - y1) / (y2 - y1);
    if (y3 != y1) xb = x1 + (x3 - x1) * (y - y1) / (y3 - y1);
    if (y2 != y1 && y3 != y2) {
      int xc = x2 + (x3 - x2) * (y - y2) / (y3 - y2);
      if (y >= min(y2, y3) && y <= max(y2, y3)) { xa = min(xa, xc); xb = max(xb, xc); }
    }
    if (xa > xb) { int t = xa; xa = xb; xb = t; }
    u8g2.drawHLine(xa, y, xb - xa + 1);
  }
}

void gambarHati(int cx, int cy, int r) {
  u8g2.drawDisc(cx - r / 2, cy - r / 3, r / 2 + 1);
  u8g2.drawDisc(cx + r / 2, cy - r / 3, r / 2 + 1);
  segitigaIsi(cx - r - 1, cy, cx + r + 1, cy, cx, cy + r + 2);
}

void senyum() {
  u8g2.drawCircle(MULUT_X, MULUT_Y - 8, 12);
  u8g2.setDrawColor(0);
  u8g2.drawBox(MULUT_X - 14, MULUT_Y - 22, 28, 14);
  u8g2.setDrawColor(1);
}

void gambarMata(int e) {
  u8g2.setDrawColor(1);
  switch (e) {
    case 0: u8g2.drawDisc(MK, MY, 11); u8g2.drawDisc(MN, MY, 11); break;
    case 1:
      u8g2.drawDisc(MK, MY, 11); u8g2.drawDisc(MN, MY, 11);
      u8g2.setDrawColor(0);
      u8g2.drawBox(MK - 12, MY, 24, 12); u8g2.drawBox(MN - 12, MY, 24, 12);
      u8g2.setDrawColor(1); break;
    case 2:
      u8g2.drawDisc(MK, MY, 11); u8g2.drawDisc(MN, MY, 11);
      u8g2.setDrawColor(0);
      u8g2.drawBox(MK - 12, MY - 12, 24, 12); u8g2.drawBox(MN - 12, MY - 12, 24, 12);
      u8g2.setDrawColor(1); break;
    case 3:
      u8g2.drawDisc(MK, MY, 9); u8g2.drawDisc(MN, MY, 9);
      u8g2.drawLine(MK - 10, MY - 15, MK + 8, MY - 8);
      u8g2.drawLine(MN - 8, MY - 8, MN + 10, MY - 15); break;
    case 4:
      u8g2.drawBox(MK - 11, MY - 2, 22, 4); u8g2.drawBox(MN - 11, MY - 2, 22, 4); break;
    case 5:
      u8g2.drawDisc(MK, MY, 14); u8g2.drawDisc(MN, MY, 14);
      u8g2.setDrawColor(0);
      u8g2.drawDisc(MK, MY + 3, 5); u8g2.drawDisc(MN, MY + 3, 5);
      u8g2.setDrawColor(1); break;
    case 6:
      u8g2.drawDisc(MK, MY, 14); u8g2.drawDisc(MN, MY, 14);
      u8g2.setDrawColor(0);
      u8g2.drawDisc(MK, MY, 4); u8g2.drawDisc(MN, MY, 4);
      u8g2.setDrawColor(1); break;
    case 7:
      u8g2.drawBox(MK - 11, MY - 1, 22, 3); u8g2.drawBox(MN - 11, MY - 1, 22, 3); break;
    case 8:
      u8g2.drawDisc(MK, MY, 11); u8g2.drawBox(MN - 11, MY - 1, 22, 3); break;
    case 9: gambarHati(MK, MY, 12); gambarHati(MN, MY, 12); break;
    case 10:
      u8g2.drawDisc(MK, MY, 11); u8g2.drawDisc(MN, MY, 11);
      u8g2.setDrawColor(0);
      u8g2.drawDisc(MK + 5, MY, 4); u8g2.drawDisc(MN - 5, MY, 4);
      u8g2.setDrawColor(1); break;
    case 11:
      u8g2.drawDisc(MK, MY, 11); u8g2.drawDisc(MN, MY, 11);
      u8g2.setDrawColor(0);
      u8g2.drawBox(MK - 12, MY - 12, 24, 7); u8g2.drawBox(MN - 12, MY - 12, 24, 7);
      u8g2.setDrawColor(1); break;
  }
}

void gambarMulut(int e) {
  u8g2.setDrawColor(1);
  switch (e) {
    case 0: u8g2.drawBox(MULUT_X - 8, MULUT_Y, 16, 3); break;
    case 1: senyum(); break;
    case 2:
      u8g2.drawCircle(MULUT_X, MULUT_Y + 6, 11);
      u8g2.setDrawColor(0);
      u8g2.drawBox(MULUT_X - 13, MULUT_Y + 6, 26, 12);
      u8g2.setDrawColor(1); break;
    case 3: u8g2.drawBox(MULUT_X - 10, MULUT_Y, 20, 4); break;
    case 4: u8g2.drawBox(MULUT_X - 6, MULUT_Y, 12, 3); break;
    case 5: u8g2.drawDisc(MULUT_X, MULUT_Y + 2, 5); break;
    case 6: u8g2.drawDisc(MULUT_X, MULUT_Y + 2, 9); break;
    case 7: u8g2.drawBox(MULUT_X - 6, MULUT_Y + 2, 12, 2); break;
    case 8: case 9: case 10: senyum(); break;
    case 11: u8g2.drawDisc(MULUT_X, MULUT_Y + 2, 6); break;
  }
}

void gambarWajah() {
  u8g2.clearBuffer();
  if (kedipAktif) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(MK - 11, MY - 1, 22, 3);
    u8g2.drawBox(MN - 11, MY - 1, 22, 3);
  } else {
    gambarMata(ekspresi);
  }
  // BARU v2.0: saat AI bersuara, mulut buka-tutup gantian
  // (mulutBuka di-toggle tiap 160 ms di loop). BARU v2.8.9:
  // mic DIHAPUS — mulut bergerak HANYA saat AI bicara.
  // Kalau AI tidak bicara, mulut DIAM mengikuti bentuk
  // mulut ekspresi aslinya.
  if (mulutBuka) {
    u8g2.setDrawColor(1);
    u8g2.drawDisc(MULUT_X, MULUT_Y + 2, 9);
  } else {
    gambarMulut(ekspresi);
  }
  u8g2.sendBuffer();
}

// v1.1.0 — OLED HANYA wajah + Bluetooth: label "BT" di tengah atas;
// titik di pojok kanan atas nyala bila HP tersambung Bluetooth
// (mati bila menunggu). Label "AI" dihapus — tidak ada lagi mode AI.
void gambarModeOled() {
  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_5x7_tr);
  u8g2.drawStr(58, 8, "BT");
  if (btTerhubung) {
    u8g2.drawDisc(125, 3, 2);
  }
  u8g2.sendBuffer();
}

// ---------- Layar sambutan + status Bluetooth (v1.2.4) ----------
// Semua teks dipusatkan horizontal: x dihitung runtime dari
// getStrWidth. Lebar terukur (U8g2): baris terpanjang layar 1
// "Selamat Datang di UNPAM" 114 px (5x7), layar 2 terpanjang
// "Nama Mahasiswa" 83 px (6x10), layar 3 "ROBOT PINTAR"
// 120 px (10x20), "Bluetooth"/"Terhubung"/"Terputus"
// maksimum 90 px (10x20) — semua muat di OLED 128 px,
// tidak terpotong.
void gambarTeksTengah(int y, const char* s) {
  int x = (128 - u8g2.getStrWidth(s)) / 2;
  if (x < 0) x = 0;
  u8g2.drawStr(x, y, s);
}

// Layar sambutan 1: 5 detik di awal.
void gambarSambutan1() {
  u8g2.clearBuffer();
  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_5x7_tr);
  gambarTeksTengah(19, "Selamat Datang di UNPAM");
  gambarTeksTengah(35, "S2 - Teknik Informatika");
  gambarTeksTengah(51, "Kelas IoT - Semester 3");
  u8g2.sendBuffer();
}

// Layar sambutan 2: 5 detik sesudah layar 1. Lima baris,
// jarak lebih lega sejak "ROBOT PINTAR A2I2" pindah ke
// layar 3 (v1.2.3).
void gambarSambutan2() {
  u8g2.clearBuffer();
  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_6x10_tr);
  gambarTeksTengah(12, "Nama Mahasiswa");
  u8g2.setFont(u8g2_font_8x13_tr);
  gambarTeksTengah(26, "AKH EKA");
  gambarTeksTengah(38, "ARFIAN");
  gambarTeksTengah(50, "IRHAM");
  gambarTeksTengah(62, "IRPA");
  u8g2.sendBuffer();
}

// Layar sambutan 3 (v1.2.3): judul "ROBOT PINTAR A2I2"
// tersendiri, font besar 10x20, 5 detik sebelum wajah.
void gambarSambutan3() {
  u8g2.clearBuffer();
  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_10x20_tr);
  gambarTeksTengah(24, "ROBOT PINTAR");
  gambarTeksTengah(48, "A2I2");
  u8g2.sendBuffer();
}

// Layar "Bluetooth Terhubung": 4 detik saat Bluetooth konek.
void gambarBTTerhubung() {
  u8g2.clearBuffer();
  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_10x20_tr);
  gambarTeksTengah(24, "Bluetooth");
  gambarTeksTengah(48, "Terhubung");
  u8g2.sendBuffer();
}

// Layar "Bluetooth Terputus": 4 detik saat Bluetooth berubah
// dari tersambung menjadi terputus (v1.2.4).
void gambarBTTerputus() {
  u8g2.clearBuffer();
  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_10x20_tr);
  gambarTeksTengah(24, "Bluetooth");
  gambarTeksTengah(48, "Terputus");
  u8g2.sendBuffer();
}

// ---------- Jawaban LED (v1.2.10) ----------
// Layar jawaban langsung 3 detik: mata ekspresi positif
// SENANG (LED ON) / negatif SEDIH (LED OFF) lewat
// gambarMata() yang ada, mulut bergerak (mulutBuka
// di-toggle tiap 160 ms oleh tugas OLED: terbuka =
// cakram, tertutup = mulut ekspresi), dan teks jawaban
// font 5x7 di bagian bawah (baseline 63, di bawah mulut
// yang paling bawah 55, tidak menutupi mulut).
// Lebar jawaban terpanjang "Berhenti ada halangan"
// 21 karakter x 5 px = 105 px, muat 128 px satu baris.
// gambarWajah() verbatim tidak diubah.
void gambarJawab() {
  int e = ekspresiJawaban();
  u8g2.clearBuffer();
  u8g2.setDrawColor(1);
  if (kedipAktif) {
    u8g2.drawBox(MK - 11, MY - 1, 22, 3);
    u8g2.drawBox(MN - 11, MY - 1, 22, 3);
  } else {
    gambarMata(e);
  }
  if (mulutBuka) {
    u8g2.setDrawColor(1);
    u8g2.drawDisc(MULUT_X, MULUT_Y, 7);
  } else {
    gambarMulut(e);
  }
  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_5x7_tr);
  gambarTeksTengah(63, teksJawaban());
  u8g2.sendBuffer();
}

// ---------- LED D2 ----------
// Kedip LED (dipakai perintah SPP: kedip terus / 5x)
bool ledBlinkAktif = false;
bool ledBlinkTerus = false;
int ledBlinkSisa = 0;          // sisa kedipan untuk 5x; -1 = selamanya
bool ledBlinkFase = false;     // fase nyala/mati saat berkedip
unsigned long tBlink = 0;
const unsigned long BLINK_INTERVAL = 400;  // ms tiap fase

// Satu-satunya tempat yang menentukan nyala LED: blink yang
// diperintah menang atas ON/OFF, selain itu ledState. Tidak
// ada perubahan LED otomatis dari status Bluetooth/musik.
bool ledNyalaSaatIni() {
  if (ledBlinkAktif) return ledBlinkFase;
  return ledState;
}

void terapkanLed() {
  static int terakhir = -1;
  int nyala = ledNyalaSaatIni() ? 1 : 0;
  if (nyala != terakhir) {
    digitalWrite(LED_D2, nyala ? HIGH : LOW);
    terakhir = nyala;
  }
}

void updateBlink() {
  if (!ledBlinkAktif) return;
  unsigned long now = millis();
  if (now - tBlink >= BLINK_INTERVAL) {
    tBlink = now;
    ledBlinkFase = !ledBlinkFase;
    // Satu kedipan selesai saat fase kembali mati.
    if (!ledBlinkFase && !ledBlinkTerus && --ledBlinkSisa <= 0) {
      ledBlinkAktif = false;
      ledState = false;   // habis 5x, LED mati (sesuai aturan)
    }
  }
}

void mulaiBlink(bool terus, int jumlah) {
  ledBlinkAktif = true;
  ledBlinkTerus = terus;
  ledBlinkSisa = jumlah;
  ledBlinkFase = true;   // mulai dari nyala
  tBlink = millis();
}

void berhentiBlink() {
  ledBlinkAktif = false;
  ledState = false;      // berhenti blink -> LED mati
}

// ---------- Ekspresi mengikuti LED yang dikontrol ----------
// Kelompok POSITIF saat LED nyala; kelompok NEGATIF saat
// LED mati. Indeks mengikuti namaEkspresi[].
const int ekspresiPositif[] = {0, 1, 5, 6, 8, 9};    // NORMAL SENANG LUCU TERKEJUT KEDIP CINTA
const int ekspresiNegatif[] = {2, 3, 4, 7, 10, 11};  // SEDIH MARAH KESAL TIDUR JULING NGANTUK
const int JUMLAH_EKSPRESI_KELOMPOK = 6;

// Keadaan LED yang dikontrol untuk memilih kelompok
// ekspresi, bukan fase nyala/mati sesaat saat blink:
// nyala bila ledState true (diperintah APK/SPP/BOOT) atau
// BLINK/BLINK5 yang diperintah sedang jalan; selain itu
// mati. Status Bluetooth/musik TIDAK ikut menentukan LED.
bool ledStabilNyala() {
  if (ledBlinkAktif) return true;
  return ledState;
}

bool ekspresiSesuaiLed(int e, bool ledNyala) {
  const int* grup = ledNyala ? ekspresiPositif : ekspresiNegatif;
  for (int i = 0; i < JUMLAH_EKSPRESI_KELOMPOK; i++) {
    if (grup[i] == e) return true;
  }
  return false;
}

int ekspresiAcakSesuaiLed(bool ledNyala) {
  const int* grup = ledNyala ? ekspresiPositif : ekspresiNegatif;
  int baru;
  do {
    baru = grup[random(JUMLAH_EKSPRESI_KELOMPOK)];
  } while (baru == ekspresi);
  return baru;
}

void setEkspresi(int e) {
  if (e < 0) e = 0;
  if (e > 11) e = 11;
  if (e == ekspresi) return;  // v1.0: jangan reset timer bila sama (dipanggil tiap 200 ms di Mode BT)
  ekspresi = e;
  perluGambar = true;
  // Sinkron ekspresi (dari v2.8.13): tiap kali ekspresi ganti
  // (dari mana pun), hitung mundur 10 detik MULAI LAGI dari
  // sekarang. Jadi ganti berikutnya selalu 10 detik penuh
  // sesudah ganti terakhir.
  tGanti = millis();
  intervalGanti = 10000;
  Serial.print("Ekspresi: ");
  Serial.println(namaEkspresi[ekspresi]);
}

// Ganti ekspresi otomatis sesuai kelompok LED. Musik hanya
// memaksa SENANG bila LED nyala; musik + LED mati tetap
// kelompok negatif (aturan LED menang).
void gantiEkspresiSesuaiLed(bool ledNyala) {
  if (sedangMemutar && ledNyala) setEkspresi(1);  // SENANG
  else setEkspresi(ekspresiAcakSesuaiLed(ledNyala));
}

// Kedip mata tetap tiap 3 detik, durasi 150 ms.
void aturKedip() {
  unsigned long now = millis();
  if (!kedipAktif && now >= kedipBerikutnya) {
    kedipAktif = true;
    kedipSelesai = now + 150;
    kedipCount++;
    perluGambar = true;
    kedipBerikutnya = now + 3000;
  }
  if (kedipAktif && (long)(now - kedipSelesai) >= 0) {
    kedipAktif = false;
    perluGambar = true;
  }
}


// ---------- Motor L298N (v1.2.14, stabil v1.2.17, sinkron v1.2.18) ----------
// Semantik sama sketch Motor Bluetooth v1.2: F kedua
// motor maju, B mundur, L/R putar di tempat (satu motor
// maju, satu mundur). Kecepatan PWM LEDC 1000 Hz 8 bit
// di ENA/ENB, awal 200/255; digit slider aplikasi 2-9
// memetakan PWM 100-255 (minimum 100 supaya motor tidak
// stall/tersendat; 0/1 tetap LED OFF/ON). Belok putar
// di tempat 70% kecepatan lurus supaya tidak liar.
//
// Stabilitas (v1.2.17, semua millis, tanpa delay):
// - Ramp PWM bertahap tiap 20 ms menuju target: naik
//   penuh +-300 ms, berhenti turun singkat +-100 ms,
//   tidak melonjak seketika saat mulai/berhenti/ganti
//   kecepatan.
// - Perintah arah ulangan yang sama (tombol ditahan,
//   ulang 200 ms) HANYA me-refresh timer jog; pin IN/PWM
//   tidak ditulis ulang bila tidak berubah (cache tulis),
//   jadi duty PWM tidak glitch tiap 200 ms.
// - Pengaman jog 1,2 detik: hanya perintah arah
//   (F/B/L/R + kata) yang me-refresh timer; jeda
//   Bluetooth sesaat tidak membuat motor berhenti-jalan
//   tersendat. Ketuk/Terminal sekali = jalan 1,2 detik
//   lalu berhenti sendiri diam. "S"/STOP/halangan =
//   berhenti ramp cepat; putus SPP = berhenti seketika.
// - Ganti arah berlawanan (maju<->mundur, kiri<->kanan)
//   saat jalan: ramp turun + jeda berhenti +-100 ms
//   sebelum arah baru (lindungi L298N, kurangi hentakan
//   arus). Ganti arah lain: ramp turun ke pelan dulu
//   baru pin IN diganti, lalu ramp naik lagi.
int kecepatanMotor = 200;        // target slider 100-255
char arahMotor = 'S';            // perintah terakhir F/B/L/R/S
char arahTerap = 'S';            // arah yang sedang diterapkan ke pin IN
char arahBerikut = 'S';          // arah tujuan sesudah jeda ganti arah
int pwmSekarang = 0;             // PWM hasil ramp saat ini 0-255
bool dalamJedaArah = false;      // true = ramp turun/jeda sebelum arahBerikut
unsigned long perintahArahTerakhir = 0;
unsigned long rampTerakhirMs = 0;
unsigned long jedaArahMulaiMs = 0;
const unsigned long JOG_TIMEOUT_MS = 1200;
const unsigned long RAMP_INTERVAL_MS = 20;
const int RAMP_NAIK = 18;        // +18/20ms: 0->255 +-280 ms
const int RAMP_TURUN = 18;       // ganti kecepatan turun +-300 ms
const int RAMP_BERHENTI = 45;    // berhenti/jeda: 200->0 +-90 ms

// Sinkron roda kanan-kiri (v1.2.18). Motor A = roda
// KIRI (OUT1/OUT2), Motor B = roda KANAN (OUT3/OUT4),
// sesuai semantik belok kode ini (L: A mundur + B maju
// = putar kiri; R: A maju + B mundur = putar kanan).
// Gejala v1.2.17: perintah maju -> roda kanan maju
// tetapi roda kiri mundur (robot berputar), artinya
// polaritas motor kiri terbalik (motor terpasang
// cermin / kabel OUT tertukar). BALIK_MOTOR_A=true
// membalik tanda Motor A di terapkanPinMotor() supaya
// F kedua roda maju dan B kedua mundur. JANGAN juga
// menukar kabel OUT motor kiri (terbalik dua kali).
// Bila hasil tes malah kedua roda mundur saat F (atau
// kanan mundur kiri maju), tukar menjadi
// BALIK_MOTOR_A=false dan BALIK_MOTOR_B=true.
const bool BALIK_MOTOR_A = false;  // roda kiri apa adanya (v1.2.19)
const bool BALIK_MOTOR_B = true;   // roda kanan dibalik di program (v1.2.19)
// Trim kecepatan per motor (persen) supaya jalan lurus
// sinkron. Bila robot belok sendiri ke KIRI saat maju,
// roda kanan terlalu cepat: turunkan TRIM_MOTOR_B
// (mis. 95) atau naikkan TRIM_MOTOR_A sedikit; belok
// sendiri ke KANAN sebaliknya. PWM dibatasi 0-255.
const int TRIM_MOTOR_A = 92;   // roda kiri, persen (v1.2.21: dikurangi, maju belok kanan)
const int TRIM_MOTOR_B = 100;  // roda kanan, persen

bool arahBerlawanan(char a, char b) {
  return (a == 'F' && b == 'B') || (a == 'B' && b == 'F') ||
         (a == 'L' && b == 'R') || (a == 'R' && b == 'L');
}
// PWM target menurut arah terapan + kecepatan slider.
int pwmTargetUntuk(char arah) {
  if (arah == 'L' || arah == 'R') return kecepatanMotor * 70 / 100;
  if (arah == 'F' || arah == 'B') return kecepatanMotor;
  return 0;
}
// Tulis pin IN + PWM HANYA bila berubah (anti glitch
// tulis ulang tiap pengulangan perintah 200 ms).
void terapkanPinMotor() {
  int signA = 0, signB = 0;
  // v1.2.20: hasil tes 18 Des 2026 maju/mundur tertukar
  // (belok sudah benar), jadi tanda F/B dibalik di sini;
  // L/R tidak diubah supaya belok tetap benar.
  if (arahTerap == 'F')      { signA = -1; signB = -1; }
  else if (arahTerap == 'B') { signA = 1;  signB = 1; }
  else if (arahTerap == 'L') { signA = -1; signB = 1; }   // putar kiri
  else if (arahTerap == 'R') { signA = 1;  signB = -1; }  // putar kanan
  // Balik polaritas motor yang ditandai (v1.2.18):
  // tanda listrik dibalik, arah roda yang dimaksud
  // (maju/mundur per roda) tidak berubah.
  if (BALIK_MOTOR_A) signA = -signA;
  if (BALIK_MOTOR_B) signB = -signB;
  static int signATerakhir = 99, signBTerakhir = 99;
  static int pwmATerakhir = -1, pwmBTerakhir = -1;
  if (signA != signATerakhir) {
    digitalWrite(PIN_IN1, signA == 1 ? HIGH : LOW);
    digitalWrite(PIN_IN2, signA == -1 ? HIGH : LOW);
    signATerakhir = signA;
  }
  if (signB != signBTerakhir) {
    digitalWrite(PIN_IN3, signB == 1 ? HIGH : LOW);
    digitalWrite(PIN_IN4, signB == -1 ? HIGH : LOW);
    signBTerakhir = signB;
  }
  // PWM per motor dengan trim (v1.2.18), cache per PWM
  // tetap anti-glitch: hanya menulis bila berubah.
  int pwmA = constrain(pwmSekarang * TRIM_MOTOR_A / 100, 0, 255);
  int pwmB = constrain(pwmSekarang * TRIM_MOTOR_B / 100, 0, 255);
  if (pwmA != pwmATerakhir) {
    ledcWrite(PIN_ENA, pwmA);
    pwmATerakhir = pwmA;
  }
  if (pwmB != pwmBTerakhir) {
    ledcWrite(PIN_ENB, pwmB);
    pwmBTerakhir = pwmB;
  }
}
// Perintah arah: ulangan yang sama hanya refresh jog.
void gerakkanMotor(char arah) {
  perintahArahTerakhir = millis();
  if (arah == arahMotor) return;  // ulangan: jangan tulis ulang pin/PWM
  arahMotor = arah;
  if (arahTerap == 'S' || pwmSekarang <= 10) {
    arahTerap = arah;             // dari diam: ramp naik dari pelan
    dalamJedaArah = false;
  } else if (arah != arahTerap) {
    arahBerikut = arah;           // ramp turun + jeda dulu di jagaMotor()
    dalamJedaArah = true;
    jedaArahMulaiMs = millis();
  }
}
// Berhenti: ramp turun singkat +-100 ms (S/STOP/jog/
// halangan). seketika=true hanya putus SPP/boot.
void hentikanMotor(bool seketika = false) {
  arahMotor = 'S';
  arahBerikut = 'S';
  dalamJedaArah = false;
  if (seketika) {
    pwmSekarang = 0;
    arahTerap = 'S';
    terapkanPinMotor();
  }
  // Selain itu jagaMotor() meramp pwmSekarang ke 0.
}
void mulaiMotor() {
  pinMode(PIN_IN1, OUTPUT); pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_IN3, OUTPUT); pinMode(PIN_IN4, OUTPUT);
  ledcAttach(PIN_ENA, 1000, 8);  // PWM kecepatan, core 3.x
  ledcAttach(PIN_ENB, 1000, 8);
  hentikanMotor(true);           // boot: motor berhenti
}
// Dipanggil tiap loop(): jog + putus SPP + ramp PWM.
void jagaMotor() {
  unsigned long now = millis();
  if (arahMotor != 'S' &&
      now - perintahArahTerakhir > JOG_TIMEOUT_MS) {
    hentikanMotor();  // diam, tanpa suara/mulut
    Serial.println("Motor: jog 1,2 dtk habis, berhenti (pengaman)");
  }
  static bool sppDulu = false;
  bool sppKini = SerialBT.hasClient();
  if (sppDulu && !sppKini && arahMotor != 'S') {
    hentikanMotor(true);  // putus SPP: seketika, diam
    Serial.println("Motor: Bluetooth SPP putus, berhenti (pengaman)");
  }
  sppDulu = sppKini;

  // Ramp PWM bertahap tiap 20 ms (millis, non-blocking).
  if (now - rampTerakhirMs < RAMP_INTERVAL_MS) return;
  rampTerakhirMs = now;
  if (dalamJedaArah) {
    // Ramp turun cepat sebelum ganti arah.
    pwmSekarang -= RAMP_BERHENTI;
    if (pwmSekarang < 0) pwmSekarang = 0;
    bool lawan = arahBerlawanan(arahTerap, arahBerikut);
    int ambang = lawan ? 0 : 40;  // lawan: berhenti penuh + jeda
    if (pwmSekarang <= ambang &&
        (!lawan || now - jedaArahMulaiMs >= 100)) {
      arahTerap = arahBerikut;
      dalamJedaArah = false;
      if (arahTerap == 'S') pwmSekarang = 0;
    }
  } else {
    int target = (arahMotor == 'S') ? 0 : pwmTargetUntuk(arahTerap);
    if (pwmSekarang < target) {
      pwmSekarang += RAMP_NAIK;
      if (pwmSekarang > target) pwmSekarang = target;
    } else if (pwmSekarang > target) {
      pwmSekarang -= (target == 0 ? RAMP_BERHENTI : RAMP_TURUN);
      if (pwmSekarang < target) pwmSekarang = target;
    }
    if (pwmSekarang == 0 && arahMotor == 'S') arahTerap = 'S';
  }
  terapkanPinMotor();  // cache: hanya menulis bila berubah
}

// ---------- Buzzer + HY-SRF05 (v1.2.14) ----------
// Sensor menghadap depan mobil. Ukur NON-BLOCKING:
// TRIG pulsa 10 us tiap INTERVAL_UKUR_MS, lebar pulsa
// ECHO ditangkap interrupt (bukan pulseIn), jadi
// Bluetooth/OLED/motor tidak terganggu. Halangan
// < JARAK_HALANGAN_CM: buzzer menyala terus; bebas
// > JARAK_BEBAS_CM (atau tidak ada gema): buzzer mati;
// di antara keduanya keadaan buzzer tetap (histeresis,
// tidak kedip di batas). Jarak dikirim ke APK saja
// (field dist, tampil di OLED APK; OLED fisik tanpa
// baris jarak sejak v1.2.16). Halangan masuk <20 cm
// (tepi masuk saja, sekali per kejadian): buzzer ON,
// motor berhenti, jawaban halangan scr=8 (mulut OLED
// fisik + suara/mulut virtual APK v1.41).
volatile unsigned long echoMulaiUs = 0;
volatile unsigned long echoLebarUs = 0;
volatile bool echoBaru = false;
bool buzzerNyala = false;
bool halanganAktif = false;  // true selama kejadian halangan <20 cm belum bebas >25 cm
int hitungHalangan = 0;      // bacaan median <20 cm berurutan (debounce: picu pada 2)
float bufJarak[3] = {-1, -1, -1};  // 3 bacaan valid terakhir untuk median
int jumlahBufJarak = 0;
int indeksBufJarak = 0;
float jarakTerakhirCm = -1;  // -1 = belum ada gema valid
unsigned long ukurTerakhirMs = 0;
unsigned long trigTerakhirMs = 0;
bool menungguEcho = false;

void IRAM_ATTR isrEcho() {
  if (digitalRead(PIN_HYSRF05_ECHO) == HIGH) {
    echoMulaiUs = micros();
  } else if (echoMulaiUs != 0) {
    echoLebarUs = micros() - echoMulaiUs;
    echoMulaiUs = 0;
    echoBaru = true;
  }
}
void terapkanBuzzer(bool nyala) {
  if (nyala == buzzerNyala) return;
  buzzerNyala = nyala;
  digitalWrite(PIN_BUZZER, nyala ? HIGH : LOW);
  Serial.print("Buzzer ");
  Serial.println(nyala ? "NYALA (halangan dekat)" : "mati (bebas)");
}
void mulaiSensor() {
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);  // boot: buzzer mati
  pinMode(PIN_HYSRF05_TRIG, OUTPUT);
  digitalWrite(PIN_HYSRF05_TRIG, LOW);
  pinMode(PIN_HYSRF05_ECHO, INPUT);
  attachInterrupt(digitalPinToInterrupt(PIN_HYSRF05_ECHO),
                  isrEcho, CHANGE);
}
void jagaSensor() {
  unsigned long now = millis();
  // Hasil ukur baru dari interrupt.
  if (echoBaru) {
    echoBaru = false;
    menungguEcho = false;
    float jarakMentahCm = echoLebarUs / 58.0;  // us -> cm
    // Bacaan tidak masuk akal (ECHO melayang/noise/sensor
    // tidak terpasang) diabaikan: tidak memicu halangan
    // acak yang menghentikan motor.
    if (jarakMentahCm >= 1.0 && jarakMentahCm <= 450.0) {
      // Median 3 bacaan valid terakhir: satu bacaan liar
      // tidak langsung dianggap halangan/bebas.
      bufJarak[indeksBufJarak] = jarakMentahCm;
      indeksBufJarak = (indeksBufJarak + 1) % 3;
      if (jumlahBufJarak < 3) jumlahBufJarak++;
      if (jumlahBufJarak == 3) {
        float a = bufJarak[0], b = bufJarak[1], c = bufJarak[2];
        jarakTerakhirCm = a + b + c - min(a, min(b, c)) - max(a, max(b, c));
      } else {
        jarakTerakhirCm = jarakMentahCm;
      }
      if (jarakTerakhirCm < JARAK_HALANGAN_CM) {
        // Debounce: picu hanya sesudah 2 bacaan median
        // <20 cm berurutan (+-200 ms), bukan sekali lewat.
        if (hitungHalangan < 2) hitungHalangan++;
        if (hitungHalangan >= 2) {
          terapkanBuzzer(true);  // bunyi terus selama halangan
          if (!halanganAktif) {
            // Tepi masuk saja: sekali per kejadian. Selama
            // tetap <20 cm tidak mengulang jawaban/suara.
            halanganAktif = true;
            hentikanMotor();         // keselamatan: motor berhenti
            mulaiJawabanHalangan();  // mulut fisik + scr=8 suara APK
            Serial.println("Halangan <20 cm: buzzer + motor berhenti + jawab Berhenti ada halangan");
          }
        }
      } else if (jarakTerakhirCm > JARAK_BEBAS_CM) {
        hitungHalangan = 0;
        halanganAktif = false;  // bebas: halangan berikutnya memicu lagi
        terapkanBuzzer(false);
      } else {
        hitungHalangan = 0;  // 20-25 cm: histeresis, keadaan tetap
      }
    }
  }
  // Tidak ada gema 40 ms sesudah TRIG = bebas/sensor
  // tidak menjawab: buzzer mati (aman, tidak bunyi terus).
  if (menungguEcho && now - trigTerakhirMs > 40) {
    menungguEcho = false;
    jarakTerakhirCm = -1;
    hitungHalangan = 0;
    jumlahBufJarak = 0;  // median mulai lagi dari bacaan berikutnya
    halanganAktif = false;  // tanpa gema = bebas
    terapkanBuzzer(false);
  }
  // Picu ukur berikutnya (pulsa TRIG 10 us saja).
  if (now - ukurTerakhirMs >= INTERVAL_UKUR_MS) {
    ukurTerakhirMs = now;
    trigTerakhirMs = now;
    menungguEcho = true;
    digitalWrite(PIN_HYSRF05_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_HYSRF05_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_HYSRF05_TRIG, LOW);
  }
}

// Jarak bulat cm untuk protokol dist ke APK (tampil di
// OLED APK saja) dan STATUS: -1 = tanpa gema.
int jarakCmBulat() {
  if (jarakTerakhirCm < 0) return -1;
  return (int)(jarakTerakhirCm + 0.5);
}

// ---------- Perintah Bluetooth SPP ----------
// Dibaca per baris dari SerialBT (aplikasi terminal Bluetooth di HP).
// Balasan dikirim ke HP (SerialBT) dan dicetak juga ke Serial Monitor.
void balasSPP(const String& s) {
  SerialBT.println(s);
  Serial.println("SPP> " + s);
}

void prosesPerintahSPP(String cmd) {
  cmd.trim();
  if (cmd.length() == 0) return;

  // Kompatibilitas APK v1.35: baris lama untuk frasa
  // pertanyaan diterima dan diabaikan diam-diam. Tidak
  // dibalas, tidak ditampilkan, dan tidak mengubah LED;
  // perintah LED berikutnya langsung memicu jawaban.
  if (cmd.length() >= 5 &&
      cmd.substring(0, 5).equalsIgnoreCase("TANYA") &&
      (cmd.length() == 5 || cmd[5] == ' ')) {
    return;
  }

  Serial.print("SPP< ");
  Serial.println(cmd);
  cmd.toUpperCase();

  if (cmd == "HELP") {
    SerialBT.println("Perintah Robot AI v1.2.18 (Bluetooth saja):");
    SerialBT.println("LED ON / LED OFF / LED T (toggle)");
    SerialBT.println("1 = LED nyala / 0 = LED mati (panel LED aplikasi)");
    SerialBT.println("LED ON/OFF: OLED langsung jawab, mulut bergerak");
    SerialBT.println("BLINK (terus) / BLINK5 (5x): mulut jawab Lampu berkedip");
    SerialBT.println("BLINK STOP / BLINK OFF: kedip mati, mulut jawab");
    SerialBT.println("F/MAJU B/MUNDUR R/KANAN L/KIRI (motor L298N + mulut jawab)");
    SerialBT.println("STOP/BERHENTI: motor berhenti + jawab Berhenti");
    SerialBT.println("S (lepas tombol): motor berhenti diam");
    SerialBT.println("Digit 2-9: kecepatan motor (0/1 tetap LED OFF/ON)");
    SerialBT.println("Motor jog 1,2 dtk: tahan tombol supaya terus jalan");
    SerialBT.println("Motor stabil: ramp PWM, belok 70%, jeda balik arah");
    SerialBT.println("Roda sinkron: BALIK_MOTOR_A/B + TRIM_MOTOR_A/B di sketch");
    SerialBT.println("Sensor depan: halangan <20cm buzzer+mulut+suara Berhenti ada halangan, motor berhenti");
    SerialBT.println("Bebas >25cm buzzer mati; jarak tampil di aplikasi saja (dist)");
    SerialBT.println("E0..E11 (ekspresi) / EKSPRESI n");
    SerialBT.println("AUTO ON / AUTO OFF (ganti ekspresi otomatis)");
    SerialBT.println("STATUS / HELP");
    Serial.println("SPP> (HELP dikirim)");
    return;
  }
  if (cmd == "STATUS") {
    SerialBT.print("BT: ");
    SerialBT.print(btTerhubung ? "tersambung" : "menunggu HP");
    SerialBT.print(" | Musik: ");
    SerialBT.println(sedangMemutar ? "memutar" : "berhenti");
    SerialBT.print("Vol BT: ");
    SerialBT.println(volumeBT);
    SerialBT.print("LED: ");
    SerialBT.print(ledNyalaSaatIni() ? "NYALA" : "mati");
    SerialBT.print(" (dikontrol APK/perintah)");
    SerialBT.print(" | Motor: ");
    SerialBT.print(arahMotor);
    SerialBT.print(" kecepatan ");
    SerialBT.print(kecepatanMotor);
    SerialBT.print(" balikA/B ");
    SerialBT.print(BALIK_MOTOR_A ? 1 : 0);
    SerialBT.print("/");
    SerialBT.print(BALIK_MOTOR_B ? 1 : 0);
    SerialBT.print(" trimA/B ");
    SerialBT.print(TRIM_MOTOR_A);
    SerialBT.print("/");
    SerialBT.print(TRIM_MOTOR_B);
    SerialBT.print(" | Jarak: ");
    int distStatus = jarakCmBulat();
    if (distStatus < 0) SerialBT.print("--");
    else SerialBT.print(distStatus);
    SerialBT.print(" cm buzzer ");
    SerialBT.print(buzzerNyala ? "NYALA" : "mati");
    SerialBT.print(" | Ekspresi: ");
    SerialBT.print(namaEkspresi[ekspresi]);
    SerialBT.print(" | Heap bebas: ");
    SerialBT.println(ESP.getFreeHeap());
    Serial.println("SPP> (STATUS dikirim)");
    return;
  }
  if (cmd == "LED ON") {
    ledBlinkAktif = false; ledState = true;
    mulaiJawabanLed(true);
    balasSPP("LED ON"); return;
  }
  if (cmd == "LED OFF") {
    ledBlinkAktif = false; ledState = false;
    mulaiJawabanLed(false);
    balasSPP("LED OFF"); return;
  }
  // Panel LED aplikasi ArduinoBluetoothUNPAM v1.23: tombol power
  // kirim "1" (nyala) / "0" (mati). Sama seperti "LED ON"/"LED OFF".
  if (cmd == "1") {
    ledBlinkAktif = false; ledState = true;
    mulaiJawabanLed(true);
    balasSPP("LED ON"); return;
  }
  if (cmd == "0") {
    ledBlinkAktif = false; ledState = false;
    mulaiJawabanLed(false);
    balasSPP("LED OFF"); return;
  }
  if (cmd == "LED T" || cmd == "LED TOGGLE") {
    ledBlinkAktif = false; ledState = !ledState;
    mulaiJawabanLed(ledState);
    balasSPP(ledState ? "LED ON" : "LED OFF"); return;
  }
  // Motor aplikasi (tombol Controller atas/bawah/kiri/
  // kanan kirim F/B/L/R, ditahan mengulang tiap 200 ms,
  // dilepas kirim S; tombol Stop kirim STOP lalu S;
  // Terminal/Voice juga kata). Sejak v1.2.14 perintah
  // arah menggerakkan L298N (jog 1,2 dtk) + jawaban
  // mulut/teks; LED tetap. Tanpa balasan SPP supaya
  // Terminal tidak banjir; scr=7 jawaban baru jadi umpan
  // balik suara+mulut virtual. Relay "R:1" dan buzzer
  // "B:1" aplikasi beda string persis, tidak bentrok.
  if (cmd == "F" || cmd == "MAJU") { gerakkanMotor('F'); mulaiJawabanMotor(JAWAB_MAJU); return; }
  if (cmd == "B" || cmd == "MUNDUR") { gerakkanMotor('B'); mulaiJawabanMotor(JAWAB_MUNDUR); return; }
  if (cmd == "R" || cmd == "KANAN" || cmd == "BELOK KANAN") { gerakkanMotor('R'); mulaiJawabanMotor(JAWAB_KANAN); return; }
  if (cmd == "L" || cmd == "KIRI" || cmd == "BELOK KIRI") { gerakkanMotor('L'); mulaiJawabanMotor(JAWAB_KIRI); return; }
  // Kecepatan motor digit 2-9 dari slider aplikasi
  // (digit 0/1 di atas tetap LED OFF/ON). Berlaku
  // langsung ke arah yang sedang jalan; tidak
  // me-refresh timer jog, tanpa jawaban mulut/suara.
  if (cmd.length() == 1 && cmd[0] >= '2' && cmd[0] <= '9') {
    kecepatanMotor = map(cmd[0] - '0', 2, 9, 100, 255);  // min 100 anti-stall
    // Ramp jagaMotor() menuju target baru, tanpa lonjakan.
    balasSPP("Kecepatan motor: " + String(kecepatanMotor) + " / 255");
    return;
  }
  // "S" = lepas tombol arah: motor berhenti DIAM
  // (v1.2.12). Tidak ada jawaban "Berhenti", tidak ada
  // scr=7 pemicu suara, jawaban arah yang tampil tidak
  // dipotong, dan "S" sesudah STOP eksplisit tidak
  // membatalkan jawaban "Berhenti". LED/ekspresi normal
  // tidak berubah.
  if (cmd == "S") { hentikanMotor(); return; }
  // Berhenti EKSPLISIT: motor berhenti + jawab "Berhenti".
  if (cmd == "BERHENTI" || cmd == "STOP") { hentikanMotor(); mulaiJawabanMotor(JAWAB_BERHENTI); return; }
  if (cmd == "LED AUTO") {
    // Mode otomatis sudah dihapus: jangan ubah LED sama sekali.
    balasSPP("LED manual: dikontrol APK/perintah (mode otomatis dihapus)"); return;
  }
  // Blink (v1.2.13): perintah berkedip menjawab mulut
  // bergerak + scr=7 bareng suara APK v1.41, sama seperti
  // LED/motor. Kedip LED tetap berjalan sesudah layar
  // jawaban selesai sampai dihentikan (BLINK5 berhenti
  // sendiri sesudah 5x). cmd sudah di-uppercase di atas,
  // jadi tidak peka huruf besar/kecil.
  if (cmd == "BLINK") {
    mulaiBlink(true, -1);
    mulaiJawabanBlink(false);
    balasSPP("BLINK terus"); return;
  }
  if (cmd == "BLINK5") {
    mulaiBlink(false, 5);
    mulaiJawabanBlink(false);
    balasSPP("BLINK 5x"); return;
  }
  // BLINK STOP/BLINK OFF benar-benar menghentikan kedip:
  // mode blink mati + LED D2 mati (berhentiBlink), tidak
  // ada tugas yang menyalakan lagi; ekspresi sesudahnya
  // mengikuti LED mati (negatif). Mulut ikut bergerak
  // menjawab "Lampu berkedip mati" + scr=7.
  if (cmd == "BLINK STOP" || cmd == "BLINK OFF" ||
      cmd == "BLINKSTOP" || cmd == "BLINKOFF" ||
      cmd == "STOP BLINK") {
    berhentiBlink();
    mulaiJawabanBlink(true);
    balasSPP("BLINK stop, LED OFF"); return;
  }
  if (cmd == "AUTO ON") {
    autoMode = true;
    bool ledNyala = ledStabilNyala();
    // Kembali ke aturan LED: koreksi segera bila ekspresi
    // manual tidak sesuai kelompok (atau musik + LED nyala
    // belum SENANG), lalu siklus 10 detik mulai dari sini.
    if ((sedangMemutar && ledNyala && ekspresi != 1) ||
        !ekspresiSesuaiLed(ekspresi, ledNyala)) {
      gantiEkspresiSesuaiLed(ledNyala);
    }
    ledStabilSebelumnya = ledNyala;
    tGanti = millis();
    balasSPP("AUTO ON"); return;
  }
  if (cmd == "AUTO OFF") {
    autoMode = false;
    balasSPP("AUTO OFF"); return;
  }
  // E0..E11
  if (cmd.length() >= 2 && cmd[0] == 'E') {
    bool angka = true;
    for (int i = 1; i < (int)cmd.length(); i++) if (!isDigit(cmd[i])) angka = false;
    if (angka) {
      int e = cmd.substring(1).toInt();
      if (e >= 0 && e < JUMLAH_EKSPRESI) {
        autoMode = false; setEkspresi(e);
        balasSPP(String("Ekspresi: ") + namaEkspresi[e]); return;
      }
    }
  }
  // EKSPRESI n
  if (cmd.startsWith("EKSPRESI")) {
    int e = cmd.substring(8).toInt();
    if (e >= 0 && e < JUMLAH_EKSPRESI) {
      autoMode = false; setEkspresi(e);
      balasSPP(String("Ekspresi: ") + namaEkspresi[e]); return;
    }
  }
  balasSPP("Perintah tidak dikenal, ketik HELP");
}

// Baca baris perintah dari SerialBT (bila ada), proses tiap baris.
void bacaPerintahSPP() {
  static String baris = "";
  while (SerialBT.available()) {
    char c = (char)SerialBT.read();
    if (c == '\n' || c == '\r') {
      if (baris.length() > 0) { prosesPerintahSPP(baris); baris = ""; }
    } else {
      baris += c;
      if (baris.length() > 60) baris = "";  // pengaman: buang baris kepanjangan
    }
  }
}

// ---------- Status OLED ke APK (v1.2.5, OLED virtual) ----------
// Baris status ke aplikasi lewat SPP (tanpa internet), supaya
// menu OLED di aplikasi mengikuti OLED asli. Format (WAJIB sama
// dengan APK v1.41), diakhiri \n:
//   OLED scr=<0-5,7,8> expr=<0-11> blink=<0|1> led=<0|1> music=<0|1> dist=<cm|-1>
// scr: 0=sambutan1 UNPAM, 1=sambutan2 Nama Mahasiswa,
// 2=sambutan3 ROBOT PINTAR A2I2, 3=wajah, 4=Bluetooth
// Terhubung, 5=Bluetooth Terputus, 7=layar jawaban
// langsung LED/motor/blink (mulut bergerak; scr=6 tidak
// lagi dipakai), 8=layar jawaban halangan sensor
// (TERKEJUT + mulut bergerak + "Berhenti ada halangan").
// expr: ekspresi wajah saat ini (saat jawaban: LED
// ON/motor gerak/berkedip=1 SENANG, LED OFF=2 SEDIH,
// berhenti/berkedip mati=0 NORMAL, halangan=6 TERKEJUT).
// blink: 1=mata tertutup (sedang kedip). led: LED D2
// nyala=1 (saat jawaban LED/blink: hasil perintah
// pemicu, stabil tidak ikut fase kedip; saat jawaban
// motor/halangan: LED apa adanya). scr=7/8 berubah
// seketika saat jawaban BARU LED/motor/blink/halangan
// di luar sambutan, menjadi pemicu suara + mulut
// virtual APK v1.41 (scr=8 khusus halangan). Pengulangan arah yang sama
// saat ditahan dan "S" lepas tombol tidak menaikkan
// urutanJawaban, jadi tidak ada pemicu scr=7 berulang
// (heartbeat 1 detik tetap jalan seperti protokol).
// music: musik A2DP
// sedang diputar=1. dist: jarak HY-SRF05 cm (tampil di
// OLED APK saja, tidak di OLED fisik)
// bulat, -1 = tanpa gema; perubahan dist saja memicu
// kirim maks 4x/detik (throttle 250 ms), sedangkan
// perubahan inti termasuk pemicu scr=7 tetap seketika
// dan tidak tertunda throttle jarak.
// Dikirim saat salah satu berubah + heartbeat tiap 1 detik,
// HANYA saat klien SPP (aplikasi) tersambung.
// Keamanan antar-task: fungsi ini HANYA dipanggil dari loop()
// (core 1), konteks yang sama dengan bacaPerintahSPP() dan
// balasan SPP lain — jadi pengiriman SPP tidak bentrok dengan
// tugas OLED. Status yang ditulis tugas OLED (layar, core 0)
// dibaca dari variabel volatile yang sudah ada; ekspresi dan
// kedip juga volatile. ledNyalaSaatIni() hanya dipanggil di
// sini/loop(), sama seperti terapkanLed(). Tampilan OLED asli
// tidak diubah sama sekali — ini hanya pengiriman status.
int scrProtokol(int layarSekarang) {
  switch (layarSekarang) {
    case LAYAR_SAMBUTAN_1: return 0;
    case LAYAR_SAMBUTAN_2: return 1;
    case LAYAR_SAMBUTAN_3: return 2;
    case LAYAR_WAJAH: return 3;
    case LAYAR_BT_TERHUBUNG: return 4;
    case LAYAR_BT_TERPUTUS: return 5;
    case LAYAR_JAWAB:
      return (jawabanJenis == JAWAB_HALANGAN) ? 8 : 7;  // 8=halangan, 7=perintah
    default: return 3;
  }
}

void kirimStatusOled() {
  static int scrTerakhir = -1;
  static int exprTerakhir = -1;
  static int blinkTerakhir = -1;
  static int ledTerakhir = -1;
  static int musicTerakhir = -1;
  static int distTerakhir = -999;
  static unsigned long urutanJawabanTerakhir = 0;
  static unsigned long kirimTerakhir = 0;
  static bool sppTerhubungSebelumnya = false;

  bool sppTerhubung = SerialBT.hasClient();
  if (!sppTerhubung) {
    sppTerhubungSebelumnya = false;
    return;
  }

  int scr = scrProtokol(layar);
  int expr = ekspresi;
  if (layar == LAYAR_JAWAB) expr = ekspresiJawaban();  // LED SENANG/SEDIH, gerak/berkedip SENANG, berhenti NORMAL, halangan TERKEJUT
  if (expr < 0) expr = 0;
  if (expr > 11) expr = 11;
  int blink = kedipAktif ? 1 : 0;
  int led = (layar == LAYAR_JAWAB &&
             (jawabanJenis == JAWAB_LED || jawabanJenis == JAWAB_BLINK ||
              jawabanJenis == JAWAB_BLINK_MATI))
              ? (jawabanLedOn ? 1 : 0)
              : (ledNyalaSaatIni() ? 1 : 0);  // jawaban motor: LED apa adanya
  int music = sedangMemutar ? 1 : 0;
  int dist = jarakCmBulat();

  unsigned long now = millis();
  // Perintah LED/motor terbaru juga memaksa status terkirim lagi
  // seketika, termasuk bila layar sudah scr=7, supaya APK
  // menerima pemicu jawaban baru tanpa menunggu heartbeat.
  bool berubah = (scr != scrTerakhir || expr != exprTerakhir ||
                  blink != blinkTerakhir || led != ledTerakhir ||
                  music != musicTerakhir ||
                  urutanJawaban != urutanJawabanTerakhir);
  // Perubahan jarak saja: kirim maks 4x/detik. Perubahan
  // inti (termasuk scr=7) di atas tidak ikut tertunda.
  bool distBerubahBoleh = (dist != distTerakhir &&
                           now - kirimTerakhir >= 250);
  // Klien SPP baru tersambung: kirim segera supaya OLED
  // virtual langsung sinkron, tidak menunggu heartbeat.
  bool klienBaru = !sppTerhubungSebelumnya;
  sppTerhubungSebelumnya = true;
  if (!berubah && !distBerubahBoleh && !klienBaru && now - kirimTerakhir < 1000) return;

  char baris[80];
  snprintf(baris, sizeof(baris),
           "OLED scr=%d expr=%d blink=%d led=%d music=%d dist=%d",
           scr, expr, blink, led, music, dist);
  SerialBT.print(baris);
  SerialBT.print("\n");  // baris diakhiri \n persis (protokol APK)
  scrTerakhir = scr;
  exprTerakhir = expr;
  blinkTerakhir = blink;
  ledTerakhir = led;
  musicTerakhir = music;
  distTerakhir = dist;
  urutanJawabanTerakhir = urutanJawaban;
  kirimTerakhir = now;
}

// ---------- Tombol BOOT: tekan singkat = toggle LED D2 ----------
// (Dulu: Berhenti Bicara. Tidak ada lagi bicara di v1.2.0.)
// Debounce 50 ms; tahan lama tidak mengulang. Toggle manual saja.
void cekTombolBoot() {
  static bool tekanSebelumnya = false;
  static unsigned long tekanMulai = 0;
  bool tekan = (digitalRead(PIN_BOOT) == LOW);
  if (tekan && !tekanSebelumnya) {
    tekanMulai = millis();
  } else if (!tekan && tekanSebelumnya) {
    if (millis() - tekanMulai >= 50) {
      ledBlinkAktif = false;
      ledState = !ledState;
      mulaiJawabanLed(ledState);  // BOOT: langsung layar jawaban
      terapkanLed();
      Serial.print("BOOT ditekan: LED D2 ");
      Serial.println(ledState ? "ON" : "OFF");
    }
  }
  tekanSebelumnya = tekan;
}

// ---------- Tugas OLED (core 0) ----------
// Gambar OLED digerakkan tugas FreeRTOS sendiri di core 0
// (cek tiap 20 ms), jalan terus walau loop() sibuk. loop()
// hanya mengubah keadaan dan menandai perluGambar.
// v1.2.4: state machine layar — sambutan 1 (5 detik) ->
// sambutan 2 (5 detik) -> sambutan 3 "ROBOT PINTAR A2I2"
// (5 detik) -> wajah; layar "Bluetooth Terhubung" atau
// "Bluetooth Terputus" (4 detik) tampil saat status berubah,
// tanpa memotong sambutan. Bila status berubah berurutan
// cepat, layar status TERAKHIR yang menang dan timernya
// dihitung dari kejadian terakhir yang diproses.
// v1.2.10: jawaban LED langsung — perintah LED masuk
// layar jawaban wajah + mulut bergerak tiap 160 ms selama
// 3 detik, tanpa layar pertanyaan. Perintah LED terbaru
// menang (jawaban dimulai lagi, termasuk memotong layar
// status/wajah/jawaban sebelumnya), tetapi tidak memotong
// sambutan (antre sesudahnya). Status Bluetooth yang
// berubah saat jawaban antre dan tampil sesudah jawaban
// selesai. Bluetooth sendiri dimulai segera di setup(),
// tidak menunggu sambutan selesai.
void tugasOled(void* pv) {
  (void)pv;
  unsigned long urutanStatusTerakhir = 0;
  unsigned long urutanJawabanTerakhir = 0;
  unsigned long urutanPerpanjangTerakhir = 0;
  unsigned long mulutToggleTerakhir = 0;
  for (;;) {
    unsigned long now = millis();

    // v1.2.12: pengulangan arah yang sama saat tombol
    // ditahan memperpanjang jawaban/mulut yang sedang
    // tampil (timer 3 detik diulang), tanpa jawaban baru
    // dan tanpa pemicu suara. Di luar layar jawaban
    // (mis. antre sambutan) tidak ada yang diperpanjang.
    unsigned long urutanPerpanjangSekarang = urutanPerpanjangJawaban;
    if (urutanPerpanjangSekarang != urutanPerpanjangTerakhir) {
      urutanPerpanjangTerakhir = urutanPerpanjangSekarang;
      if (layar == LAYAR_JAWAB) layarMulai = now;
    }

    if (layar > LAYAR_SAMBUTAN_3) {
      // Perintah LED eksplisit terbaru: langsung layar
      // jawaban dan mulut mulai bergerak (perintah terbaru
      // menang). Perubahan scr ke 7 menjadi pemicu suara
      // dan mulut virtual APK pada titik yang sama.
      unsigned long urutanJawabanSekarang = urutanJawaban;
      if (urutanJawabanSekarang != urutanJawabanTerakhir) {
        urutanJawabanTerakhir = urutanJawabanSekarang;
        jawabanAntre = false;
        layar = LAYAR_JAWAB;
        layarMulai = now;
        mulutBuka = true;
        mulutToggleTerakhir = now;
        perluGambar = true;
      } else if (layar != LAYAR_JAWAB) {
        // Di luar sambutan dan jawaban, kejadian status
        // Bluetooth terbaru langsung mengganti layar
        // (termasuk dari layar status lawannya) dan mengulang
        // timer 4 detik. Saat jawaban status antre dulu.
        unsigned long urutan = urutanLayarStatusBT;
        if (urutan != urutanStatusTerakhir) {
          int status = mintaLayarStatusBT;
          urutanStatusTerakhir = urutan;
          layar = status ? LAYAR_BT_TERHUBUNG : LAYAR_BT_TERPUTUS;
          layarMulai = now;
          perluGambar = true;
        }
      }
    }

    switch (layar) {
      case LAYAR_SAMBUTAN_1:
        if (perluGambar) { perluGambar = false; gambarSambutan1(); }
        if (now - layarMulai >= 5000) {
          layar = LAYAR_SAMBUTAN_2;
          layarMulai = now;
          perluGambar = true;
        }
        break;
      case LAYAR_SAMBUTAN_2:
        if (perluGambar) { perluGambar = false; gambarSambutan2(); }
        if (now - layarMulai >= 5000) {
          layar = LAYAR_SAMBUTAN_3;
          layarMulai = now;
          perluGambar = true;
        }
        break;
      case LAYAR_SAMBUTAN_3:
        if (perluGambar) { perluGambar = false; gambarSambutan3(); }
        if (now - layarMulai >= 5000) {
          // Perintah LED / status Bluetooth saat sambutan:
          // jawaban langsung dulu, lalu layar status
          // terakhir, baru wajah.
          unsigned long urutanJawabanSekarang = urutanJawaban;
          unsigned long urutan = urutanLayarStatusBT;
          if (urutanJawabanSekarang != urutanJawabanTerakhir) {
            urutanJawabanTerakhir = urutanJawabanSekarang;
            jawabanAntre = false;
            layar = LAYAR_JAWAB;
            mulutBuka = true;
            mulutToggleTerakhir = now;
          } else if (urutan != urutanStatusTerakhir) {
            int status = mintaLayarStatusBT;
            urutanStatusTerakhir = urutan;
            layar = status ? LAYAR_BT_TERHUBUNG : LAYAR_BT_TERPUTUS;
          } else {
            layar = LAYAR_WAJAH;
          }
          layarMulai = now;
          perluGambar = true;
        }
        break;
      case LAYAR_BT_TERHUBUNG:
        if (perluGambar) { perluGambar = false; gambarBTTerhubung(); }
        if (now - layarMulai >= 4000) {
          layar = LAYAR_WAJAH;
          layarMulai = now;
          perluGambar = true;
        }
        break;
      case LAYAR_BT_TERPUTUS:
        if (perluGambar) { perluGambar = false; gambarBTTerputus(); }
        if (now - layarMulai >= 4000) {
          layar = LAYAR_WAJAH;
          layarMulai = now;
          perluGambar = true;
        }
        break;
      case LAYAR_JAWAB:
        // Mulut bergerak: buka-tutup tiap 160 ms.
        if (now - mulutToggleTerakhir >= 160) {
          mulutToggleTerakhir = now;
          mulutBuka = !mulutBuka;
          perluGambar = true;
        }
        if (perluGambar) {
          perluGambar = false;
          gambarJawab();
          gambarModeOled();  // label "BT" + titik status Bluetooth
        }
        if (now - layarMulai >= 3000) {
          mulutBuka = false;
          siklusEkspresiUlang = true;  // wajah normal: siklus 10 detik mulai lagi
          // Status Bluetooth yang antre saat jawaban
          // tampil sekarang, selain itu kembali ke wajah.
          unsigned long urutan = urutanLayarStatusBT;
          if (urutan != urutanStatusTerakhir) {
            int status = mintaLayarStatusBT;
            urutanStatusTerakhir = urutan;
            layar = status ? LAYAR_BT_TERHUBUNG : LAYAR_BT_TERPUTUS;
          } else {
            layar = LAYAR_WAJAH;
          }
          layarMulai = now;
          perluGambar = true;
        }
        break;
      default:  // LAYAR_WAJAH (tanpa baris jarak: jarak hanya di OLED APK)
        if (perluGambar) {
          perluGambar = false;
          gambarWajah();
          gambarModeOled();  // label "BT" + titik status Bluetooth
        }
        break;
    }
    vTaskDelay(20 / portTICK_PERIOD_MS);
  }
}

// ---------- Bluetooth saja ----------
void mulaiBT() {
  Serial.println("Mode: Bluetooth saja (tanpa WiFi)");

  // Bluetooth A2DP (musik HP) — I2S0.
  i2s.setPins(PIN_BCLK, PIN_LRC, PIN_DIN);
  if (!i2s.begin(I2S_MODE_STD, 44100, I2S_DATA_BIT_WIDTH_16BIT,
                 I2S_SLOT_MODE_STEREO, I2S_STD_SLOT_BOTH)) {
    Serial.println("I2S BT gagal! Cek wiring MAX98357A.");
  } else {
    a2dp_sink.start(NAMA_BLUETOOTH);
    btJalan = true;
    Serial.print("Bluetooth siap: cari '");
    Serial.print(NAMA_BLUETOOTH);
    Serial.println("' di HP, lalu putar musik.");
  }

  // Bluetooth SPP (perintah LED/ekspresi dari HP) — nama SAMA,
  // satu perangkat, dua profil (A2DP musik + SPP perintah).
  SerialBT.begin(NAMA_BLUETOOTH);
  Serial.println("SPP siap: kirim perintah dari terminal Bluetooth (ketik HELP).");
  perluGambar = true;
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Robot AI Pintar v1.2.21 varian 38 pin (Bluetooth saja + motor L298N) — mulai");
  Serial.print("Alasan restart: ");
  Serial.println((int)esp_reset_reason());  // 6=Task WDT, 4=Panic, 9=Brownout, 1=Power on
  randomSeed(esp_random());  // JANGAN analogRead: bentrok driver ADC + Bluetooth
  pinMode(PIN_BOOT, INPUT_PULLUP);
  pinMode(LED_D2, OUTPUT);
  ledState = false;        // boot: LED MATI, menunggu perintah APK/BOOT
  ledBlinkAktif = false;
  digitalWrite(LED_D2, LOW);
  mulaiMotor();  // L298N siap, motor berhenti saat boot
  mulaiSensor(); // buzzer mati, HY-SRF05 siap ukur depan
  kedipBerikutnya = millis() + 3000;  // kedip pertama 3 detik sesudah nyala

  u8g2.begin();
  Wire.setClock(50000);          // jangan dihapus: bikin tampilan stabil

  // Bluetooth saja: A2DP musik + SPP perintah.
  mulaiBT();
  Serial.print("Heap bebas sesudah start: ");
  Serial.println(ESP.getFreeHeap());

  // Ekspresi awal mengikuti LED saat boot. LED boot MATI,
  // jadi kelompok negatif sampai LED dinyalakan dari APK.
  ledStabilSebelumnya = ledStabilNyala();
  ekspresi = ekspresiAcakSesuaiLed(ledStabilSebelumnya);
  intervalGanti = 10000;
  tGanti = millis();
  layar = LAYAR_SAMBUTAN_1;   // mulai dari layar sambutan
  layarMulai = millis();
  perluGambar = true;
  // Jalankan tugas OLED di core 0 (gambar lancar).
  xTaskCreatePinnedToCore(tugasOled, "tugasOled", 4096, NULL, 1, NULL, 0);
}

void loop() {
  cekTombolBoot();
  bacaPerintahSPP();
  unsigned long now = millis();

  // --- Status Bluetooth (poll tiap 200 ms, hanya bila A2DP jalan) ---
  static unsigned long terakhirBT = 0;
  if (btJalan && now - terakhirBT >= 200) {
    terakhirBT = now;
    bool hubung = (a2dp_sink.get_connection_state() == ESP_A2D_CONNECTION_STATE_CONNECTED);
    bool putar = (a2dp_sink.get_audio_state() == ESP_A2D_AUDIO_STATE_STARTED);
    int vol = a2dp_sink.get_volume();
    if (vol < 0) vol = 0;
    if (vol > 127) vol = 127;
    if (hubung != btTerhubung || putar != sedangMemutar || vol != volumeBT) {
      // Status Bluetooth berubah -> minta layar status terbaru:
      // "Bluetooth Terhubung" saat konek, "Bluetooth Terputus"
      // hanya saat berubah dari tersambung menjadi terputus.
      // tugasOled yang menampilkan, sesudah sambutan bila
      // sambutan masih jalan. Kejadian terakhir menimpa yang
      // sebelumnya, jadi layar status terakhir yang menang.
      if (hubung != btTerhubung) {
        mintaLayarStatusBT = hubung ? 1 : 0;
        urutanLayarStatusBT++;
      }
      btTerhubung = hubung;
      sedangMemutar = putar;
      volumeBT = vol;
      perluGambar = true;   // titik status BT berubah
    }
  }

  // Ekspresi otomatis mengikuti LED yang dikontrol:
  // - LED berubah nyala<->mati: segera ganti ke kelompok
  //   baru, lalu siklus 10 detik mulai lagi.
  // - Musik + LED nyala: SENANG. Musik + LED mati: tetap
  //   kelompok negatif.
  // - Selain itu: ganti acak dalam kelompok tiap 10 detik.
  // - Selama jawaban LED ekspresi otomatis diam
  //   dulu; sesudah jawaban selesai siklus 10 detik dimulai
  //   lagi dari wajah kelompok LED.
  // AUTO OFF / ekspresi manual tidak diubah di sini.
  bool ledNyala = ledStabilNyala();
  bool sedangJawaban = (layar == LAYAR_JAWAB);
  if (siklusEkspresiUlang) {
    siklusEkspresiUlang = false;
    if (autoMode) {
      gantiEkspresiSesuaiLed(ledNyala);
      tGanti = now;  // siklus 10 detik penuh dari wajah normal
    }
    ledStabilSebelumnya = ledNyala;
  }
  if (autoMode && !sedangJawaban) {
    if (ledNyala != ledStabilSebelumnya) {
      gantiEkspresiSesuaiLed(ledNyala);
    } else if (sedangMemutar && ledNyala) {
      setEkspresi(1);  // SENANG saat musik + LED nyala
    } else if (now - tGanti >= intervalGanti) {
      setEkspresi(ekspresiAcakSesuaiLed(ledNyala));
    }
  }
  ledStabilSebelumnya = ledNyala;

  jagaMotor();   // jog 1,2 dtk + ramp PWM + putus SPP (millis)
  jagaSensor();  // ukur HY-SRF05 non-blocking + buzzer halangan
  aturKedip();
  updateBlink();  // kedip LED (millis, OLED tetap responsif)
  terapkanLed();
  kirimStatusOled();  // v1.2.5: status OLED ke APK (berubah + heartbeat 1 dtk)
  delay(5);
}
