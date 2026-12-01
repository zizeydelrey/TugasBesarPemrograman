
#include <iostream>
#include <iomanip>
#include "sipus.h"
using namespace std;

// Mengisi rekap berdasarkan kategori dan bulan
void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b,
              int rekap[][JML_BULAN]) {

    for (int i = 0; i < JML_KATEGORI; i++) {
        for (int j = 0; j < JML_BULAN; j++) {
            rekap[i][j] = 0;
        }
    }

    for (int i = 0; i < t.n; i++) {
        int bulan = t.data[i].tglPinjam.bulan - 1;

        for (int j = 0; j < b.n; j++) {
            if (t.data[i].kodeBuku == b.data[j].kode) {

                int kategori = b.data[j].kategori;

                if (kategori >= 0 &&
                    kategori < JML_KATEGORI &&
                    bulan >= 0 &&
                    bulan < JML_BULAN) {

                    rekap[kategori][bulan]++;
                }

                break;
            }
        }
    }
}

// Menampilkan tabel rekap bulanan
void tampilRekap(
    const int rekap[][JML_BULAN],
    const string namaKategori[]) {

    const string bulan[JML_BULAN] = {
        "Jan", "Feb", "Mar", "Apr",
        "Mei", "Jun", "Jul", "Agu",
        "Sep", "Okt", "Nov", "Des"
    };

    int totalKolom[JML_BULAN] = {};
    int totalSemua = 0;

    cout << "\n===== REKAP PEMINJAMAN BULANAN =====\n";

    cout << left << setw(16) << "Kategori";

    for (int j = 0; j < JML_BULAN; j++) {
        cout << setw(5) << bulan[j];
    }

    cout << setw(7) << "Total" << endl;
    cout << string(83, '-') << endl;

    for (int i = 0; i < JML_KATEGORI; i++) {

        int totalBaris = 0;

        cout << setw(16) << namaKategori[i];

        for (int j = 0; j < JML_BULAN; j++) {

            cout << setw(5) << rekap[i][j];

            totalBaris += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }

        cout << setw(7) << totalBaris << endl;

        totalSemua += totalBaris;
    }

    cout << string(83, '-') << endl;

    // Total setiap bulan
    cout << setw(16) << "Total";

    for (int j = 0; j < JML_BULAN; j++) {
        cout << setw(5) << totalKolom[j];
    }

    // Total keseluruhan
    cout << setw(7) << totalSemua << endl;

    cout << string(83, '-') << endl;
}

// Menentukan kategori terpopuler
int kategoriTerpopuler(
    const int rekap[][JML_BULAN]) {

    int kategori = -1;
    int maksimum = 0;

    for (int i = 0; i < JML_KATEGORI; i++) {

        int total = 0;

        for (int j = 0; j < JML_BULAN; j++) {
            total += rekap[i][j];
        }

        if (total > maksimum) {
            maksimum = total;
            kategori = i;
        }
    }

    return kategori;
}
