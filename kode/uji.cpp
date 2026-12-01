
#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

int lulus = 0;
int gagal = 0;

void cek(bool kondisi, const string& nama) {
    if (kondisi) {
        cout << "[LULUS] " << nama << endl;
        lulus++;
    } else {
        cout << "[GAGAL] " << nama << endl;
        gagal++;
    }
}

int main() {

    cout << "====================================\n";
    cout << "     PENGUJIAN SIPUS KELOMPOK 03\n";
    cout << "====================================\n";

    // PENGUJIAN MAHASISWA A

    cout << "\n===== MODUL BUKU =====\n";

    DaftarBuku d;
    inisialisasi(d, 2);

    // Uji 1
    cek(d.n == 0 && d.kapasitas == 2
        && d.data != nullptr,
        "Inisialisasi memori");

    // Uji 2
    cek(tambahBuku(d, {
        "BK-003", "Struktur Data", "Wati",
        0, 2023, 3, 0
    }), "Tambah buku pertama");

    // Uji 3
    cek(tambahBuku(d, {
        "BK-001", "Algoritma", "Budi",
        0, 2024, 5, 0
    }), "Tambah buku kedua");

    // Uji 4
    bool tambahKetiga = tambahBuku(d, {
        "BK-002", "Basis Data", "Sari",
        1, 2022, 2, 0
    });

    cek(tambahKetiga && d.n == 3
        && d.kapasitas >= 3,
        "Pembesaran kapasitas array");

    // Uji 5
    cek(!tambahBuku(d, {
        "BK-001", "Buku Baru", "Andi",
        0, 2025, 4, 0
    }), "Kode duplikat ditolak");

    // Uji 6
    cek(!tambahBuku(d, {
        "ABC", "Matematika", "Andi",
        3, 2025, 5, 0
    }), "Format kode salah ditolak");

    // Uji 7
    cek(!tambahBuku(d, {
        "BK-004", "Matematika", "Andi",
        3, 2025, -5, 0
    }), "Stok negatif ditolak");

    // Uji 8
    urutkanKode(d);

    cek(d.n == 3 &&
        d.data[0].kode == "BK-001" &&
        d.data[1].kode == "BK-002" &&
        d.data[2].kode == "BK-003",
        "Pengurutan berdasarkan kode");

    // Uji 9
    cek(binarySearchKode(
        d.data, 0, d.n - 1, "BK-002"
    ) == 1, "Binary Search ditemukan");

    // Uji 10
    cek(binarySearchKode(
        d.data, 0, d.n - 1, "BK-999"
    ) == -1, "Binary Search tidak ditemukan");

    // Uji 11
    Buku dataBaru = {
        "BK-001", "Algoritma Dasar", "Budi",
        0, 2025, 10, 0
    };

    bool diubah = ubahBuku(d, "BK-001", dataBaru);
    Buku* hasil = cariKode(d, "BK-001");

    cek(diubah && hasil != nullptr &&
        hasil->judul == "Algoritma Dasar" &&
        hasil->stok == 10,
        "Ubah data buku");

    // Uji 12
    ostringstream output;
    streambuf* lama = cout.rdbuf(output.rdbuf());

    cariJudul(d, "DATA");

    cout.rdbuf(lama);

    cek(output.str().find("Basis Data")
        != string::npos &&
        output.str().find("Struktur Data")
        != string::npos,
        "Pencarian judul tidak peka huruf");

    // Uji 13
    bool dihapus = hapusBuku(d, "BK-002");

    cek(dihapus && d.n == 2 &&
        cariKode(d, "BK-002") == nullptr,
        "Hapus buku");

    // Uji 14
    cek(!hapusBuku(d, "BK-999"),
        "Hapus buku tidak ditemukan");

    // Uji 15
    bebaskan(d);

    cek(d.data == nullptr &&
        d.n == 0 && d.kapasitas == 0,
        "Pembebasan memori");

    // PENGUJIAN GABUNGAN A DAN B

    cout << "\n===== INTEGRASI MODUL A DAN B =====\n";

    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    inisialisasi(buku, 2);
    inisialisasi(anggota, 2);
    inisialisasi(transaksi, 2);

    // Uji 16
    cek(anggota.n == 0 &&
        anggota.data != nullptr,
        "Inisialisasi memori anggota");

    // Uji 17
    cek(transaksi.n == 0 &&
        transaksi.data != nullptr,
        "Inisialisasi memori transaksi");

    // Uji 18
    cek(tambahBuku(buku, {
        "BK-001", "Algoritma Pemrograman",
        "Andi", 0, 2025, 5, 0
    }), "Tambah buku integrasi");

    // Uji 19
    Anggota a{};
    a.id = "AG-001";
    a.nama = "Budi";
    a.prodi = "Teknologi Informasi";

    cek(tambahAnggota(anggota, a),
        "Tambah anggota");

    // Uji 20
    cek(!tambahAnggota(anggota, a),
        "ID anggota duplikat ditolak");

    // Uji 21
    cek(cariAnggota(anggota, "AG-001")
        != nullptr,
        "Pencarian anggota");

    // Uji 22
    Tanggal pinjam{};
    pinjam.hari = 20;
    pinjam.bulan = 11;
    pinjam.tahun = 2026;

    cek(pinjamBuku(transaksi, buku, anggota,
                   "AG-001", "BK-001", pinjam),
        "Peminjaman buku");

    // Uji 23
    Buku* b = cariKode(buku, "BK-001");

    cek(b != nullptr && b->stok == 4,
        "Stok berkurang setelah peminjaman");

    // Uji 24
    cek(bukuSedangDipinjam(transaksi, "BK-001"),
        "Deteksi buku sedang dipinjam");

    // Uji 25
    cek(!pinjamBuku(transaksi, buku, anggota,
                    "AG-999", "BK-001", pinjam),
        "Anggota tidak terdaftar ditolak");

    // Uji 26
    cek(!pinjamBuku(transaksi, buku, anggota,
                    "AG-001", "BK-999", pinjam),
        "Buku tidak terdaftar ditolak");

    // Uji 27
    Tanggal kembali{};
    kembali.hari = 30;
    kembali.bulan = 11;
    kembali.tahun = 2026;

    cek(kembalikanBuku(transaksi, buku,
                      anggota, 1, kembali),
        "Pengembalian buku");

    // Uji 28
    b = cariKode(buku, "BK-001");

    cek(b != nullptr && b->stok == 5,
        "Stok kembali setelah pengembalian");

    // Uji 29
    cek(transaksi.n > 0 &&
        transaksi.data[0].denda == 3000,
        "Denda keterlambatan Rp3000");

    // Uji 30
    cek(totalDendaRekursif(transaksi.data,
                         transaksi.n) == 3000,
        "Total denda rekursif");

    // Uji 31
    cek(!bukuSedangDipinjam(transaksi, "BK-001"),
        "Buku tidak lagi dipinjam");

    // Uji 32
    int rekap[JML_KATEGORI][JML_BULAN] = {};

    isiRekap(transaksi, buku, rekap);

    cek(rekap[0][10] == 1,
        "Rekap bulan November");

    // Uji 33
    cek(kategoriTerpopuler(rekap) == 0,
        "Kategori terpopuler");

    // Uji 34
    cek(tambahBuku(buku, {
        "BK-002", "Dasar Basis Data",
        "Rina", 1, 2025, 0, 0
    }), "Tambah buku stok nol");

    // Uji 35
    cek(!pinjamBuku(transaksi, buku, anggota,
                    "AG-001", "BK-002", pinjam),
        "Peminjaman stok habis ditolak");

    // Uji 36
    bool p1 = pinjamBuku(transaksi, buku,
                        anggota, "AG-001",
                        "BK-001", pinjam);

    bool p2 = pinjamBuku(transaksi, buku,
                        anggota, "AG-001",
                        "BK-001", pinjam);

    bool p3 = pinjamBuku(transaksi, buku,
                        anggota, "AG-001",
                        "BK-001", pinjam);

    cek(p1 && p2 && p3,
        "Tiga peminjaman aktif berhasil");

    // Uji 37
    cek(!pinjamBuku(transaksi, buku, anggota,
                    "AG-001", "BK-001", pinjam),
        "Batas maksimal peminjaman");

    // Uji 38
    urutkanJudul(buku);

    cek(buku.n == 2 &&
        buku.data[0].judul == "Algoritma Pemrograman" &&
        buku.data[1].judul == "Dasar Basis Data",
        "Pengurutan berdasarkan judul");

    // Uji 39
    urutkanJumlahDipinjam(buku);

    cek(buku.n == 2 &&
        buku.data[0].totalDipinjam == 4 &&
        buku.data[1].totalDipinjam == 0,
        "Pengurutan jumlah dipinjam");

    // Uji 40
    isiRekap(transaksi, buku, rekap);

    cek(rekap[0][10] == 4 &&
        rekap[1][10] == 0,
        "Rekap beberapa transaksi");

    // Uji 41
    bebaskan(buku);

    cek(buku.data == nullptr,
        "Pembebasan memori buku gabungan");

    // Uji 42
    bebaskan(anggota);

    cek(anggota.data == nullptr,
        "Pembebasan memori anggota");

    // Uji 43
    bebaskan(transaksi);

    cek(transaksi.data == nullptr,
        "Pembebasan memori transaksi");

    cout << "\n====================================\n";
    cout << "       HASIL PENGUJIAN AKHIR\n";
    cout << "====================================\n";
    cout << "Total pengujian : " << lulus + gagal << endl;
    cout << "Total lulus     : " << lulus << endl;
    cout << "Total gagal     : " << gagal << endl;
    cout << "====================================\n";

    return gagal == 0 ? 0 : 1;
}
