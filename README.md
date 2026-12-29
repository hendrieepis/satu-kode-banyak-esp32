# Satu Kode, Banyak ESP32

![Satu Kode, Banyak ESP32](docs/gambar/banyak-esp32.png)

Satu program lampu taman untuk ESP32 biasa, ESP32-C6, dan ESP32-S3. Programnya sama, yang beda cuma daftar pinnya, di satu file: [`include/papan.h`](include/papan.h).

**Tutorial lengkap: https://hendrieepis.github.io/satu-kode-banyak-esp32/**

![Blok diagram cara kerja](docs/gambar/alur.svg)

## Cara singkat

1. Sesuaikan pin di `include/papan.h` dengan papan kalian.
2. `pio run` mengompilasi untuk semua tipe.
3. `pio run -e c6 -t upload` mengirim ke papan. Ganti `c6` dengan `esp32` atau `s3`.

Pin 19 itu pin relay di papan yang dipakai di video, bukan di semua ESP32-C6. Alatnya restart terus? [Baca ini](https://hendrieepis.github.io/satu-kode-banyak-esp32/restart/).

Video: episode 15 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE).
