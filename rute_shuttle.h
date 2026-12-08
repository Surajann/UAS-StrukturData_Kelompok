// Fitur 6: Rute Terpendek & Biaya Transportasi (Shortest Path - Dijkstra)
// Fitur 7: Perencanaan Jalur Shuttle Bus Wisata (Minimum Spanning Tree - Prim & Kruskal)

#ifndef RUTE_SHUTTLE_H
#define RUTE_SHUTTLE_H

#include "nusantara_data.h"
#include "traversal_wisata.h"
#include <climits>
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>

// Tarif awal transportasi shuttle bus (Rupiah per km)
const long long TARIF_TRANSPORTASI_DEFAULT = 5000;

// FITUR 6: SHORTEST PATH (pakai Dijkstra)

struct HasilDijkstra {
    vector<int> jarak;
    vector<int> induk;
};

inline HasilDijkstra dijkstraRuteTerpendek(const vector<vector<Sisi>>& graf, int mulai) {
    HasilDijkstra hasil;
    hasil.jarak.assign(JUMLAH_TITIK, INT_MAX);
    hasil.induk.assign(JUMLAH_TITIK, -1);

    vector<bool> selesai(JUMLAH_TITIK, false);

    // Priority queue menyimpan pasangan (jarak, titik); jarak terkecil diproses dulu
    typedef pair<int, int> PasanganJarak;
    priority_queue<PasanganJarak, vector<PasanganJarak>, greater<PasanganJarak>> antrian;

    hasil.jarak[mulai] = 0;
    antrian.push({0, mulai});

    while (!antrian.empty()) {
        int jarakSekarang = antrian.top().first;
        int sekarang = antrian.top().second;
        antrian.pop();

        // Abaikan entri lama yang sudah pernah difinalisasi
        if (selesai[sekarang]) continue;
        selesai[sekarang] = true;

        for (const Sisi& sisi : graf[sekarang]) {
            if (selesai[sisi.tujuan]) continue;

            int jarakBaru = jarakSekarang + sisi.jarak;
            if (jarakBaru < hasil.jarak[sisi.tujuan]) {
                hasil.jarak[sisi.tujuan] = jarakBaru;
                hasil.induk[sisi.tujuan] = sekarang;
                antrian.push({jarakBaru, sisi.tujuan});
            }
        }
    }
    return hasil;
}

// Susun urutan titik dari titik awal sampai tujuan berdasarkan array induk
inline vector<int> susunRuteTerpendek(const HasilDijkstra& hasil, int tujuan) {
    vector<int> rute;
    if (hasil.jarak[tujuan] == INT_MAX) return rute; // tidak ada jalur

    for (int titik = tujuan; titik != -1; titik = hasil.induk[titik]) {
        rute.push_back(titik);
    }
    reverse(rute.begin(), rute.end());
    return rute;
}

inline void cetakUrutanRute(const vector<int>& rute) {
    for (int i = 0; i < (int)rute.size(); i++) {
        cout << rute[i];
        if (i + 1 < (int)rute.size()) cout << " -> ";
    }
}

inline int cariJarakSisi(const vector<vector<Sisi>>& graf, int dari, int ke) {
    for (const Sisi& sisi : graf[dari]) {
        if (sisi.tujuan == ke) return sisi.jarak;
    }
    return 0;
}

// Tampilkan satu rute terpendek beserta rincian jarak dan biaya transportasi
inline void cetakRuteTerpendek(const vector<vector<Sisi>>& graf, const HasilDijkstra& hasil,
                               int mulai, int tujuan, long long tarifPerKm) {
    cout << "\n--- Rute Terpendek: " << namaTitik(mulai) << " -> " << namaTitik(tujuan) << " ---\n";

    if (hasil.jarak[tujuan] == INT_MAX) {
        cout << "Tidak ada jalur yang menghubungkan kedua titik tersebut.\n";
        return;
    }

    vector<int> rute = susunRuteTerpendek(hasil, tujuan);
    long long biaya = (long long)hasil.jarak[tujuan] * tarifPerKm;

    cout << "Rute            : ";
    cetakUrutanRute(rute);
    cout << "\nJarak total     : " << hasil.jarak[tujuan] << " km\n";
    cout << "Tarif per km    : Rp " << formatRupiah(tarifPerKm) << "\n";
    cout << "Biaya transport : Rp " << formatRupiah(biaya) << "\n";

    cout << "\nRincian perjalanan:\n";
    cout << "+------+------------------------------+------------------------------+------------+\n";
    cout << "| " << left << setw(4) << "No" << " | " << setw(28) << "Dari"
         << " | " << setw(28) << "Ke" << " | " << setw(10) << "Jarak (km)" << " |\n";
    cout << "+------+------------------------------+------------------------------+------------+\n";

    int total = 0;
    for (int i = 0; i + 1 < (int)rute.size(); i++) {
        int jarakRuas = cariJarakSisi(graf, rute[i], rute[i + 1]);
        total += jarakRuas;
        cout << "| " << left << setw(4) << i + 1 << " | " << setw(28) << namaTitik(rute[i])
             << " | " << setw(28) << namaTitik(rute[i + 1]) << " | " << setw(10) << jarakRuas
             << " |\n";
    }
    cout << "+------+------------------------------+------------------------------+------------+\n";
    cout << "Jumlah ruas jalan : " << rute.size() - 1 << " ruas, total " << total << " km\n";
}

// Tampilkan jarak & biaya dari satu titik awal ke semua titik wisata
inline void cetakSemuaJarakTerpendek(const HasilDijkstra& hasil, int mulai, long long tarifPerKm) {
    cout << "\n--- Jarak & Biaya Transportasi dari " << namaTitik(mulai) << " ---\n";
    cout << "+-------+------------------------------+------------+----------------+------------------------------+\n";
    cout << "| " << left << setw(5) << "Titik" << " | " << setw(28) << "Nama Titik"
         << " | " << setw(10) << "Jarak (km)" << " | " << setw(14) << "Biaya (Rp)"
         << " | " << setw(28) << "Rute Terpendek" << " |\n";
    cout << "+-------+------------------------------+------------+----------------+------------------------------+\n";

    for (int titik = 0; titik < JUMLAH_TITIK; titik++) {
        string jarakTeks;
        string biayaTeks;
        string ruteTeks;

        if (hasil.jarak[titik] == INT_MAX) {
            jarakTeks = "-";
            biayaTeks = "-";
            ruteTeks = "tidak terjangkau";
        } else {
            jarakTeks = to_string(hasil.jarak[titik]);
            biayaTeks = formatRupiah((long long)hasil.jarak[titik] * tarifPerKm);

            vector<int> rute = susunRuteTerpendek(hasil, titik);
            for (int i = 0; i < (int)rute.size(); i++) {
                ruteTeks += to_string(rute[i]);
                if (i + 1 < (int)rute.size()) ruteTeks += " -> ";
            }
        }

        cout << "| " << left << setw(5) << titik << " | " << setw(28) << namaTitik(titik)
             << " | " << setw(10) << jarakTeks << " | " << setw(14) << biayaTeks
             << " | " << setw(28) << ruteTeks << " |\n";
    }
    cout << "+-------+------------------------------+------------+----------------+------------------------------+\n";
    cout << "Tarif transportasi : Rp " << formatRupiah(tarifPerKm) << " per km\n";
    cout << "Biaya = jarak tempuh (km) x tarif per km.\n";
}

inline void menuRuteDanBiaya(const vector<PaketWisata>& data) {
    (void)data;
    vector<vector<Sisi>> graf = getGrafWisata();
    long long tarifPerKm = TARIF_TRANSPORTASI_DEFAULT;
    int pilih;

    do {
        cout << "\n===== FITUR 6: RUTE TERPENDEK & BIAYA TRANSPORTASI =====\n";
        cout << "Metode : Algoritma Dijkstra (Shortest Path)\n";
        cout << "Tarif  : Rp " << formatRupiah(tarifPerKm) << " per km\n";
        cout << "1. Cari rute terpendek dari titik awal ke titik tujuan\n";
        cout << "2. Tampilkan jarak & biaya dari titik awal ke semua titik\n";
        cout << "3. Ubah tarif transportasi per km\n";
        cout << "4. Lihat daftar jalur antartitik wisata\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih: ";
        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilih = -1;
        }

        switch (pilih) {
            case 1: {
                int mulai, tujuan;
                cout << "Titik awal (0 - " << JUMLAH_TITIK - 1 << "): ";
                if (!(cin >> mulai) || mulai < 0 || mulai >= JUMLAH_TITIK) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Titik awal tidak valid!\n";
                    break;
                }
                cout << "Titik tujuan (0 - " << JUMLAH_TITIK - 1 << "): ";
                if (!(cin >> tujuan) || tujuan < 0 || tujuan >= JUMLAH_TITIK) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Titik tujuan tidak valid!\n";
                    break;
                }

                HasilDijkstra hasil = dijkstraRuteTerpendek(graf, mulai);
                cetakRuteTerpendek(graf, hasil, mulai, tujuan, tarifPerKm);
                break;
            }
            case 2: {
                int mulai;
                cout << "Titik awal (0 - " << JUMLAH_TITIK - 1 << "): ";
                if (!(cin >> mulai) || mulai < 0 || mulai >= JUMLAH_TITIK) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Titik awal tidak valid!\n";
                    break;
                }

                HasilDijkstra hasil = dijkstraRuteTerpendek(graf, mulai);
                cetakSemuaJarakTerpendek(hasil, mulai, tarifPerKm);
                break;
            }
            case 3: {
                long long tarifBaru;
                cout << "Masukkan tarif baru per km (Rp, contoh: 5000): ";
                if (!(cin >> tarifBaru) || tarifBaru <= 0) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Tarif tidak valid! Tarif harus lebih dari 0.\n";
                    break;
                }
                tarifPerKm = tarifBaru;
                cout << "Tarif transportasi berhasil diubah menjadi Rp "
                     << formatRupiah(tarifPerKm) << " per km.\n";
                break;
            }
            case 4:
                cetakGrafWisata(graf);
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);
}

// FITUR 7: MINIMUM SPANNING TREE (PRIM & KRUSKAL)

struct SisiMST {
    int dari;
    int ke;
    int jarak;
};

struct HasilMST {
    vector<SisiMST> sisi;
    int totalJarak;
    bool terhubung;
};

// ---------- Algoritma Prim ----------
inline HasilMST primMST(const vector<vector<Sisi>>& graf, int mulai) {
    HasilMST hasil;
    hasil.totalJarak = 0;
    hasil.terhubung = false;

    vector<int> kunci(JUMLAH_TITIK, INT_MAX); // jarak terkecil ke pohon
    vector<int> induk(JUMLAH_TITIK, -1);
    vector<bool> dalamMST(JUMLAH_TITIK, false);

    kunci[mulai] = 0;

    for (int iterasi = 0; iterasi < JUMLAH_TITIK; iterasi++) {
        int pilih = -1;
        for (int i = 0; i < JUMLAH_TITIK; i++) {
            if (!dalamMST[i] && (pilih == -1 || kunci[i] < kunci[pilih])) {
                pilih = i;
            }
        }

        if (pilih == -1 || kunci[pilih] == INT_MAX) break; // graf tidak terhubung

        dalamMST[pilih] = true;
        if (induk[pilih] != -1) {
            hasil.sisi.push_back({induk[pilih], pilih, kunci[pilih]});
            hasil.totalJarak += kunci[pilih];
        }

        // Perbarui kunci tetangga yang belum masuk MST
        for (const Sisi& sisi : graf[pilih]) {
            if (!dalamMST[sisi.tujuan] && sisi.jarak < kunci[sisi.tujuan]) {
                kunci[sisi.tujuan] = sisi.jarak;
                induk[sisi.tujuan] = pilih;
            }
        }
    }

    hasil.terhubung = ((int)hasil.sisi.size() == JUMLAH_TITIK - 1);
    return hasil;
}

// ---------- Union-Find (Disjoint Set) untuk Kruskal ----------
struct DisjointSet {
    vector<int> induk;
    vector<int> peringkat;

    explicit DisjointSet(int jumlah) : induk(jumlah), peringkat(jumlah, 0) {
        for (int i = 0; i < jumlah; i++) induk[i] = i;
    }

    int cari(int x) {
        if (induk[x] != x) induk[x] = cari(induk[x]); // path compression
        return induk[x];
    }

    bool gabung(int a, int b) {
        int akarA = cari(a);
        int akarB = cari(b);
        if (akarA == akarB) return false; // satu komponen, sisi akan membentuk siklus

        if (peringkat[akarA] < peringkat[akarB]) swap(akarA, akarB);
        induk[akarB] = akarA;
        if (peringkat[akarA] == peringkat[akarB]) peringkat[akarA]++;
        return true;
    }
};

// ---------- Algoritma Kruskal ----------
inline HasilMST kruskalMST(const vector<vector<Sisi>>& graf) {
    vector<SisiMST> semuaSisi;

    // Kumpulkan semua sisi unik (i < tujuan agar tidak dobel)
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        for (const Sisi& sisi : graf[i]) {
            if (i < sisi.tujuan) {
                semuaSisi.push_back({i, sisi.tujuan, sisi.jarak});
            }
        }
    }

    // Urutkan sisi dari jarak terkecil (Insertion Sort)
    for (int i = 1; i < (int)semuaSisi.size(); i++) {
        SisiMST kunci = semuaSisi[i];
        int j = i - 1;
        while (j >= 0 && semuaSisi[j].jarak > kunci.jarak) {
            semuaSisi[j + 1] = semuaSisi[j];
            j--;
        }
        semuaSisi[j + 1] = kunci;
    }

    HasilMST hasil;
    hasil.totalJarak = 0;
    hasil.terhubung = false;

    DisjointSet himpunan(JUMLAH_TITIK);

    for (const SisiMST& sisi : semuaSisi) {
        if (himpunan.gabung(sisi.dari, sisi.ke)) {
            hasil.sisi.push_back(sisi);
            hasil.totalJarak += sisi.jarak;

            if ((int)hasil.sisi.size() == JUMLAH_TITIK - 1) {
                hasil.terhubung = true;
                break;
            }
        }
    }
    return hasil;
}

inline void cetakHasilMST(const HasilMST& hasil, const string& namaAlgoritma) {
    cout << "\n--- Jalur Shuttle Bus Minimum (MST - " << namaAlgoritma << ") ---\n";
    cout << "+------+------------------------------+------------------------------+------------+\n";
    cout << "| " << left << setw(4) << "No" << " | " << setw(28) << "Dari"
         << " | " << setw(28) << "Ke" << " | " << setw(10) << "Jarak (km)" << " |\n";
    cout << "+------+------------------------------+------------------------------+------------+\n";

    for (int i = 0; i < (int)hasil.sisi.size(); i++) {
        cout << "| " << left << setw(4) << i + 1 << " | " << setw(28) << namaTitik(hasil.sisi[i].dari)
             << " | " << setw(28) << namaTitik(hasil.sisi[i].ke) << " | "
             << setw(10) << hasil.sisi[i].jarak << " |\n";
    }
    cout << "+------+------------------------------+------------------------------+------------+\n";

    cout << "Jumlah jalur terpilih : " << hasil.sisi.size() << " jalur (V - 1 = "
         << JUMLAH_TITIK - 1 << ")\n";
    cout << "Total jarak minimum   : " << hasil.totalJarak << " km\n";

    if (hasil.terhubung) {
        cout << "Status                : SELURUH titik wisata terhubung tanpa siklus.\n";
    } else {
        cout << "Status                : Graf tidak terhubung penuh (ada titik terpisah).\n";
    }
}

inline void menuJalurShuttleMST(const vector<PaketWisata>& data) {
    vector<vector<Sisi>> graf = getGrafWisata();
    int pilih;

    do {
        cout << "\n===== FITUR 7: PERENCANAAN JALUR SHUTTLE BUS WISATA (MST) =====\n";
        cout << "MST menghubungkan seluruh 10 titik wisata dengan total jarak minimum\n";
        cout << "dan tanpa jalur yang berputar (siklus).\n";
        cout << "1. Hitung jalur minimum dengan Algoritma Prim\n";
        cout << "2. Hitung jalur minimum dengan Algoritma Kruskal\n";
        cout << "3. Bandingkan hasil Prim dan Kruskal\n";
        cout << "4. Lihat daftar jalur antartitik wisata\n";
        cout << "5. Tampilkan data paket wisata\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih: ";
        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilih = -1;
        }

        switch (pilih) {
            case 1:
                cetakHasilMST(primMST(graf, 0), "Prim");
                break;
            case 2:
                cetakHasilMST(kruskalMST(graf), "Kruskal");
                break;
            case 3: {
                HasilMST hasilPrim = primMST(graf, 0);
                HasilMST hasilKruskal = kruskalMST(graf);

                cetakHasilMST(hasilPrim, "Prim");
                cetakHasilMST(hasilKruskal, "Kruskal");

                cout << "\n--- Perbandingan ---\n";
                cout << "Total jarak Prim    : " << hasilPrim.totalJarak << " km\n";
                cout << "Total jarak Kruskal : " << hasilKruskal.totalJarak << " km\n";
                if (hasilPrim.totalJarak == hasilKruskal.totalJarak) {
                    cout << "Kesimpulan : Kedua algoritma menghasilkan total jarak minimum yang sama.\n";
                } else {
                    cout << "Kesimpulan : Total jarak berbeda, periksa kembali data graf.\n";
                }
                break;
            }
            case 4:
                cetakGrafWisata(graf);
                break;
            case 5:
                cout << "\nDaftar Paket Wisata:\n";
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
