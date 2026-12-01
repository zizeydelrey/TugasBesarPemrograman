#include "sipus.h"
#include <iostream>
#include <iomanip>
#include <cctype>
using namespace std;

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1 || kapasitasAwal > 4) {
        kapasitasAwal = 4;
    }

    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void perbesarKapasitas(DaftarBuku& d) {
    int kapasitasBaru = d.kapasitas * 2;

    Buku* dataBaru = new Buku[kapasitasBaru];

    for (int i = 0; i < d.n; i++) {
        dataBaru[i] = d.data[i];
    }

    delete[] d.data;

    d.data = dataBaru;
    d.kapasitas = kapasitasBaru;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;

    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    // Validasi format kode buku
    if (b.kode.size() != 6 ||
        b.kode.substr(0, 3) != "BK-" ||
        b.kode.find_first_not_of("0123456789", 3)
            != string::npos) {
        return false;
    }

    // Validasi data buku
    if (b.judul.empty() || b.penulis.empty() ||
        b.stok < 0 || b.tahun <= 0 ||
        b.kategori < 0 ||
        b.kategori >= JML_KATEGORI ||
        b.totalDipinjam != 0) {
        return false;
    }

    // Memeriksa kode buku duplikat
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == b.kode) {
            return false;
        }
    }

    // Memperbesar kapasitas jika penuh
    if (d.n == d.kapasitas) {
        perbesarKapasitas(d);
    }

    // Memasukkan buku baru
    d.data[d.n] = b;
    d.n++;

    return true;
}
void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << "Belum ada data buku." << endl;
        return;
    }

    cout << "\n===== DAFTAR BUKU =====\n";

    cout << left
         << setw(10) << "Kode"
         << setw(25) << "Judul"
         << setw(15) << "Penulis"
         << setw(10) << "Kategori"
         << setw(8) << "Tahun"
         << setw(8) << "Stok"
         << setw(10) << "Dipinjam"
         << endl;

    cout << string(86, '-') << endl;

    for (int i = 0; i < d.n; i++) {
        cout << left
             << setw(10) << d.data[i].kode
             << setw(25) << d.data[i].judul
             << setw(15) << d.data[i].penulis
             << setw(10) << d.data[i].kategori
             << setw(8) << d.data[i].tahun
             << setw(8) << d.data[i].stok
             << setw(10) << d.data[i].totalDipinjam
             << endl;
    }

    cout << "\nJumlah buku: " << d.n << endl;
}

bool ubahBuku(DaftarBuku& d, const string& kode,
              const Buku& b) {

    if (b.kode != kode || b.judul.empty() ||
        b.penulis.empty() || b.stok < 0 ||
        b.tahun <= 0 || b.kategori < 0 ||
        b.kategori >= JML_KATEGORI) {
        return false;
    }

    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {

            d.data[i].judul = b.judul;
            d.data[i].penulis = b.penulis;
            d.data[i].kategori = b.kategori;
            d.data[i].tahun = b.tahun;
            d.data[i].stok = b.stok;

            return true;
        }
    }

    return false;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {

        if (d.data[i].kode == kode) {

            for (int j = i; j < d.n - 1; j++) {
                d.data[j] = d.data[j + 1];
            }

            d.n--;

            return true;
        }
    }

    return false;
}


void urutkanKode(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        for (int j = 0; j < d.n - i - 1; j++) {
            if (d.data[j].kode > d.data[j + 1].kode) {
                Buku sementara = d.data[j];
                d.data[j] = d.data[j + 1];
                d.data[j + 1] = sementara;
            }
        }
    }
}

void urutkanJumlahDipinjam(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        for (int j = 0; j < d.n - i - 1; j++) {
            if (d.data[j].totalDipinjam <
                d.data[j + 1].totalDipinjam) {
                Buku sementara = d.data[j];
                d.data[j] = d.data[j + 1];
                d.data[j + 1] = sementara;
            }
        }
    }
}

void urutkanJudul(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        for (int j = 0; j < d.n - i - 1; j++) {
            if (d.data[j].judul > d.data[j + 1].judul) {
                Buku sementara = d.data[j];
                d.data[j] = d.data[j + 1];
                d.data[j + 1] = sementara;
            }
        }
    }
}


void cariJudul(const DaftarBuku& d, const string& kata) {
    string kataCari = kata;
    bool ditemukan = false;

    for (char& c : kataCari) {
        c = static_cast<char>(
            tolower(static_cast<unsigned char>(c))
        );
    }

    for (int i = 0; i < d.n; i++) {
        string judul = d.data[i].judul;

        for (char& c : judul) {
            c = static_cast<char>(
                tolower(static_cast<unsigned char>(c))
            );
        }

        if (judul.find(kataCari) != string::npos) {
            cout << "Kode    : " << d.data[i].kode << endl;
            cout << "Judul   : " << d.data[i].judul << endl;
            cout << "Penulis : " << d.data[i].penulis << endl;
            cout << "Stok    : " << d.data[i].stok << endl;
            cout << "------------------------\n";

            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Buku tidak ditemukan." << endl;
    }
}


int binarySearchKode(const Buku arr[], int kiri,
                     int kanan, const string& kode) {

    if (kiri > kanan) {
        return -1;
    }

    int tengah = kiri + (kanan - kiri) / 2;

    if (arr[tengah].kode == kode) {
        return tengah;
    }

    if (kode < arr[tengah].kode) {
        return binarySearchKode(arr, kiri,
                               tengah - 1, kode);
    }

    return binarySearchKode(arr, tengah + 1,
                           kanan, kode);
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    urutkanKode(d);

    int posisi = binarySearchKode(
        d.data, 0, d.n - 1, kode
    );

    if (posisi == -1) {
        return nullptr;
    }

    return &d.data[posisi];
}
