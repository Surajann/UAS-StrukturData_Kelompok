// Fitur 2: Cari Paket Wisata Berdasarkan ID (Hash Table - Separate Chaining)

#ifndef HASH_PAKET_H
#define HASH_PAKET_H

#include "nusantara_data.h"

// Node Linked List untuk menangani collision dengan Separate Chaining
struct NodeHash {
    PaketWisata data;
    NodeHash* next;

    NodeHash(const PaketWisata& p) : data(p), next(nullptr) {}
};

// Implementasi Hash Table Manual (Division Method + Separate Chaining)
class HashTablePaket {
private:
    static const int UKURAN_TABEL = 11; // Bilangan prima agar distribusi bucket merata
    NodeHash* tabel[UKURAN_TABEL];
    int jumlahData;

    // Fungsi Hash (Division Method): h(id) = id mod UKURAN_TABEL
    int fungsiHash(int id) const {
        int indeks = id % UKURAN_TABEL;
        return (indeks < 0) ? indeks + UKURAN_TABEL : indeks;
    }

public:
    HashTablePaket() : jumlahData(0) {
        for (int i = 0; i < UKURAN_TABEL; i++) {
            tabel[i] = nullptr;
        }
    }

    // Mencegah penyalinan langsung agar tidak terjadi double-free pointer
    HashTablePaket(const HashTablePaket&) = delete;
    HashTablePaket& operator=(const HashTablePaket&) = delete;

    // Destruktor untuk membebaskan seluruh node yang dialokasikan
    ~HashTablePaket() {
        for (int i = 0; i < UKURAN_TABEL; i++) {
            NodeHash* curr = tabel[i];
            while (curr != nullptr) {
                NodeHash* hapus = curr;
                curr = curr->next;
                delete hapus;
            }
        }
    }

    // Menambahkan paket ke dalam Hash Table
    void insert(const PaketWisata& paket) {
        int indeks = fungsiHash(paket.id);

        // Cek apakah ID sudah ada; jika ada, perbarui datanya
        NodeHash* curr = tabel[indeks];
        while (curr != nullptr) {
            if (curr->data.id == paket.id) {
                curr->data = paket;
                return;
            }
            curr = curr->next;
        }

        // Sisipkan di akhir chain agar urutan tampil rapi sesuai urutan input
        NodeHash* nodeBaru = new NodeHash(paket);
        if (tabel[indeks] == nullptr) {
            tabel[indeks] = nodeBaru;
        } else {
            NodeHash* tail = tabel[indeks];
            while (tail->next != nullptr) {
                tail = tail->next;
            }
            tail->next = nodeBaru;
        }
        jumlahData++;
    }

    // Mencari paket berdasarkan ID (O(1) rata-rata)
    // Mengembalikan pointer ke PaketWisata jika ditemukan, atau nullptr jika tidak ada
    const PaketWisata* cari(int id, int& indeksBucket, int& jumlahLangkah) const {
        indeksBucket = fungsiHash(id);
        jumlahLangkah = 0;

        NodeHash* curr = tabel[indeksBucket];
        while (curr != nullptr) {
            jumlahLangkah++;
            if (curr->data.id == id) {
                return &(curr->data);
            }
            curr = curr->next;
        }
        return nullptr;
    }

    int getUkuranTabel() const { return UKURAN_TABEL; }
    int getJumlahData() const { return jumlahData; }

    // Menampilkan isi seluruh bucket pada Hash Table beserta informasi collision
    void tampilkanTabel() const {
        cout << "\n===== STRUKTUR HASH TABLE PAKET WISATA =====\n";
        cout << "Fungsi Hash      : h(id) = id % " << UKURAN_TABEL << "\n";
        cout << "Metode Collision : Separate Chaining (Linked List)\n";
        cout << "+--------+--------------------------------------------------------------+\n";
        cout << "| " << left << setw(6) << "Bucket" << " | " << setw(60) << "Isi Rantai (ID - Nama Paket)" << " |\n";
        cout << "+--------+--------------------------------------------------------------+\n";

        int bucketTerisi = 0;
        int totalCollision = 0;

        for (int i = 0; i < UKURAN_TABEL; i++) {
            NodeHash* curr = tabel[i];
            if (curr == nullptr) {
                cout << "| " << left << setw(6) << i << " | " << setw(60) << "(kosong)" << " |\n";
            } else {
                bucketTerisi++;
                int hitungDiBucket = 0;
                bool barisPertama = true;
                while (curr != nullptr) {
                    hitungDiBucket++;
                    string teks = "[" + to_string(curr->data.id) + "] " + curr->data.nama;
                    if (curr->next != nullptr) teks += " ->";

                    if (barisPertama) {
                        cout << "| " << left << setw(6) << i << " | " << setw(60) << teks << " |\n";
                        barisPertama = false;
                    } else {
                        cout << "| " << left << setw(6) << "" << " | " << setw(60) << ("   " + teks) << " |\n";
                    }
                    curr = curr->next;
                }
                if (hitungDiBucket > 1) {
                    totalCollision += (hitungDiBucket - 1);
                }
            }
        }
        cout << "+--------+--------------------------------------------------------------+\n";
        double loadFactor = (double)jumlahData / UKURAN_TABEL;
        cout << "Total Paket      : " << jumlahData << "\n";
        cout << "Bucket Terisi    : " << bucketTerisi << " dari " << UKURAN_TABEL << "\n";
        cout << "Total Collision  : " << totalCollision << " (ditangani dengan chaining)\n";
        cout << "Load Factor (a)  : " << fixed << setprecision(2) << loadFactor << "\n";
        cout.unsetf(ios::fixed);
    }
};

// ---------- Menu Fitur 2 (dipanggil dari main.cpp) ----------
inline void menuHashPaket(const vector<PaketWisata>& data) {
    HashTablePaket hashTable;
    for (const auto& p : data) {
        hashTable.insert(p);
    }

    int pilih;
    do {
        cout << "\n===== FITUR 2: CARI PAKET BY ID (HASH TABLE) =====\n";
        cout << "1. Cari Paket Wisata berdasarkan ID\n";
        cout << "2. Tampilkan Struktur & Isi Hash Table\n";
        cout << "3. Tampilkan Daftar Semua Paket Wisata\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih: ";
        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilih = -1;
        }

        switch (pilih) {
            case 1: {
                int idCari;
                cout << "Masukkan ID Paket Wisata (201 - 220): ";
                if (!(cin >> idCari)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Input ID tidak valid! Harap masukkan angka.\n";
                    break;
                }

                int indeksBucket = 0;
                int langkah = 0;
                const PaketWisata* hasil = hashTable.cari(idCari, indeksBucket, langkah);

                cout << "\n--- Proses Hash Lookup ---\n";
                cout << "Perhitungan Hash : " << idCari << " % " << hashTable.getUkuranTabel()
                     << " = Bucket " << indeksBucket << "\n";
                cout << "Jumlah Pengecekan: " << langkah << " node pada Bucket " << indeksBucket << "\n";

                if (hasil != nullptr) {
                    cout << "Status           : DITEMUKAN\n\n";
                    cetakHeaderTabel();
                    cetakBarisPaket(*hasil);
                    cout << "+------+--------------------------------------+----------+--------------+\n";
                } else {
                    cout << "Status           : TIDAK DITEMUKAN\n";
                    cout << "Paket dengan ID " << idCari << " tidak tersedia dalam katalog.\n";
                }
                break;
            }
            case 2:
                hashTable.tampilkanTabel();
                break;
            case 3:
                cout << "\nDaftar Semua Paket Wisata:\n";
                cetakDaftarPaket(data);
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);
}

#endif
