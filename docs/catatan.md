# Catatan

## Keselamatan

Listrik 220 V bisa mematikan. Kalau relay-nya nanti dipakai untuk lampu sungguhan, cabut listriknya sebelum menyentuh kabel atau papannya, pakai kotak tertutup, dan minta didampingi yang sudah paham.

## Isi repo

| File | Isinya | Perlu diubah? |
|---|---|---|
| [`include/papan.h`](https://github.com/hendrieepis/satu-kode-banyak-esp32/blob/main/include/papan.h) | nomor pin tiap papan | ya, sesuaikan |
| [`platformio.ini`](https://github.com/hendrieepis/satu-kode-banyak-esp32/blob/main/platformio.ini) | daftar papan | kalau menambah papan |
| [`src/main.cpp`](https://github.com/hendrieepis/satu-kode-banyak-esp32/blob/main/src/main.cpp) | program utamanya | tidak, kecuali mau menambah fitur |
| [`.github/workflows/`](https://github.com/hendrieepis/satu-kode-banyak-esp32/tree/main/.github/workflows) | perintah untuk GitHub | kalau menambah papan ke rilis |

## Rujukan

- GPIO: [ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html), [ESP32-C3](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/peripherals/gpio.html), [ESP32-C6](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/peripherals/gpio.html), [ESP32-S3](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/gpio.html)
- Pin yang ikut menentukan cara menyala (*strapping pins*): [ESP32](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html), [ESP32-C3](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c3/schematic-checklist.html), [ESP32-C6](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c6/schematic-checklist.html), [ESP32-S3](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html)
- [Platform pioarduino](https://github.com/pioarduino/platform-espressif32)
- [Bagian `[env]` di platformio.ini](https://docs.platformio.org/en/latest/projectconf/sections/env/index.html)

Ini kode untuk video episode 15 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE).
