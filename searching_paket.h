// Fitur 3: Cari Paket Wisata Berdasarkan Nama / Harga (Linear Search & Binary Search)

#ifndef SEARCHING_PAKET_H
#define SEARCHING_PAKET_H

#include "nusantara_data.h"
#include <cctype>

// ---------- Helper String ----------
inline string keHurufKecil(const string& teks) {
    string hasil = teks;
    for (size_t i = 0; i < hasil.size(); i++) {
        hasil[i] = (char)tolower((unsigned char)hasil[i]);
    }
    return hasil;
}

inline string rapikanSpasi(const string& teks) {
    size_t awal = teks.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = teks.find_last_not_of(" \t\r\n");
    return teks.substr(awal, akhir - awal + 1);
}

// ---------- Helper Urut Harga Ascending (prasyarat Binary Search) ----------
inline vector<PaketWisata> urutkanByHargaAsc(const vector<PaketWisata>& data) {
    vector<PaketWisata> terurut = data;
    for (int i = 1; i < (int)terurut.size(); i++) {
        PaketWisata kunci = terurut[i];
        int j = i - 1;
        while (j >= 0 && terurut[j].harga > kunci.harga) {
            terurut[j + 1] = terurut[j];
            j--;
        }
        terurut[j + 1] = kunci;
    }
    return terurut;
}

// ---------- 1. Linear Search: Cari berdasarkan Nama / Kata Kunci ----------
// Kompleksitas Waktu: O(n), cocok untuk pencarian substring pada data belum terurut
inline vector<PaketWisata> cariLinearNama(const vector<PaketWisata>& data,
                                          const string& kataKunci,
                                          int& jumlahPerbandingan) {
    vector<PaketWisata> hasil;
    jumlahPerbandingan = 0;

    string kunciLower = keHurufKecil(kataKunci);
    for (const auto& p : data) {
        jumlahPerbandingan++;
        if (keHurufKecil(p.nama).find(kunciLower) != string::npos) {
            hasil.push_back(p);
        }
    }
    return hasil;
}

// ---------- 2. Binary Search: Cari berdasarkan Harga Tepat ----------
// Kompleksitas Waktu: O(log n) pada data yang sudah terurut berdasarkan harga
inline vector<PaketWisata> cariBinaryHargaTepat(const vector<PaketWisata>& dataTerurut,
                                                long long targetHarga,
                                                int& jumlahPerbandingan) {
    vector<PaketWisata> hasil;
    jumlahPerbandingan = 0;

    int kiri = 0;
    int kanan = (int)dataTerurut.size() - 1;
    int indeksKetemu = -1;

    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        jumlahPerbandingan++;

        if (dataTerurut[tengah].harga == targetHarga) {
            indeksKetemu = tengah;
            break;
        } else if (dataTerurut[tengah].harga < targetHarga) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }

    if (indeksKetemu != -1) {
        // Kumpulkan semua paket dengan harga yang sama (jika ada lebih dari satu)
        int l = indeksKetemu;
        while (l > 0 && dataTerurut[l - 1].harga == targetHarga) l--;
        int r = indeksKetemu;
        while (r + 1 < (int)dataTerurut.size() && dataTerurut[r + 1].harga == targetHarga) r++;

        for (int i = l; i <= r; i++) {
            hasil.push_back(dataTerurut[i]);
        }
    }
    return hasil;
}

// ---------- 3. Binary Search (Lower Bound): Cari berdasarkan Rentang Harga ----------
// Kompleksitas Waktu: O(log n + k), k = jumlah paket yang masuk rentang
inline vector<PaketWisata> cariBinaryRentangHarga(const vector<PaketWisata>& dataTerurut,
                                                  long long minHarga,
                                                  long long maxHarga,
                                                  int& langkahBinary) {
    vector<PaketWisata> hasil;
    langkahBinary = 0;

    int n = (int)dataTerurut.size();
    int kiri = 0;
    int kanan = n;

    // Cari indeks pertama dengan harga >= minHarga (Lower Bound)
    while (kiri < kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        langkahBinary++;
        if (dataTerurut[tengah].harga < minHarga) {
            kiri = tengah + 1;
        } else {
            kanan = tengah;
        }
    }

    // Ambil seluruh elemen mulai dari indeks lower bound hingga harga > maxHarga
    for (int i = kiri; i < n && dataTerurut[i].harga <= maxHarga; i++) {
        hasil.push_back(dataTerurut[i]);
    }
    return hasil;
}

// ---------- Menu Fitur 3 (dipanggil dari main.cpp) ----------
inline void menuSearchingPaket(const vector<PaketWisata>& data) {
    // Siapkan salinan data terurut berdasarkan harga untuk Binary Search
    vector<PaketWisata> dataTerurutHarga = urutkanByHargaAsc(data);

    int pilih;
    do {
        cout << "\n===== FITUR 3: CARI PAKET BY NAMA / HARGA (SEARCHING) =====\n";
        cout << "1. Cari berdasarkan Nama / Kata Kunci (Linear Search)\n";
        cout << "2. Cari berdasarkan Harga Tepat (Binary Search)\n";
        cout << "3. Cari berdasarkan Rentang Harga Min - Max (Binary Search)\n";
        cout << "4. Tampilkan Daftar Semua Paket Wisata\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih: ";
        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilih = -1;
        }

        switch (pilih) {
            case 1: {
                cin.ignore(10000, '\n');
                string kataKunci;
                cout << "Masukkan kata kunci nama paket (contoh: Toba, Kuliner, Air): ";
                getline(cin, kataKunci);
                kataKunci = rapikanSpasi(kataKunci);

                if (kataKunci.empty()) {
                    cout << "Kata kunci tidak boleh kosong!\n";
                    break;
                }

                int perbandingan = 0;
                vector<PaketWisata> hasil = cariLinearNama(data, kataKunci, perbandingan);

                cout << "\n--- Hasil Linear Search Nama (\"" << kataKunci << "\") ---\n";
                cout << "Jumlah data diperiksa : " << perbandingan << " paket\n";
                cout << "Jumlah ditemukan      : " << hasil.size() << " paket\n";
                if (!hasil.empty()) {
                    cetakDaftarPaket(hasil);
                } else {
                    cout << "Tidak ada paket wisata yang mengandung kata \"" << kataKunci << "\".\n";
                }
                break;
            }
            case 2: {
                long long targetHarga;
                cout << "Masukkan harga tepat (Rp, contoh: 150000): ";
                if (!(cin >> targetHarga) || targetHarga < 0) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Input harga tidak valid!\n";
                    break;
                }

                int perbandingan = 0;
                vector<PaketWisata> hasil = cariBinaryHargaTepat(dataTerurutHarga, targetHarga, perbandingan);

                cout << "\n--- Hasil Binary Search Harga Tepat (Rp " << formatRupiah(targetHarga) << ") ---\n";
                cout << "Jumlah iterasi Binary Search : " << perbandingan << " langkah\n";
                cout << "Jumlah ditemukan             : " << hasil.size() << " paket\n";
                if (!hasil.empty()) {
                    cetakDaftarPaket(hasil);
                } else {
                    cout << "Tidak ada paket wisata dengan harga tepat Rp "
                         << formatRupiah(targetHarga) << ".\n";
                }
                break;
            }
            case 3: {
                long long minHarga, maxHarga;
                cout << "Masukkan harga minimum (Rp, contoh: 80000): ";
                if (!(cin >> minHarga) || minHarga < 0) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Input harga minimum tidak valid!\n";
                    break;
                }
                cout << "Masukkan harga maksimum (Rp, contoh: 150000): ";
                if (!(cin >> maxHarga) || maxHarga < 0) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Input harga maksimum tidak valid!\n";
                    break;
                }

                if (minHarga > maxHarga) {
                    long long tmp = minHarga;
                    minHarga = maxHarga;
                    maxHarga = tmp;
                    cout << "(Catatan: Harga minimum > maksimum, rentang otomatis ditukar menjadi Rp "
                         << formatRupiah(minHarga) << " - Rp " << formatRupiah(maxHarga) << ")\n";
                }

                int langkah = 0;
                vector<PaketWisata> hasil = cariBinaryRentangHarga(dataTerurutHarga, minHarga, maxHarga, langkah);

                cout << "\n--- Hasil Binary Search Rentang Harga (Rp " << formatRupiah(minHarga)
                     << " - Rp " << formatRupiah(maxHarga) << ") ---\n";
                cout << "Langkah cari batas bawah (Binary Search) : " << langkah << " langkah\n";
                cout << "Jumlah ditemukan                         : " << hasil.size() << " paket\n";
                if (!hasil.empty()) {
                    cetakDaftarPaket(hasil);
                } else {
                    cout << "Tidak ada paket wisata dalam rentang harga tersebut.\n";
                }
                break;
            }
            case 4:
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
