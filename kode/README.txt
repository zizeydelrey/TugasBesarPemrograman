==================================================
SISTEM INFORMASI PERPUSTAKAAN (SiPus)
TUGAS BESAR PEMROGRAMAN DAN STRUKTUR DATA
KELOMPOK 03
==================================================

1. IDENTITAS KELOMPOK

Kelompok : 03

Anggota 1
Nama : Sang Ayu Putu Asih Ayushi Lavanya Agung
NIM  : 260530911011

Anggota 2
Nama : Luh Putu Trisna Putri
NIM  : 260530911130

2. DESKRIPSI PROGRAM

SiPus merupakan Sistem Informasi Perpustakaan berbasis
Command Line Interface (CLI) menggunakan bahasa C++17.
Program digunakan untuk mengelola data buku, anggota,
peminjaman, pengembalian, denda, dan laporan perpustakaan.

3. STRUKTUR BERKAS

- sipus.h       : Deklarasi struktur data dan fungsi.
- main.cpp      : Menu utama dan integrasi program.
- buku.cpp      : Pengelolaan data buku.
- anggota.cpp   : Pengelolaan data anggota.
- transaksi.cpp : Peminjaman, pengembalian, dan denda.
- laporan.cpp   : Rekap peminjaman bulanan.
- uji.cpp       : Pengujian otomatis program.
- README.txt    : Panduan penggunaan program.

4. KEBUTUHAN SISTEM

- Compiler G++ dengan dukungan C++17.
- Visual Studio Code (opsional).
- Linux atau WSL Ubuntu.
- AddressSanitizer dan Valgrind untuk pengujian memori.

5. KOMPILASI DAN MENJALANKAN PROGRAM

Kompilasi:

g++ -std=c++17 -Wall main.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp -o sipus

Menjalankan program:

./sipus

6. PENGUJIAN FUNGSIONAL

Kompilasi pengujian:

g++ -std=c++17 -Wall uji.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp -o uji_gabungan

Menjalankan pengujian:

./uji_gabungan

Hasil pengujian:
- Total pengujian : 43
- Total lulus     : 43
- Total gagal     : 0

7. PENGUJIAN ADDRESSSANITIZER (ASAN)

Kompilasi:

g++ -std=c++17 -g -fsanitize=address -fno-omit-frame-pointer uji.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp -o uji_asan_gabungan

Menjalankan pengujian:

ASAN_OPTIONS=detect_leaks=1 ./uji_asan_gabungan

Hasil:
- Total pengujian : 43
- Total lulus     : 43
- Total gagal     : 0
- Exit code       : 0

8. PENGUJIAN VALGRIND

Perintah pengujian:

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./uji_gabungan

Hasil pengujian:
- Total allocations : 56
- Total frees       : 56
- Memory leak       : 0 bytes
- Error summary     : 0 errors

9. CATATAN PENGGUNAAN

Data program disimpan dalam memori selama program
berjalan. Data akan terhapus ketika program ditutup.

File main.cpp dan uji.cpp dikompilasi secara terpisah
karena masing-masing memiliki fungsi main().

==================================================
KELOMPOK 03
SISTEM INFORMASI PERPUSTAKAAN
==================================================