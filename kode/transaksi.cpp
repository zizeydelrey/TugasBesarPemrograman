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

// ---------- Peminjaman dan pengembalian (F3, F4) ----------

// Mengembalikan denda; hariTelat adalah parameter keluaran
int hitungDenda(const Tanggal& pinjam, const Tanggal& kembali, int& hariTelat) {
    int lama = selisihHari(pinjam, kembali);
    hariTelat = (lama > LAMA_PINJAM) ? lama - LAMA_PINJAM : 0;
    return hariTelat * DENDA_HARIAN;
}

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) return false;

    Anggota* ag = cariAnggota(a, idAg);                  // 1. anggota ada?
    if (ag == nullptr) return false;
    Buku* bk = cariKode(b, kodeBk);                      // 2. buku ada?
    if (bk == nullptr) return false;
    if (bk->stok <= 0) return false;                     // 3. stok masih ada?
    if (ag->sedangPinjam >= MAKS_PINJAM) return false;   // 4. belum 3 buku?

    Transaksi tr;
    tr.nomor = t.n + 1;
    tr.idAnggota = idAg;
    tr.kodeBuku = kodeBk;
    tr.tglPinjam = tgl;
    tr.tglKembali = {0, 0, 0};
    tr.selesai = false;
    tr.denda = 0;
    if (!tambahTransaksi(t, tr)) return false;

    // Tiga hal sekaligus, lewat pointer
    bk->stok--;
    bk->totalDipinjam++;
    ag->sedangPinjam++;
    return true;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) return false;

    // Cari transaksi berdasarkan nomor
    Transaksi* tr = nullptr;
    for (int i = 0; i < t.n; ++i) {
        if (t.data[i].nomor == nomor) {
            tr = &t.data[i];
            break;
        }
    }
    if (tr == nullptr || tr->selesai) return false;         // tidak ada / sudah kembali
    if (selisihHari(tr->tglPinjam, tgl) < 0) return false;  // kembali sebelum pinjam

    // Hitung denda, lalu tutup transaksi
    int hariTelat = 0;
    tr->denda = hitungDenda(tr->tglPinjam, tgl, hariTelat);
    tr->tglKembali = tgl;
    tr->selesai = true;

    // Kembalikan stok buku dan kurangi pinjaman anggota
    Buku* bk = cariKode(b, tr->kodeBuku);
    if (bk != nullptr) bk->stok++;
    Anggota* ag = cariAnggota(a, tr->idAnggota);
    if (ag != nullptr && ag->sedangPinjam > 0) ag->sedangPinjam--;
    return true;
}

// ---------- Laporan (F7) ----------

// Mengisi rekap[kategori][bulan-1] dengan jumlah peminjaman
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN]) {
    // 1. Kosongkan tabel dulu
    for (int i = 0; i < JML_KATEGORI; ++i) {
        for (int j = 0; j < JML_BULAN; ++j) {
            rekap[i][j] = 0;
        }
    }

    // 2. Tiap transaksi menambah 1 di sel (kategori buku, bulan pinjam)
    for (int i = 0; i < t.n; ++i) {
        int bln = t.data[i].tglPinjam.bulan;
        if (bln < 1 || bln > JML_BULAN) continue;

        for (int k = 0; k < b.n; ++k) {                  // cari buku manual
            if (b.data[k].kode == t.data[i].kodeBuku) {
                int kat = b.data[k].kategori;
                if (kat >= 0 && kat < JML_KATEGORI) {
                    rekap[kat][bln - 1]++;
                }
                break;
            }
        }
    }
}

// Menampilkan tabel rekap lengkap dengan total baris dan total kolom
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    const string bulan[JML_BULAN] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
                                     "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};
    int totalKolom[JML_BULAN] = {0};
    int totalSemua = 0;
    const int lebarGaris = 14 + 4 * JML_BULAN + 7;

    cout << "\nREKAP PEMINJAMAN\n";
    cout << left << setw(14) << "Kategori";
    for (int j = 0; j < JML_BULAN; ++j) {
        cout << right << setw(4) << bulan[j];
    }
    cout << right << setw(7) << "Total" << endl;
    cout << string(lebarGaris, '-') << endl;

    // Perulangan bersarang: baris = kategori, kolom = bulan
    for (int i = 0; i < JML_KATEGORI; ++i) {
        int totalBaris = 0;
        cout << left << setw(14) << namaKategori[i];
        for (int j = 0; j < JML_BULAN; ++j) {
            cout << right << setw(4) << rekap[i][j];
            totalBaris += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }
        cout << right << setw(7) << totalBaris << endl;
        totalSemua += totalBaris;
    }

    cout << string(lebarGaris, '-') << endl;
    cout << left << setw(14) << "Total";
    for (int j = 0; j < JML_BULAN; ++j) {
        cout << right << setw(4) << totalKolom[j];
    }
    cout << right << setw(7) << totalSemua << endl;

    int top = kategoriTerpopuler(rekap);
    if (top >= 0) {
        cout << ">> Kategori terpopuler: " << namaKategori[top] << endl;
    } else {
        cout << ">> Belum ada data peminjaman." << endl;
    }
}

// Mengembalikan nomor kategori dengan total peminjaman terbesar.
// Mengembalikan -1 jika belum ada peminjaman sama sekali.
int kategoriTerpopuler(const int rekap[][JML_BULAN]) {
    int terbaik = -1;
    int totalTerbaik = 0;

    for (int i = 0; i < JML_KATEGORI; ++i) {
        int total = 0;
        for (int j = 0; j < JML_BULAN; ++j) {
            total += rekap[i][j];
        }
        if (total > totalTerbaik) {
            totalTerbaik = total;
            terbaik = i;
        }
    }
    return terbaik;
}

