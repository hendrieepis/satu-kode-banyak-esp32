# Kalau ada masalah

| Yang muncul | Sebabnya | Yang dilakukan |
|---|---|---|
| Unduhan pioarduino gagal atau berhenti | internetnya putus, atau Git dan Python-nya belum ada | cek `git --version` dan `python --version`, lalu ulangi `pio pkg install -e c6` |
| `This board doesn't support arduino framework!` | baris `platform` memakai `espressif32` resmi | pakai alamat pioarduino seperti di `platformio.ini` ini |
| Kompilasi gagal sekali setelah membuka proyek lain | dua platform berbagi folder yang sama | jalankan `pio run` sekali lagi |
| `Papan ini belum punya daftar pin` | tipenya belum ada di `papan.h` | [langkah 6](langkah.md#langkah-6-tambah-tipe-baru) |
| `This chip is ..., not ...` | nama setelah `-e` tidak cocok dengan papannya | [langkah 4](langkah.md#langkah-4-upload-ke-papan-kalian) |
| `No serial data received` | alatnya sedang restart terus, atau sambungannya terputus | [cara memulihkan](restart.md) |
| Port tidak ditemukan | kabelnya cuma untuk mengisi daya, atau driver-nya belum ada | ganti kabel data, lalu coba colokan USB lain |
| `waiting for download`, atau monitor kosong setelah upload | papannya masih menunggu upload | cabut dan colokkan lagi tanpa menekan BOOT |
| `tag 'v1.0' already exists` | tag itu ikut terbawa waktu clone | pakai nomor berikutnya, misalnya `v1.1` |
