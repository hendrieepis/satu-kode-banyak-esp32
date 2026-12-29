# Kodenya sama persis. Kok di ESP32-C6 restart terus?

![Papan relay ESP32-C6 yang restart terus](gambar/banyak-esp32.png)

ESP32 biasa sedang kosong, jadi kalian beli ESP32-C6. Relay-nya malah sudah menempel di papan. Praktis.

Kodenya sama persis. Kompilasi sukses, upload sukses. Tapi alatnya restart. Lalu restart lagi. Terus begitu.

Papannya rusak? **Tidak.** Kodenya salah? Di alat lama jalan. Jadi yang salah apanya?

Jawabannya satu angka: **pin 26**. Di ESP32 biasa, itu pin biasa. Di ESP32-C6, pin itu biasanya jalur ke memori flash, tempat programnya disimpan.

## Kenapa ini menarik?

- **Ganti papan tidak perlu menulis ulang program.** Yang diganti cuma daftar pinnya.
- **Bug cukup dibetulkan sekali**, lalu semua papan ikut betul.
- **Papan yang belum dikenal ditolak di laptop**, bukan restart terus di lapangan.
- **Satu papan saja cukup untuk belajar.** Kompilasi untuk tipe lain dikerjakan laptop.

## Masalahnya: namanya sama-sama ESP32, pinnya tidak sama

| | ESP32 biasa | ESP32-C6 | ESP32-S3 |
|---|---|---|---|
| Pin 26 | aman untuk relay | biasanya jalur flash | biasanya jalur flash atau PSRAM |
| Pin 19 | aman | aman | dipakai USB |

Lebih menjebak lagi, kompilasinya tetap `SUCCESS`. Kompilasi tidak tahu pin itu tersambung ke mana.

## Cara yang biasa dipakai

| Cara | Bagusnya | Kurangnya |
|---|---|---|
| Salin foldernya, ganti pinnya | paling cepat, hari ini beres | ketemu bug, harus dibetulkan di semua folder. Satu terlewat, satu alat masih salah |
| Satu branch untuk tiap papan | tidak ada folder ganda | masalahnya sama, perbaikan harus dipindah ke semua branch |
| Pin diganti manual sebelum upload | tidak perlu diatur apa-apa | tinggal menunggu lupa |

Papannya cuma satu dan tidak akan bertambah? Tulis saja pinnya langsung di program. Tidak perlu dibuat rumit.

## Idenya: yang beda cuma pinnya, jadi pinnya saja yang dipisah

![Blok diagram cara kerjanya](gambar/alur.svg)

`main.cpp` tidak pernah menyebut nomor pin. Dia cuma bilang "nyalakan `RELAY`". Nomornya diambil dari [`include/papan.h`](https://github.com/hendrieepis/satu-kode-banyak-esp32/blob/main/include/papan.h), sesuai tipe yang dipilih.

[Mulai: Baca ini dulu](baca-dulu.md){ .tombol }
