# Baca ini dulu

Lima hal yang paling sering disalahpahami:

1. **Tidak perlu punya ketiga papannya.** Satu papan saja cukup. Kompilasi untuk tipe lain tetap bisa, karena itu dikerjakan laptop.
2. **Pin 19 bukan "pin relay ESP32-C6".** Itu pin relay di papan yang dipakai di video. Papan C6 merek lain bisa beda.
3. **`pio run` tidak meng-upload apa-apa.** Dia cuma mengompilasi. Yang mengirim program ke papan adalah `-t upload`.
4. **Satu papan tetap menerima satu program.** Kodenya yang satu, tapi hasil kompilasinya beda untuk tiap tipe. File untuk C6 tidak bisa dipakai di ESP32 biasa.
5. **Jangan mencoba pin 26 di ESP32-C6** hanya untuk melihat efeknya. Papannya bisa restart terus, dan upload berikutnya ikut gagal.
