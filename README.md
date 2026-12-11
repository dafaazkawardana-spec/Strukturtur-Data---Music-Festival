# Music Festival Lineup Management

Tugas Besar Mata Kuliah **Struktur Data** — S1 Teknologi Informasi, Telkom University
Semester Ganjil TA 2026/2027

Aplikasi konsol berbahasa **C++** untuk mengelola lineup festival musik menggunakan struktur data
**Multi Linked List (model List to List)**.

| | |
|---|---|
| Kelompok | HIHUU |
| Anggota 1 | Dafa Azka Wardana (103032500027) |
| Anggota 2 | Ardian Satriana (103032500057) |
| Kelas | IT 49-03 |

## Studi Kasus
- **Parent** : Panggung festival (ID, nama, lokasi, kapasitas)
- **Child**  : Penampilan artis (ID, nama artis, waktu mulai, waktu selesai)
- Satu panggung memiliki nol atau lebih penampilan. Penampilan pada tiap panggung selalu
  tersusun berurutan berdasarkan waktu mulai.

## Struktur Data
- **Parent List** : doubly linked list (`next`, `prev`), diakses lewat `ListPanggung` (`first`, `last`).
- **Child List**  : singly linked list per panggung, dihubungkan lewat `firstChild` dan `lastChild`.
- Penyimpanan utama menggunakan pointer dan linked list, tanpa array.

## Fitur
**Fitur wajib**: `createParent`, `insertParent`, `deleteParent`, `findParent`, `printParent`,
`createChild`, `insertChild`, `deleteChild`, `findChild`, `printChild`, `printAll`.

**Fitur tambahan**: deteksi jadwal bentrok pada satu panggung, deteksi artis ganda di dua panggung,
cari jadwal artis, ubah data panggung dan penampilan, pindahkan penampilan antarpanggung,
rekapitulasi festival, hapus semua data.

## Menu Program
```
1.  Tambah Panggung                    8.  Pindahkan Penampilan ke Panggung Lain
2.  Hapus Panggung                     9.  Tampilkan Penampilan di Panggung Tertentu
3.  Ubah Data Panggung                 10. Cari Jadwal Artis
4.  Tampilkan Semua Panggung           11. Tampilkan Semua Jadwal Festival
5.  Tambah Jadwal Penampilan           12. Rekapitulasi Festival
6.  Hapus Jadwal Penampilan            13. Hapus Semua Data
7.  Ubah Jadwal Penampilan             0.  Keluar
```

## Struktur File
```
.
├── festival.h        # ADT (tipe data, struct elemen, List) dan prototype fungsi
├── festival.cpp      # implementasi seluruh operasi MLL
├── main.cpp          # menu program
├── dummy_input.txt   # contoh input: 3 panggung dan 8 penampilan
└── README.md
```

## Cara Menjalankan
### Dengan g++ (terminal / command prompt)
```bash
g++ -std=c++11 main.cpp festival.cpp -o festival
./festival          # di Windows: festival.exe
```

### Dengan Code::Blocks
1. Buat project Console Application (C++), lalu tambahkan `festival.h`, `festival.cpp`, dan `main.cpp`.
2. Build and Run (F9).

## Contoh Penggunaan
Salin isi `dummy_input.txt`, lalu tempel (paste) ke console saat program berjalan untuk mengisi
3 panggung dan 8 penampilan secara otomatis. Setelah itu coba menu 4, 11, dan 12.

> Catatan input: waktu ditulis dengan format `HH:MM` dua digit (contoh `09:05`, `19:30`),
> dan waktu selesai harus lebih besar dari waktu mulai.
