
// Urutkan Paket Wisata Berdasarkan Kategori dan Harga (Sorting)

#ifndef SORTING_PAKET_H
#define SORTING_PAKET_H

#include "nusantara_data.h"

// ---------- Pembanding (comparator) ----------
// Mengembalikan true jika a harus berada SEBELUM b
inline bool bandingKategoriAsc(const PaketWisata& a, const PaketWisata& b) {
    return a.kategori < b.kategori;                 // A-Z
}
inline bool bandingKategoriDesc(const PaketWisata& a, const PaketWisata& b) {
    return a.kategori > b.kategori;                 // Z-A
}
inline bool bandingHargaAsc(const PaketWisata& a, const PaketWisata& b) {
    return a.harga < b.harga;                       // termurah -> termahal
}
inline bool bandingHargaDesc(const PaketWisata& a, const PaketWisata& b) {
    return a.harga > b.harga;                       // termahal -> termurah
}
// Kategori dulu, kalau kategori sama baru dibandingkan harga
inline bool bandingKategoriLaluHargaAsc(const PaketWisata& a, const PaketWisata& b) {
    if (a.kategori != b.kategori) return a.kategori < b.kategori;
    return a.harga < b.harga;
}
inline bool bandingKategoriLaluHargaDesc(const PaketWisata& a, const PaketWisata& b) {
    if (a.kategori != b.kategori) return a.kategori < b.kategori;
    return a.harga > b.harga;
}

// ---------- Merge Sort ----------
inline void mergeData(vector<PaketWisata>& arr, int kiri, int tengah, int kanan,
                      bool (*urutan)(const PaketWisata&, const PaketWisata&)) {
    vector<PaketWisata> L(arr.begin() + kiri, arr.begin() + tengah + 1);
    vector<PaketWisata> R(arr.begin() + tengah + 1, arr.begin() + kanan + 1);

    size_t i = 0, j = 0;
    int k = kiri;
    while (i < L.size() && j < R.size()) {
        // ambil dari R hanya jika R benar-benar harus lebih dulu (menjaga stabilitas)
        if (urutan(R[j], L[i])) arr[k++] = R[j++];
        else                    arr[k++] = L[i++];
    }
    while (i < L.size()) arr[k++] = L[i++];
    while (j < R.size()) arr[k++] = R[j++];
}

inline void mergeSort(vector<PaketWisata>& arr, int kiri, int kanan,
                      bool (*urutan)(const PaketWisata&, const PaketWisata&)) {
    if (kiri >= kanan) return;
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSort(arr, kiri, tengah, urutan);
    mergeSort(arr, tengah + 1, kanan, urutan);
    mergeData(arr, kiri, tengah, kanan, urutan);
}

// Fungsi pembungkus: mengembalikan salinan data yang sudah terurut
inline vector<PaketWisata> urutkanPaket(const vector<PaketWisata>& data,
                      bool (*urutan)(const PaketWisata&, const PaketWisata&)) {
    vector<PaketWisata> salinan = data;
    if (!salinan.empty()) mergeSort(salinan, 0, (int)salinan.size() - 1, urutan);
    return salinan;
}

// ---------- Menu Fitur 1 (dipanggil dari main.cpp) ----------
inline void menuSortingPaket(const vector<PaketWisata>& data) {
    int pilih;
    do {
        cout << "\n===== FITUR 1: URUTKAN PAKET WISATA =====\n";
        cout << "1. Urutkan berdasarkan Kategori (A-Z)\n";
        cout << "2. Urutkan berdasarkan Kategori (Z-A)\n";
        cout << "3. Urutkan berdasarkan Harga (Termurah -> Termahal)\n";
        cout << "4. Urutkan berdasarkan Harga (Termahal -> Termurah)\n";
        cout << "5. Urutkan Kategori lalu Harga (Termurah -> Termahal)\n";
        cout << "6. Urutkan Kategori lalu Harga (Termahal -> Termurah)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih: ";
        if (!(cin >> pilih)) {            // validasi input bukan angka
            cin.clear();
            cin.ignore(10000, '\n');
            pilih = -1;
        }

        bool (*urutan)(const PaketWisata&, const PaketWisata&) = nullptr;
        string judul;
        switch (pilih) {
            case 1: urutan = bandingKategoriAsc;           judul = "Kategori (A-Z)"; break;
            case 2: urutan = bandingKategoriDesc;          judul = "Kategori (Z-A)"; break;
            case 3: urutan = bandingHargaAsc;              judul = "Harga Termurah -> Termahal"; break;
            case 4: urutan = bandingHargaDesc;             judul = "Harga Termahal -> Termurah"; break;
            case 5: urutan = bandingKategoriLaluHargaAsc;  judul = "Kategori, lalu Harga Termurah -> Termahal"; break;
            case 6: urutan = bandingKategoriLaluHargaDesc; judul = "Kategori, lalu Harga Termahal -> Termurah"; break;
            case 0: break;
            default: cout << "Pilihan tidak valid!\n";
        }

        if (urutan != nullptr) {
            vector<PaketWisata> hasil = urutkanPaket(data, urutan);
            cout << "\nHasil pengurutan: " << judul << "\n";
            cetakDaftarPaket(hasil);
        }
    } while (pilih != 0);
}

#endif
