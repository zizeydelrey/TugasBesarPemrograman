// transaksi.cpp - modul transaksi (Mahasiswa B)
#include <iostream>
#include <iomanip>
#include "sipus.h"
using namespace std;

// ---------- Array dinamis transaksi ----------
static void perbesar(DaftarTransaksi& t) {
    int kapasitasBaru = (t.kapasitas == 0) ? 4 : t.kapasitas * 2;
    Transaksi* arrayBaru = new Transaksi[kapasitasBaru];
    for (int i = 0; i < t.n; ++i) {
        arrayBaru[i] = t.data[i];
    }
    delete[] t.data;
    t.data = arrayBaru;
    t.kapasitas = kapasitasBaru;
}

void inisialisasi(DaftarTransaksi& t, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    if (kapasitasAwal > 4) kapasitasAwal = 4;   // aturan: kapasitas AWAL maks. 4
    t.data = new Transaksi[kapasitasAwal];
    t.n = 0;
    t.kapasitas = kapasitasAwal;
}

bool tambahTransaksi(DaftarTransaksi& t, const Transaksi& tr) {
    if (t.n == t.kapasitas) {
        perbesar(t);
    }
    t.data[t.n] = tr;
    t.n++;
    return true;
}

void bebaskan(DaftarTransaksi& t) {
    delete[] t.data;
    t.data = nullptr;
    t.n = 0;
    t.kapasitas = 0;
}

// ---------- Tanggal ----------
static bool kabisat(int th) {
    return (th % 4 == 0 && th % 100 != 0) || (th % 400 == 0);
}

static int hariDalamBulan(int bln, int th) {
    const int h[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bln == 2 && kabisat(th)) return 29;
    return h[bln - 1];
}

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1 || t.bulan < 1 || t.bulan > 12) return false;
    return t.hari >= 1 && t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

// Mengubah tanggal menjadi "nomor hari" sejak 1/1/0001
static int hariKeAngka(const Tanggal& t) {
    int total = 0;
    for (int y = 1; y < t.tahun; ++y) {
        total += kabisat(y) ? 366 : 365;
    }
    for (int m = 1; m < t.bulan; ++m) {
        total += hariDalamBulan(m, t.tahun);
    }
    return total + t.hari;
}

// Selisih = nomor hari akhir - nomor hari awal
int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return hariKeAngka(akhir) - hariKeAngka(awal);
}

// ---------- Fungsi rekursif (F8) ----------
// total = denda transaksi pertama + total sisanya
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;                                    // basis
    return arr[0].denda + totalDendaRekursif(arr + 1, n - 1); // rekursi
}

static string teksTanggal(const Tanggal& t) {
    string h = to_string(t.hari);
    string b = to_string(t.bulan);
    if (h.size() < 2) h = "0" + h;
    if (b.size() < 2) b = "0" + b;
    return h + "/" + b + "/" + to_string(t.tahun);
}

// Mencetak satu baris bila milik anggota itu; mengembalikan jumlah baris tercetak
static int riwayatRek(const Transaksi arr[], int n, const string& idAg) {
    if (n <= 0) return 0;                                    // basis
    int ini = 0;
    if (arr[0].idAnggota == idAg) {
        cout << left << setw(6)  << arr[0].nomor
             << setw(10) << arr[0].kodeBuku
             << setw(13) << teksTanggal(arr[0].tglPinjam)
             << setw(11) << (arr[0].selesai ? "Kembali" : "Dipinjam")
             << arr[0].denda << endl;
        ini = 1;
    }
    return ini + riwayatRek(arr + 1, n - 1, idAg);           // rekursi
}

void riwayatAnggota(const Transaksi arr[], int n, const string& idAg) {
    cout << "\nRiwayat transaksi " << idAg << endl;
    cout << left << setw(6) << "No" << setw(10) << "Buku"
         << setw(13) << "Tgl Pinjam" << setw(11) << "Status" << "Denda" << endl;
    cout << string(46, '-') << endl;
    if (riwayatRek(arr, n, idAg) == 0) {
        cout << "(tidak ada riwayat)" << endl;
    }
}

// ---------- Pembantu untuk hapus buku ----------
bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kode) {
    for (int i = 0; i < t.n; ++i) {
        if (t.data[i].kodeBuku == kode && !t.data[i].selesai) {
            return true;
        }
    }
    return false;
}