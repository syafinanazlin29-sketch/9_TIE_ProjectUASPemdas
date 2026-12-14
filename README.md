# Kuis Informatika

Project UAS Pemrograman Dasar (Pemdas) berupa aplikasi kuis pilihan ganda berbasis terminal, dibuat dengan C++.

## Anggota Kelompok

| No | Nama | NIM |
|----|------|-----|
| 1 | (Zahwa Regita Ferany) | (26051204187) |
| 2 | (Syifa Nur H) | (26051204194) |
| 3 | (Syafina Nazlin) | (26051204237) |
| 4 | (Gita Ramadhani) | (26051204006) |

Kelompok: (9) | Kelas: (TI.E)

## Fitur

- Menu utama: Mulai Kuis, Papan Skor, Cara Main, Keluar
- 30 soal dalam 3 kategori: Teknologi, Pengetahuan Umum, Logika Matematika (plus mode Campuran)
- Soal diacak setiap permainan, maksimal 10 soal per sesi
- Skor maksimal 100 dan predikat sesuai nilai
- Skor tersimpan otomatis di `skor.txt` dan ditampilkan sebagai papan skor 5 teratas

## Penerapan Materi

| Materi | Penerapan |
|--------|-----------|
| Kondisional | `if/else` dan `switch` untuk menu, cek jawaban, dan predikat |
| Perulangan | `do-while`, `for`, `while` untuk menu, soal, validasi input, dan pengurutan |
| Array | Bank soal, opsi jawaban, urutan soal, poin, dan data papan skor |
| Fungsi | Pemisahan program menjadi fungsi-fungsi kecil |
| File | Simpan dan baca skor dengan `ofstream` dan `ifstream` |
| Struct (plus) | `Soal` dan `Peserta` |
| Pointer (plus) | Fungsi tukar data dan penghitung jawaban benar |
| Rekursif (plus) | Penjumlahan poin akhir |

## Library yang Digunakan

`iostream`, `fstream`, `string`, `ctime`, `cstdint`

## Cara Menjalankan

```
g++ KuisInformatika.cpp -o kuis
./kuis
```

Di Windows PowerShell gunakan `.\kuis`, di CMD cukup `kuis`.
