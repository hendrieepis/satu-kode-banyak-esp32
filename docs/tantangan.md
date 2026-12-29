# Tantangan: jadikan punya kalian

## 1. Pasangkan dengan library (mudah)

Relay-nya bisa mati sendiri kalau kelamaan, tanpa menulis kodenya dari nol. Di `platformio.ini`, tambahkan di bagian `[env]` paling atas, di bawah `monitor_speed`:

```ini
lib_deps =
  https://github.com/hendrieepis/RelayAman.git#v1.1.0
```

Lalu ganti isi `src/main.cpp`:

```cpp
#include <RelayAman.h>
#include "papan.h"

RelayAman lampu(RELAY, NYALA);

void setup() {
  Serial.begin(115200);
  lampu.mulai();
  lampu.batas(10);  // paling lama 10 detik
  lampu.nyala();
}

void loop() {
  if (lampu.cek()) Serial.println("kelamaan, dimatikan");
}
```

Jalankan `pio run`. Tetap tiga kali `SUCCESS`, dan `papan.h` tidak disentuh sama sekali.

## 2. Tambah satu pin lagi (sedang)

Tambahkan `const int TOMBOL = ...` di `papan.h`, lalu pakai di `main.cpp`: `pinMode(TOMBOL, INPUT_PULLUP);`. Isi untuk dua tipe saja, satu tipe sengaja dilupakan. Jalankan `pio run`. Tipe mana yang gagal, dan apa pesannya?

## 3. Papan yang belum ada di sini (sulit)

Punya ESP32-C3, S2, atau C5? Ikuti [langkah 6](langkah.md#langkah-6-tambah-tipe-baru), uji di alatnya, lalu ceritakan pin yang berhasil di [Issues](https://github.com/hendrieepis/satu-kode-banyak-esp32/issues). Orang lain dengan papan yang sama akan terbantu.
