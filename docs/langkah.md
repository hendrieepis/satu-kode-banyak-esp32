# Tutorial

Jangan lanjut sebelum langkah yang sekarang berhasil.

| Langkah | Yang dikerjakan | Tandanya berhasil |
|---|---|---|
| 0 | Siapkan alat, kode, dan pioarduino | `pio pkg list` menampilkan `pioarduino` |
| 1 | Kenali tipe ESP32 kalian | tahu harus memakai `esp32`, `c6`, atau `s3` |
| 2 | Cocokkan nomor pin | `papan.h` sesuai papan kalian |
| 3 | Kompilasi semua tipe | tiga kali `SUCCESS` |
| 4 | Upload ke papan kalian | muncul `pin ...: nyala` dan `pin ...: mati` |
| 5 | Uji HIGH atau LOW | relay mati 5 detik, nyala 1 detik |
| 6 | Tambah tipe baru | awalnya ditolak, lalu `SUCCESS` |
| 7 | Dua papan dengan chip yang sama | masing-masing punya nama sendiri |
| 8 | Biarkan GitHub yang mengecek | centang hijau di tab Actions |

## Langkah 0: siapkan alat, kode, dan pioarduino

Yang diperlukan:

- Satu papan ESP32, tipe apa saja dari tabel di langkah 1
- Kabel USB **data**. Kabel yang cuma bisa mengisi daya tidak akan terbaca laptop.
- Modul relay, kalau di papan kalian belum ada. Untuk latihan, LED dengan resistor 220 ohm juga bisa.
- [VS Code](https://code.visualstudio.com/), [Git](https://git-scm.com/downloads), dan [Python](https://www.python.org/downloads/) 3.10 atau lebih baru
- Internet dan ruang kosong beberapa GB, untuk unduhan pertama

> **Jangan sambungkan lampu 220 V dulu.** Semua langkah di sini cukup dengan kabel USB. Relay yang bekerja terdengar "klik", dan biasanya lampu kecil di dekatnya ikut menyala.

**0a. Pasang PlatformIO.** Di VS Code, klik ikon **Extensions** di kiri, cari `PlatformIO IDE`, lalu klik **Install**. Tunggu sampai selesai, lalu tutup dan buka lagi VS Code.

**0b. Ambil kodenya.**

```bash
git clone https://github.com/hendrieepis/satu-kode-banyak-esp32.git
cd satu-kode-banyak-esp32
```

Belum pernah pakai Git? Klik **Code**, **Download ZIP**, lalu ekstrak. Itu cukup sampai langkah 7. Langkah 8 butuh `git clone`.

Di VS Code, pilih **File**, **Open Folder**, lalu buka folder yang isinya langsung `platformio.ini`.

Semua perintah di bawah diketik di **terminal PlatformIO**: klik ikon PlatformIO di kiri, lalu **Quick Access**, **Miscellaneous**, **New Terminal**.

**0c. Siapkan pioarduino.** Platform `espressif32` resmi yang dipakai di episode sebelumnya belum mendukung Arduino di ESP32-C6. Jadi kita pakai [pioarduino](https://github.com/pioarduino/platform-espressif32), buatan komunitas.

**pioarduino tidak perlu diunduh atau dipasang sendiri.** Tidak ada tombol install yang harus dicari. Alamatnya sudah ditulis di `platformio.ini`:

```ini
platform = https://github.com/pioarduino/platform-espressif32/releases/download/55.03.311/platform-espressif32.zip
```

PlatformIO membaca baris itu, lalu mengunduh semuanya sendiri. File zip-nya jangan diunduh atau diekstrak manual.

Cek dulu versi PlatformIO-nya, minimal 6.1.19:

```bash
pio --version
```

Kurang dari itu? Jalankan `pio upgrade`. Setelah itu, mulai unduhannya:

```bash
pio pkg install -e c6
```

Yang pertama kali bisa lama. Jangan ditutup sebelum selesai. Lalu pastikan sudah terpasang:

```bash
pio pkg list -e c6
```

Di baris `Platform` harus ada tulisan `pioarduino`:

```
Platform espressif32 @ 55.3.311 (required: https://github.com/pioarduino/platform-espressif32/...)
```

Namanya memang tetap `espressif32`. Yang membedakan adalah alamatnya.

**Mau memakainya di proyek kalian sendiri?** Buka `platformio.ini` proyek itu, lalu ganti baris `platform = espressif32` dengan baris `platform` di atas. Versi Arduino-nya ikut naik ke versi 3, jadi sebagian kode lama, misalnya PWM dengan `ledcSetup`, perlu [disesuaikan](https://docs.espressif.com/projects/arduino-esp32/en/latest/migration_guides/2.x_to_3.0.html).

## Langkah 1: kenali tipe ESP32 kalian

Lihat tulisan di kaleng logam papannya, atau di halaman tempat kalian membeli.

| Tulisan di chip atau modul | Tipe | Nama di proyek ini | Sudah dicoba di alat? |
|---|---|---|---|
| ESP32-WROOM-32, ESP32-D0WD | ESP32 biasa | `esp32` | belum, baru kompilasi |
| ESP32-C6 | ESP32-C6 | `c6` | sudah, di papan relay C6 |
| M5StickS3 | ESP32-S3 | `s3` | belum, baru kompilasi |

Tipenya tidak ada di tabel, misalnya ESP32-C3? Baca sampai langkah 3, lalu lanjut ke [langkah 6](#langkah-6-tambah-tipe-baru).

Punya ESP32-S3 selain M5StickS3? Ganti juga baris `board` di bagian `[env:s3]`, sesuai [daftar board PlatformIO](https://docs.platformio.org/en/latest/boards/index.html#espressif-32).

Nama `esp32`, `c6`, dan `s3` itu buatan sendiri, ditulis di [`platformio.ini`](https://github.com/hendrieepis/satu-kode-banyak-esp32/blob/main/platformio.ini):

```ini
[env:c6]                       ; nama buatan kita, dipakai di perintah
board = esp32-c6-devkitc-1     ; nama resmi dari PlatformIO, jangan dikarang
```

## Langkah 2: cocokkan nomor pin

Buka `include/papan.h`, lalu cari bagian untuk tipe kalian. Contohnya ESP32-C6:

```cpp
#elif CONFIG_IDF_TARGET_ESP32C6
const int RELAY = 19;
const int NYALA = HIGH;
```

- **Relay menempel di papan:** ganti `19` dengan pin yang tertulis di keterangan papan kalian.
- **Relay atau LED terpisah:** pilih pin yang aman, lalu sambungkan ke situ. Ground modul dan ground ESP32 harus tersambung.

`NYALA` biarkan dulu. Kita uji di langkah 5.

Cukup ubah bagian tipe kalian. Bagian tipe lain tidak ikut dipakai, karena waktu kompilasi cuma satu bagian yang diambil:

| Perintahnya | Yang diambil dari `papan.h` |
|---|---|
| `pio run -e esp32` | bagian `ESP32` |
| `pio run -e c6` | bagian `ESP32C6` |
| `pio run -e s3` | bagian `ESP32S3` |

Tulisan `CONFIG_IDF_TARGET_...` tidak perlu dibuat sendiri. Itu sudah disediakan, mengikuti `board` di `platformio.ini`.

**Pin yang jangan dipakai untuk relay:**

| Tipe | Biasanya untuk flash atau PSRAM | Ikut menentukan cara menyala | Dipakai USB |
|---|---|---|---|
| ESP32 biasa | 6 sampai 11. Di sebagian modul, 16 dan 17 juga | 0, 2, 5, 12, 15 | - |
| ESP32-C3 | 12 sampai 17 | 2, 8, 9 | 18, 19 |
| ESP32-C6 | 24 sampai 30 | 4, 5, 8, 9, 15 | 12, 13 |
| ESP32-S3 | 26 sampai 32. Di sebagian modul, 33 sampai 37 juga | 0, 3, 45, 46 | 19, 20 |

Di ESP32 biasa, pin 34 sampai 39 cuma bisa membaca, jadi tidak bisa menyalakan relay.

Perhatikan pin 19: di C6 aman, tapi di C3 dan S3 dipakai USB. Itulah kenapa nomor pin tidak boleh asal disalin.

## Langkah 3: kompilasi semua tipe

Papannya belum perlu dicolok.

```bash
pio run
```

Yang pertama kali masih bisa lama, karena alat untuk tipe lain ikut diunduh. Hasil akhirnya:

```
Environment    Status    Duration
-------------  --------  ------------
esp32          SUCCESS   00:00:07.501
c6             SUCCESS   00:00:03.570
s3             SUCCESS   00:00:04.281
```

`SUCCESS` di sini cuma berarti kodenya bisa dikompilasi. Belum tentu pinnya benar. Kode yang restart terus di video juga `SUCCESS`.

## Langkah 4: upload ke papan kalian

Colokkan **satu** papan saja. Kalau dua papan tercolok, PlatformIO bisa salah pilih.

Pilih satu perintah yang sesuai:

| Papan kalian | Perintahnya |
|---|---|
| ESP32 biasa | `pio run -e esp32 -t upload` |
| ESP32-C6 | `pio run -e c6 -t upload` |
| M5StickS3 | `pio run -e s3 -t upload` |

Setelah `SUCCESS`, buka monitornya:

```bash
pio device monitor
```

Di papan C6 muncul:

```
pin 19: mati
pin 19: nyala
pin 19: mati
```

Nomornya mengikuti pin di `papan.h`. Tekan **Ctrl+C** untuk keluar sebelum upload berikutnya.

**Salah pilih tipe?** Tenang, ditolak. Program di papan tidak berubah:

```
A fatal error occurred: This chip is ESP32-C6, not ESP32. Wrong chip argument?
```

**Upload `SUCCESS`, tapi alatnya diam dan monitornya kosong?** Papannya mungkin masih menunggu upload. Cabut kabelnya, lalu colokkan lagi **tanpa** menekan BOOT.

## Langkah 5: uji HIGH atau LOW

Ada relay yang menyala waktu diberi HIGH, ada yang menyala waktu diberi LOW. Yang kedua disebut **aktif LOW**. Jangan cuma percaya keterangan penjual. Papan C6 di video ditulis "aktif LOW", ternyata setelah diuji aktif HIGH.

Program ini sengaja dibuat tidak seimbang, supaya gampang dibedakan. Lihat lampu kecil di dekat relay:

| Yang terlihat | Artinya | Yang dilakukan |
|---|---|---|
| mati 5 detik, nyala 1 detik | sudah benar | tidak ada |
| nyala 5 detik, mati 1 detik | terbalik | ganti `HIGH` menjadi `LOW` di baris `NYALA`, atau sebaliknya |
| diam, padahal monitornya jalan | pinnya salah, atau kabelnya lepas | periksa lagi langkah 2 |

Setelah mengganti, upload lagi dan pastikan sekarang sudah benar.

Yang diganti cukup `NYALA`. `MATI` ikut sendiri, karena di baris terakhir `papan.h` tertulis `MATI = !NYALA`, artinya kebalikan dari `NYALA`. File `main.cpp` juga tidak perlu disentuh.

## Langkah 6: tambah tipe baru

Contohnya ESP32-C3. Tidak punya papannya pun bisa dicoba, karena ini cuma kompilasi.

**6a.** Tambahkan di paling bawah `platformio.ini`:

```ini
[env:c3]
board = esp32-c3-devkitm-1
```

**6b.** Kompilasi:

```bash
pio run -e c3
```

Hasilnya ditolak:

```
include/papan.h:19:2: error: #error "Papan ini belum punya daftar pin"
```

**Ini bukan kerusakan.** Pesannya kita tulis sendiri di `papan.h`, supaya papan yang belum punya daftar pin berhenti di laptop, bukan restart terus di lapangan. Kalau di bawahnya ada error lain, abaikan dulu. Itu akibat dari yang pertama.

**6c.** Di `papan.h`, tambahkan ini tepat **di atas** baris `#else`:

```cpp
#elif CONFIG_IDF_TARGET_ESP32C3
const int RELAY = 4;
const int NYALA = HIGH;

```

Angka `4` cuma contoh. Sesuaikan dengan papan kalian.

**6d.** Kompilasi lagi dengan `pio run -e c3`. Sekarang `SUCCESS`, dan `main.cpp` tidak diubah sama sekali.

Untuk tipe lain, akhirannya diganti: `ESP32S2`, `ESP32C5`, `ESP32H2`, `ESP32P4`, dan seterusnya. Tulis tanpa tanda strip.

## Langkah 7: dua papan dengan chip yang sama

Lewati langkah ini kalau papan C6 kalian cuma satu macam.

Misalnya kalian punya dua papan ESP32-C6 beda merek. Merek A relay-nya di pin 19, merek B di pin 18 dan aktif LOW. Chip-nya sama, jadi salah upload **tidak** akan ditolak. Kita sendiri yang harus membedakannya.

**7a.** Di `platformio.ini`, beri merek B nama sendiri:

```ini
[env:c6-b]
extends = env:c6
build_flags =
  ${env:c6.build_flags}
  -DPAPAN_C6_B
```

Artinya: sama dengan `c6`, tapi diberi tanda `PAPAN_C6_B`.

**7b.** Di `papan.h`, baris `#if` yang pertama diganti menjadi seperti ini:

```cpp
#if defined(PAPAN_C6_B)
const int RELAY = 18;
const int NYALA = LOW;

#elif CONFIG_IDF_TARGET_ESP32
```

Merek B harus ditulis **paling atas**. Kalau ditaruh di bawah, dia keburu cocok dengan bagian ESP32-C6 yang umum.

**7c.** Upload ke merek B dengan `pio run -e c6-b -t upload`.

**7d.** Tempel label di alatnya: `c6` atau `c6-b`. Dari luar, dan dari pesan upload, keduanya terlihat sama.

## Langkah 8: biarkan GitHub yang mengecek

Sekarang `git clone` tadi masih terhubung ke repo ini, jadi kalian belum bisa push. Hubungkan dulu ke repo milik sendiri.

**8a.** Di GitHub, buat repo baru yang **kosong**. Jangan centang *Add a README*.

**8b.** Ganti alamatnya, lalu kirim. `NAMA-KALIAN` dan `NAMA-REPO` diganti punya kalian:

```bash
git remote set-url origin https://github.com/NAMA-KALIAN/NAMA-REPO.git
git add .
git commit -m "Sesuaikan pin dengan papan saya"
git push -u origin main
```

Muncul `nothing to commit`? Berarti tidak ada file yang kalian ubah. Lanjut saja ke `git push`.

**8c.** Buka tab **Actions**. Tunggu beberapa menit sampai muncul centang hijau. Setiap kali kalian push ke `main`, semua tipe dikompilasi ulang. Jadi kalau perubahan untuk C6 merusak kompilasi ESP32 biasa, langsung ketahuan.

GitHub cuma mengompilasi. Dia tidak bisa tahu pin relay-nya benar atau salah. Itu tetap harus dicoba di alat.

**8d.** Mau membuat rilis? Beri tag:

```bash
git tag -a v1.1 -m "Pin sesuai papan saya"
git push origin v1.1
```

Dipakai `v1.1` karena `v1.0` sudah ada, ikut terbawa waktu clone. Beberapa menit kemudian, di halaman **Releases** muncul tiga file:

| File | Untuk |
|---|---|
| `lampu-esp32.bin` | ESP32 biasa |
| `lampu-c6.bin` | ESP32-C6 |
| `lampu-s3.bin` | ESP32-S3 |

Menambah tipe di langkah 6 atau 7? Supaya ikut dirilis, tambahkan namanya di baris `for p in esp32 c6 s3` dalam [`rilis.yml`](https://github.com/hendrieepis/satu-kode-banyak-esp32/blob/main/.github/workflows/rilis.yml).

File ini untuk update lewat Wi-Fi seperti di episode 11, [Git-OTA](https://github.com/hendrieepis/Git-OTA). Program di repo ini sendiri belum bisa update lewat Wi-Fi.
