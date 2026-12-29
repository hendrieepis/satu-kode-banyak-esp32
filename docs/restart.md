# Alatnya restart terus?

Kemungkinan besar pinnya mengganggu jalur ke memori flash. Di monitor, tulisan seperti ini muncul berulang-ulang:

```
rst:0x8 (TG1_WDT_HPSYS)
```

Papannya belum tentu rusak. Betulkan dulu nomor pin di `papan.h`, lalu:

1. Cabut kabel USB, dan catu daya lain kalau ada.
2. **Tahan** tombol BOOT, colokkan kabelnya, lalu lepas tombolnya.
3. Upload program yang sudah dibetulkan.
4. Cabut, lalu colokkan sekali lagi **tanpa** menahan BOOT.

Langkah 4 jangan dilewat. Tanpa itu, papannya masih menunggu upload dan programnya tidak jalan.

Cara ini sudah dicoba di papan relay ESP32-C6. Di papan lain, letak dan nama tombolnya bisa beda.
