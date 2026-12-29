# Satu Kode, Banyak ESP32

Satu program lampu taman untuk ESP32 biasa, ESP32-C6, dan ESP32-S3. Yang beda cuma daftar pinnya, dan itu ada di satu file: [`include/papan.h`](include/papan.h).

Contoh dari episode 15 seri [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE).

| Papan | Nama di PlatformIO | Pin relay | Menyala waktu | Sudah dicoba di alat? |
|---|---|---|---|---|
| ESP32 biasa (DevKit) | `esp32` | 26 | HIGH | belum, baru kompilasi |
| Papan relay ESP32-C6 | `c6` | 19 | HIGH | sudah |
| M5StickS3 (ESP32-S3), relay luar | `s3` | 2 | HIGH | belum, baru kompilasi |

> Pin di atas milik papan yang dipakai di video, bukan milik semua ESP32-C6 atau S3. Cek dulu papan kalian.

## Langkah 1: Ambil proyeknya

```bash
git clone https://github.com/hendrieepis/satu-kode-banyak-esp32.git
cd satu-kode-banyak-esp32
```

Buka foldernya di VS Code yang sudah dipasangi PlatformIO.

## Langkah 2: Cocokkan pinnya

Buka `include/papan.h`, cari tipe ESP32 kalian, lalu ganti nomor pin relay-nya.

Relay menyala waktu HIGH atau LOW? Jangan cuma percaya keterangan penjual. Papan C6 yang dipakai di sini ditulis "aktif LOW", ternyata setelah diuji aktif HIGH. Cara mengujinya:

1. Lepas dulu lampu atau beban dari terminal relay.
2. Upload program ini. Relay mati 5 detik, lalu nyala 1 detik.
3. Lihat lampu kecil di dekat relay. Kalau yang terjadi kebalikannya (nyala 5 detik, mati 1 detik), ganti `NYALA` dari `HIGH` ke `LOW`, atau sebaliknya.

## Langkah 3: Kompilasi semua tipe

```bash
pio run
```

Hasilnya:

```
esp32          SUCCESS
c6             SUCCESS
s3             SUCCESS
```

Kompilasi pertama agak lama, karena PlatformIO mengunduh alat-alatnya dulu.

## Langkah 4: Upload ke satu papan

```bash
pio run -e c6 -t upload
pio device monitor
```

Ganti `c6` dengan `esp32` atau `s3` sesuai papannya. Kalau salah pilih tipe, upload-nya ditolak:

```
This chip is ESP32-C6, not ESP32.
```

Dua papan beda merek dengan chip yang sama **tidak** ketahuan, jadi beri label di alatnya.

## Menambah tipe baru

Misalnya ESP32-C3. Tambahkan di `platformio.ini`:

```ini
[env:c3]
board = esp32-c3-devkitm-1
```

Lalu `pio run -e c3`. Kompilasinya sengaja ditolak:

```
error: #error "Papan ini belum punya daftar pin"
```

Tambahkan pinnya di `include/papan.h`, di atas baris `#else`. Nama tipenya: `CONFIG_IDF_TARGET_ESP32C3`, `ESP32C5`, `ESP32C6`, `ESP32H2`, `ESP32S3`, `ESP32P4`, dan seterusnya.

## Alat restart terus?

Kemungkinan pinnya mengganggu jalur memori flash. Di ESP32-C6, itu GPIO 24 sampai 30. Upload biasa bisa ikut gagal. Cara memulihkannya:

1. Cabut kabel USB, dan catu daya lain kalau ada.
2. Tahan tombol **BOOT**, colokkan lagi, lalu lepas tombolnya.
3. Upload program yang benar.
4. Cabut dan colokkan sekali lagi, kali ini **tanpa** menahan BOOT.

## GitHub mengecek semua tipe

- [`kompilasi.yml`](.github/workflows/kompilasi.yml): setiap push ke `main`, semua tipe dikompilasi.
- [`rilis.yml`](.github/workflows/rilis.yml): setiap tag `v...`, hasilnya dirilis dengan nama sesuai tipenya, misalnya `lampu-c6.bin`.

```bash
git tag -a v1.0 -m "Rilis pertama"
git push origin v1.0
```

## Pesan yang mungkin muncul

| Pesan | Artinya |
|---|---|
| `This board doesn't support arduino framework!` | platform-nya `espressif32` resmi, belum mendukung Arduino di C6. Pakai alamat pioarduino seperti di `platformio.ini` ini |
| Gagal sekali setelah pindah dari proyek lain | dua platform berbagi folder paket. Jalankan `pio run` sekali lagi |

## Keselamatan

Kalau relay-nya untuk listrik 220 V, cabut listriknya sebelum menyentuh kabel, dan minta didampingi yang sudah paham.

## Rujukan

- [GPIO ESP32-C6](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/peripherals/gpio.html)
- [Platform pioarduino](https://github.com/pioarduino/platform-espressif32)
- [Bagian `[env]` di platformio.ini](https://docs.platformio.org/en/latest/projectconf/sections/env/index.html)
