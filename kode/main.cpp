
#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

bool inputAngka(const string& pesan, int& angka) {
    string teks;
    cout << pesan;

    if (!getline(cin, teks)) {
        return false;
    }

    istringstream input(teks);
    char sisa;

    return (input >> angka) && !(input >> sisa);
}

bool inputTanggal(Tanggal& t) {
    if (!inputAngka("Hari  : ", t.hari))
        return false;

    if (!inputAngka("Bulan : ", t.bulan))
        return false;

    if (!inputAngka("Tahun : ", t.tahun))
        return false;

    return tanggalValid(t);
}

bool inputBuku(Buku& b) {
    cout << "Judul buku : ";
    getline(cin, b.judul);

    cout << "Penulis    : ";
    getline(cin, b.penulis);

    cout << "\nKategori:\n";
    cout << "0. Pemrograman\n";
    cout << "1. Basis Data\n";
    cout << "2. Jaringan\n";
    cout << "3. Matematika\n";
    cout << "4. Umum\n";

    if (!inputAngka("Kategori   : ", b.kategori))
        return false;

    if (!inputAngka("Tahun      : ", b.tahun))
        return false;

    if (!inputAngka("Stok       : ", b.stok))
        return false;

    return true;
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    inisialisasi(buku, 4);
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    int pilihan = -1;

    do {
        cout << "\n====================================\n";
        cout << "    SiPus - SISTEM PERPUSTAKAAN\n";
        cout << "           KELOMPOK 03\n";
        cout << "====================================\n";

        cout << "\n--- PENGELOLAAN BUKU ---\n";
        cout << "1. Tambah Buku\n";
        cout << "2. Ubah Buku\n";
        cout << "3. Hapus Buku\n";
        cout << "4. Tampilkan Buku\n";

        cout << "\n--- PENCARIAN DAN PENGURUTAN ---\n";
        cout << "5. Cari Berdasarkan Judul\n";
        cout << "6. Cari Berdasarkan Kode\n";
        cout << "7. Urutkan Berdasarkan Kode\n";
        cout << "8. Urutkan Berdasarkan Judul\n";
        cout << "9. Urutkan Jumlah Dipinjam\n";

        cout << "\n--- PENGELOLAAN ANGGOTA ---\n";
        cout << "10. Tambah Anggota\n";
        cout << "11. Ubah Anggota\n";
        cout << "12. Tampilkan Anggota\n";

        cout << "\n--- TRANSAKSI DAN LAPORAN ---\n";
        cout << "13. Peminjaman Buku\n";
        cout << "14. Pengembalian Buku\n";
        cout << "15. Riwayat Transaksi Anggota\n";
        cout << "16. Total Denda\n";
        cout << "17. Rekap Bulanan\n";

        cout << "\n0. Keluar\n";
        cout << "====================================\n";

        if (!inputAngka("Pilihan: ", pilihan)) {
            if (!cin) break;

            cout << "Masukkan angka yang valid!\n";
            pilihan = -1;
            continue;
        }

        switch (pilihan) {

            case 1: {
                Buku b{};

                cout << "Kode buku (BK-001): ";
                getline(cin, b.kode);

                if (inputBuku(b) &&
                    tambahBuku(buku, b)) {
                    cout << "Buku berhasil ditambahkan!\n";
                } else {
                    cout << "Data buku tidak valid atau duplikat!\n";
                }
                break;
            }

            case 2: {
                string kode;

                cout << "Kode buku yang diubah: ";
                getline(cin, kode);

                Buku* hasil = cariKode(buku, kode);

                if (hasil == nullptr) {
                    cout << "Buku tidak ditemukan!\n";
                    break;
                }

                Buku b = *hasil;

                if (inputBuku(b) &&
                    ubahBuku(buku, kode, b)) {
                    cout << "Buku berhasil diubah!\n";
                } else {
                    cout << "Buku gagal diubah!\n";
                }
                break;
            }

            case 3: {
                string kode;

                cout << "Kode buku yang dihapus: ";
                getline(cin, kode);

                if (bukuSedangDipinjam(transaksi, kode)) {
                    cout << "Buku tidak dapat dihapus karena sedang dipinjam!\n";
                    break;
                }

                if (hapusBuku(buku, kode)) {
                    cout << "Buku berhasil dihapus!\n";
                } else {
                    cout << "Buku gagal dihapus!\n";
                }
                break;
            }

            case 4:
                tampilBuku(buku);
                break;

            case 5: {
                string kata;

                cout << "Masukkan judul: ";
                getline(cin, kata);

                if (kata.find_first_not_of(" \t")
                    == string::npos) {
                    cout << "Judul tidak boleh kosong!\n";
                } else {
                    cariJudul(buku, kata);
                }
                break;
            }

            case 6: {
                string kode;

                cout << "Masukkan kode buku: ";
                getline(cin, kode);

                Buku* hasil = cariKode(buku, kode);

                if (hasil != nullptr) {
                    cout << "Buku ditemukan!\n";
                    cout << "Kode    : " << hasil->kode << endl;
                    cout << "Judul   : " << hasil->judul << endl;
                    cout << "Penulis : " << hasil->penulis << endl;
                    cout << "Stok    : " << hasil->stok << endl;
                } else {
                    cout << "Buku tidak ditemukan!\n";
                }
                break;
            }

            case 7:
                urutkanKode(buku);
                tampilBuku(buku);
                break;

            case 8:
                urutkanJudul(buku);
                tampilBuku(buku);
                break;

            case 9:
                urutkanJumlahDipinjam(buku);
                tampilBuku(buku);
                break;

            case 10: {
                Anggota a{};

                cout << "ID anggota (AG-001): ";
                getline(cin, a.id);

                cout << "Nama anggota: ";
                getline(cin, a.nama);

                cout << "Program studi: ";
                getline(cin, a.prodi);

                if (tambahAnggota(anggota, a)) {
                    cout << "Anggota berhasil ditambahkan!\n";
                } else {
                    cout << "Data anggota tidak valid atau duplikat!\n";
                }
                break;
            }

            case 11: {
                string id;

                cout << "ID anggota yang diubah: ";
                getline(cin, id);

                Anggota* hasil = cariAnggota(anggota, id);

                if (hasil == nullptr) {
                    cout << "Anggota tidak ditemukan!\n";
                    break;
                }

                Anggota a = *hasil;

                cout << "Nama baru: ";
                getline(cin, a.nama);

                cout << "Program studi baru: ";
                getline(cin, a.prodi);

                if (ubahAnggota(anggota, id, a)) {
                    cout << "Anggota berhasil diubah!\n";
                } else {
                    cout << "Anggota gagal diubah!\n";
                }
                break;
            }

            case 12:
                tampilAnggota(anggota);
                break;

            case 13: {
                string id, kode;
                Tanggal t{};

                cout << "ID anggota: ";
                getline(cin, id);

                cout << "Kode buku: ";
                getline(cin, kode);

                cout << "Tanggal peminjaman:\n";

                if (!inputTanggal(t)) {
                    cout << "Tanggal tidak valid!\n";
                    break;
                }

                if (pinjamBuku(transaksi, buku, anggota,
                               id, kode, t)) {
                    cout << "Peminjaman berhasil!\n";
                    cout << "Nomor transaksi: "
                         << transaksi.data[transaksi.n - 1].nomor
                         << endl;
                } else {
                    cout << "Peminjaman gagal! Periksa anggota, buku, stok, dan batas pinjaman.\n";
                }
                break;
            }

            case 14: {
                int nomor;
                Tanggal t{};

                if (!inputAngka("Nomor transaksi: ", nomor)) {
                    cout << "Nomor tidak valid!\n";
                    break;
                }

                cout << "Tanggal pengembalian:\n";

                if (!inputTanggal(t)) {
                    cout << "Tanggal tidak valid!\n";
                    break;
                }

                if (kembalikanBuku(transaksi, buku,
                                   anggota, nomor, t)) {

                    cout << "Pengembalian berhasil!\n";

                    for (int i = 0; i < transaksi.n; i++) {
                        if (transaksi.data[i].nomor == nomor) {
                            cout << "Denda: Rp"
                                 << transaksi.data[i].denda
                                 << endl;
                            break;
                        }
                    }

                } else {
                    cout << "Pengembalian gagal!\n";
                }
                break;
            }

            case 15: {
                string id;

                cout << "ID anggota: ";
                getline(cin, id);

                riwayatAnggota(transaksi.data,
                               transaksi.n, id);
                break;
            }

            case 16:
                cout << "Total denda: Rp"
                     << totalDendaRekursif(transaksi.data,
                                         transaksi.n)
                     << endl;
                break;

            case 17: {
    int rekap[JML_KATEGORI][JML_BULAN] = {};

    string namaKategori[JML_KATEGORI] = {
        "Pemrograman",
        "Basis Data",
        "Jaringan",
        "Matematika",
        "Umum"
    };

    isiRekap(transaksi, buku, rekap);
    tampilRekap(rekap, namaKategori);

    int populer = kategoriTerpopuler(rekap);

    if (populer != -1) {
        cout << "Kategori terpopuler: "
             << namaKategori[populer] << endl;
    } else {
        cout << "Belum ada transaksi peminjaman.\n";
    }

    break;
}

            case 0:
                cout << "Terima kasih!\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0 && cin);

    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);

    return 0;
}
