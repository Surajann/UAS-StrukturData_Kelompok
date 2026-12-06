#ifndef BOOKING_RIWAYAT_H
#define BOOKING_RIWAYAT_H

#include "nusantara_data.h"
#include <list>

struct TransaksiBooking {
    int idBooking;
    string namaPemesan;
    vector<PaketWisata> item;
    long long totalBayar;
};

// Hash Table Manual (Chaining) untuk Riwayat Pemesanan
class HashRiwayat {
private:
    static const int SIZE = 10;
    list<TransaksiBooking> table[SIZE];
    int autoId = 1001;

    int hashFunc(int id) const {
        int h = id % SIZE;
        return (h < 0) ? h + SIZE : h;
    }

public:
    int simpan(const string& nama, const vector<PaketWisata>& item, long long total) {
        int id = autoId++;
        table[hashFunc(id)].push_back({id, nama, item, total});
        return id;
    }

    const TransaksiBooking* cari(int id) const {
        for (const auto& trx : table[hashFunc(id)]) {
            if (trx.idBooking == id) return &trx;
        }
        return nullptr;
    }
};

// Menu Fitur 4: Keranjang Booking (Array/Vector) & Riwayat Pemesanan (Hash)
inline void menuBookingDanRiwayat(const vector<PaketWisata>& daftarPaket) {
    static PaketWisata keranjang[50]; // Array statis untuk keranjang itinerary
    static int jumlahItem = 0;
    static HashRiwayat riwayat;

    int pil;
    do {
        cout << "\n=== KERANJANG BOOKING & RIWAYAT ===" << endl;
        cout << "1. Tambah Paket ke Itinerary\n"
             << "2. Hapus Paket dari Itinerary\n"
             << "3. Lihat Keranjang & Checkout\n"
             << "4. Cek Riwayat Pemesanan (ID Booking)\n"
             << "0. Kembali\nPilih: ";
        if (!(cin >> pil)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pil = -1;
        }

        if (pil == 1) {
            cetakDaftarPaket(daftarPaket);
            int id;
            cout << "Masukkan ID Paket: ";
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Input ID tidak valid.\n";
                continue;
            }

            bool ketemu = false;
            for (const auto& p : daftarPaket) {
                if (p.id == id) {
                    if (jumlahItem < 50) {
                        keranjang[jumlahItem++] = p;
                        cout << "Paket \"" << p.nama << "\" ditambahkan ke keranjang.\n";
                    } else {
                        cout << "Keranjang penuh!\n";
                    }
                    ketemu = true;
                    break;
                }
            }
            if (!ketemu) cout << "ID Paket tidak ditemukan.\n";

        } else if (pil == 2) {
            if (jumlahItem == 0) {
                cout << "Keranjang masih kosong.\n";
                continue;
            }
            cout << "\n--- Daftar Itinerary Anda ---\n";
            for (int i = 0; i < jumlahItem; i++) {
                cout << i + 1 << ". [" << keranjang[i].id << "] "
                     << keranjang[i].nama << " - Rp " << formatRupiah(keranjang[i].harga) << endl;
            }
            int id;
            cout << "Masukkan ID Paket yang ingin dihapus: ";
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Input ID tidak valid.\n";
                continue;
            }

            bool terhapus = false;
            for (int i = 0; i < jumlahItem; i++) {
                if (keranjang[i].id == id) {
                    for (int j = i; j < jumlahItem - 1; j++) {
                        keranjang[j] = keranjang[j + 1]; // Geser elemen array
                    }
                    jumlahItem--;
                    terhapus = true;
                    cout << "Paket berhasil dihapus dari keranjang.\n";
                    break;
                }
            }
            if (!terhapus) cout << "Paket tidak ada di keranjang.\n";

        } else if (pil == 3) {
            if (jumlahItem == 0) {
                cout << "Keranjang masih kosong.\n";
                continue;
            }
            long long total = 0;
            cout << "\n--- Daftar Itinerary Anda ---\n";
            for (int i = 0; i < jumlahItem; i++) {
                cout << i + 1 << ". [" << keranjang[i].id << "] "
                     << keranjang[i].nama << " - Rp " << formatRupiah(keranjang[i].harga) << endl;
                total += keranjang[i].harga;
            }
            cout << "Total Biaya: Rp " << formatRupiah(total) << endl;

            char lanjut;
            cout << "Konfirmasi checkout sekarang? (y/n): ";
            cin >> lanjut;
            cin.ignore(10000, '\n');
            if (lanjut == 'y' || lanjut == 'Y') {
                string nama;
                cout << "Masukkan Nama Pemesan: ";
                getline(cin, nama);

                vector<PaketWisata> itemCheckout(keranjang, keranjang + jumlahItem);
                int idBaru = riwayat.simpan(nama, itemCheckout, total);
                jumlahItem = 0; // Kosongkan keranjang

                cout << "Checkout berhasil! ID Booking Anda: " << idBaru << endl;
            }

        } else if (pil == 4) {
            int idCari;
            cout << "Masukkan ID Booking (contoh: 1001): ";
            if (!(cin >> idCari)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Input ID Booking tidak valid.\n";
                continue;
            }

            const TransaksiBooking* trx = riwayat.cari(idCari);
            if (trx != nullptr) {
                cout << "\n--- Detail Riwayat Booking #" << trx->idBooking << " ---\n";
                cout << "Nama Pemesan : " << trx->namaPemesan << endl;
                cout << "Daftar Paket :\n";
                for (const auto& p : trx->item) {
                    cout << "  - " << p.nama << " (Rp " << formatRupiah(p.harga) << ")\n";
                }
                cout << "Total Bayar  : Rp " << formatRupiah(trx->totalBayar) << endl;
            } else {
                cout << "ID Booking tidak ditemukan.\n";
            }
        } else if (pil != 0) {
            cout << "Pilihan tidak valid!\n";
        }
    } while (pil != 0);
}

#endif