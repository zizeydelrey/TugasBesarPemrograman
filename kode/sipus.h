#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

// KONSTANTA
const int JML_KATEGORI = 5;
const int JML_BULAN = 12;
const int MAKS_PINJAM = 3;
const int LAMA_PINJAM = 7;
const int DENDA_HARIAN = 1000;

// STRUKTUR DATA
struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

struct Buku {
    string kode;
    string judul;
    string penulis;
    int kategori;
    int tahun;
    int stok;
    int totalDipinjam;
};

struct Anggota {
    string id;
    string nama;
    string prodi;
    int sedangPinjam;
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;
    bool selesai;
    int denda;
};

// ARRAY DINAMIS
struct DaftarBuku {
    Buku* data;
    int n;
    int kapasitas;
};

struct DaftarAnggota {
    Anggota* data;
    int n;
    int kapasitas;
};

struct DaftarTransaksi {
    Transaksi* data;
    int n;
    int kapasitas;
};

// ==========================================
// MAHASISWA A
// ==========================================

// Memori dinamis buku
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void perbesarKapasitas(DaftarBuku& d);
void bebaskan(DaftarBuku& d);

// F1 - Pengelolaan buku
bool tambahBuku(DaftarBuku& d, const Buku& b);

bool ubahBuku(DaftarBuku& d, const string& kode,
              const Buku& b);

bool hapusBuku(DaftarBuku& d, const string& kode);

void tampilBuku(const DaftarBuku& d);

// F5 - Pencarian buku
Buku* cariKode(DaftarBuku& d, const string& kode);

void cariJudul(const DaftarBuku& d,
               const string& kata);

int binarySearchKode(const Buku arr[], int kiri,
                     int kanan, const string& kode);

// F6 - Pengurutan buku
void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanJumlahDipinjam(DaftarBuku& d);

// ==========================================
// MAHASISWA B
// ==========================================

// Memori dinamis anggota
void inisialisasi(DaftarAnggota& d,
                  int kapasitasAwal);

void bebaskan(DaftarAnggota& d);

// F2 - Pengelolaan anggota
bool idAnggotaValid(const string& id);

bool tambahAnggota(DaftarAnggota& d,
                   const Anggota& a);

bool ubahAnggota(DaftarAnggota& d,
                 const string& id,
                 const Anggota& baru);

void tampilAnggota(const DaftarAnggota& d);

Anggota* cariAnggota(DaftarAnggota& d,
                     const string& id);

// Memori dinamis transaksi
void inisialisasi(DaftarTransaksi& t,
                  int kapasitasAwal);

void bebaskan(DaftarTransaksi& t);

bool tambahTransaksi(DaftarTransaksi& t,
                     const Transaksi& tr);

// F3 - Peminjaman buku
bool pinjamBuku(DaftarTransaksi& t,
                DaftarBuku& b,
                DaftarAnggota& a,
                const string& idAg,
                const string& kodeBk,
                const Tanggal& tgl);

// F4 - Pengembalian buku
bool kembalikanBuku(DaftarTransaksi& t,
                    DaftarBuku& b,
                    DaftarAnggota& a,
                    int nomor,
                    const Tanggal& tgl);

// Validasi tanggal
bool tanggalValid(const Tanggal& t);

int selisihHari(const Tanggal& awal,
                const Tanggal& akhir);

// F7 - Rekap bulanan
void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b,
              int rekap[][JML_BULAN]);

void tampilRekap(
    const int rekap[][JML_BULAN],
    const string namaKategori[]
);

int kategoriTerpopuler(
    const int rekap[][JML_BULAN]
);

// F8 - Denda dan riwayat transaksi
int hitungDenda(const Tanggal& pinjam,
                const Tanggal& kembali,
                int& hariTelat);

int totalDendaRekursif(const Transaksi arr[],
                      int n);

void riwayatAnggota(const Transaksi arr[],
                    int n,
                    const string& idAg);

bool bukuSedangDipinjam(const DaftarTransaksi& t,
                        const string& kode);

#endif