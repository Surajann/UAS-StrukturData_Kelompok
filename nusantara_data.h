#ifndef NUSANTARA_DATA_H
#define NUSANTARA_DATA_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

struct PaketWisata {
    int id;
    string nama;
    string kategori;
    long long harga;
};

// Data 20 paket wisata sesuai soal (ID 201 - 220)
inline vector<PaketWisata> getDataPaket() {
    return {
        {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
        {202, "Camping Bukit Holbung", "Alam", 200000},
        {203, "Snorkeling Pulau Weh", "Alam", 350000},
        {204, "Sunrise Gunung Sibayak", "Alam", 175000},
        {205, "Wisata Danau Toba & Samosir", "Alam", 250000},
        {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
        {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
        {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
        {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
        {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},
        {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
        {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
        {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
        {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
        {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},
        {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
        {217, "Wahana Air Waterpark", "Hiburan", 100000},
        {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
        {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
        {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
    };
}

// Format angka -> "150.000"
inline string formatRupiah(long long angka) {
    string s = to_string(angka);
    string hasil = "";
    int hitung = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        if (++hitung % 3 == 0 && i != 0) hasil = "." + hasil;
    }
    return hasil;
}

// Helper cetak tabel (boleh dipakai semua fitur)
inline void cetakHeaderTabel() {
    cout << "+------+--------------------------------------+----------+--------------+\n";
    cout << "| " << left << setw(4) << "ID" << " | " << setw(36) << "Nama Paket Wisata"
         << " | " << setw(8) << "Kategori" << " | " << setw(12) << "Harga (Rp)" << " |\n";
    cout << "+------+--------------------------------------+----------+--------------+\n";
}

inline void cetakBarisPaket(const PaketWisata& p) {
    cout << "| " << left << setw(4) << p.id << " | " << setw(36) << p.nama
         << " | " << setw(8) << p.kategori << " | " << right << setw(12)
         << formatRupiah(p.harga) << " |\n";
}

inline void cetakDaftarPaket(const vector<PaketWisata>& data) {
    cetakHeaderTabel();
    for (const auto& p : data) cetakBarisPaket(p);
    cout << "+------+--------------------------------------+----------+--------------+\n";
}

#endif
