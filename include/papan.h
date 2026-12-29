// Satu-satunya file yang berisi nomor pin.
// Papan kalian beda? Ganti di sini saja.
#pragma once
#include <Arduino.h>

#if CONFIG_IDF_TARGET_ESP32
const int RELAY = 26;
const int NYALA = HIGH;

#elif CONFIG_IDF_TARGET_ESP32C6
const int RELAY = 19;
const int NYALA = HIGH;

#elif CONFIG_IDF_TARGET_ESP32S3
const int RELAY = 2;
const int NYALA = HIGH;

#else
#error "Papan ini belum punya daftar pin"
#endif

const int MATI = !NYALA;
