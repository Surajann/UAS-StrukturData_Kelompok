#ifndef TRAVERSAL_WISATA_H
#define TRAVERSAL_WISATA_H

#include "nusantara_data.h"
#include <queue>

const int JUMLAH_TITIK = 10;

struct Sisi {
    int tujuan;
    int jarak;
};

struct HasilTraversal {
    vector<int> urutan;
    vector<int> induk;
    vector<int> jarak;
};

inline string namaTitik(int id) {
    if (id == 0) return "Bandara / Terminal Pusat";
    return "Titik Wisata " + to_string(id);
}

inline void urutkanTetangga(vector<Sisi>& daftar) {
    for (int i = 1; i < (int)daftar.size(); i++) {
        Sisi kunci = daftar[i];
        int j = i - 1;
        while (j >= 0 && daftar[j].tujuan > kunci.tujuan) {
            daftar[j + 1] = daftar[j];
            j--;
        }
        daftar[j + 1] = kunci;
    }
}

inline vector<vector<Sisi>> getGrafWisata() {
    vector<vector<Sisi>> graf(JUMLAH_TITIK);

    auto tambahSisi = [&graf](int a, int b, int jarak) {
        graf[a].push_back({b, jarak});
        graf[b].push_back({a, jarak});
    };

    tambahSisi(0, 1, 5);
    tambahSisi(0, 2, 3);
    tambahSisi(0, 4, 7);
    tambahSisi(1, 3, 4);
    tambahSisi(1, 5, 6);
    tambahSisi(2, 4, 2);
    tambahSisi(2, 6, 9);
    tambahSisi(3, 5, 3);
    tambahSisi(3, 7, 8);
    tambahSisi(4, 6, 5);
    tambahSisi(4, 8, 6);
    tambahSisi(5, 7, 4);
    tambahSisi(5, 9, 7);
    tambahSisi(6, 8, 3);
    tambahSisi(7, 9, 2);
    tambahSisi(8, 9, 5);

    for (int i = 0; i < JUMLAH_TITIK; i++) urutkanTetangga(graf[i]);
    return graf;
}

inline HasilTraversal bfsTraversal(const vector<vector<Sisi>>& graf, int mulai) {
    HasilTraversal hasil;
    hasil.induk.assign(JUMLAH_TITIK, -1);
    hasil.jarak.assign(JUMLAH_TITIK, 0);

    vector<bool> dikunjungi(JUMLAH_TITIK, false);
    queue<int> antrian;

    dikunjungi[mulai] = true;
    antrian.push(mulai);

    while (!antrian.empty()) {
        int sekarang = antrian.front();
        antrian.pop();
        hasil.urutan.push_back(sekarang);

        for (const Sisi& sisi : graf[sekarang]) {
            if (!dikunjungi[sisi.tujuan]) {
                dikunjungi[sisi.tujuan] = true;
                hasil.induk[sisi.tujuan] = sekarang;
                hasil.jarak[sisi.tujuan] = sisi.jarak;
                antrian.push(sisi.tujuan);
            }
        }
    }
    return hasil;
}

inline void dfsKunjungi(const vector<vector<Sisi>>& graf, int sekarang,
                        vector<bool>& dikunjungi, HasilTraversal& hasil) {
    dikunjungi[sekarang] = true;
    hasil.urutan.push_back(sekarang);

    for (const Sisi& sisi : graf[sekarang]) {
        if (!dikunjungi[sisi.tujuan]) {
            hasil.induk[sisi.tujuan] = sekarang;
            hasil.jarak[sisi.tujuan] = sisi.jarak;
            dfsKunjungi(graf, sisi.tujuan, dikunjungi, hasil);
        }
    }
}

inline HasilTraversal dfsTraversal(const vector<vector<Sisi>>& graf, int mulai) {
    HasilTraversal hasil;
    hasil.induk.assign(JUMLAH_TITIK, -1);
    hasil.jarak.assign(JUMLAH_TITIK, 0);

    vector<bool> dikunjungi(JUMLAH_TITIK, false);
    dfsKunjungi(graf, mulai, dikunjungi, hasil);
    return hasil;
}

inline int totalJarakTraversal(const HasilTraversal& hasil) {
    int total = 0;
    for (int i = 0; i < (int)hasil.urutan.size(); i++) {
        total += hasil.jarak[hasil.urutan[i]];
    }
    return total;
}

inline void cetakTraversal(const HasilTraversal& hasil, const string& judul) {
    cout << "\nHasil penelusuran " << judul << " dari Titik 0:\n";
    cout << "+---------+------------------------------+-----------------------+\n";
    cout << "| " << left << setw(7) << "Langkah" << " | " << setw(28) << "Titik Wisata"
         << " | " << setw(21) << "Keterangan" << " |\n";
    cout << "+---------+------------------------------+-----------------------+\n";

    for (int i = 0; i < (int)hasil.urutan.size(); i++) {
        int titik = hasil.urutan[i];
        string keterangan;
        if (hasil.induk[titik] == -1) {
            keterangan = "titik awal";
        } else {
            keterangan = "dari " + to_string(hasil.induk[titik]) + ", " +
                         to_string(hasil.jarak[titik]) + " km";
        }
        cout << "| " << left << setw(7) << i + 1 << " | " << setw(28) << namaTitik(titik)
             << " | " << setw(21) << keterangan << " |\n";
    }
    cout << "+---------+------------------------------+-----------------------+\n";

    int total = totalJarakTraversal(hasil);
    cout << "Urutan kunjungan : ";
    for (int i = 0; i < (int)hasil.urutan.size(); i++) {
        cout << hasil.urutan[i];
        if (i + 1 < (int)hasil.urutan.size()) cout << " -> ";
    }
    cout << "\nJumlah titik dikunjungi : " << hasil.urutan.size() << " dari " << JUMLAH_TITIK
         << "\nTotal jarak jalur penelusuran : " << total << " km\n";
}

inline void cetakGrafWisata(const vector<vector<Sisi>>& graf) {
    cout << "\nDaftar jalur antartitik wisata:\n";
    cout << "+-------+--------------------------------------------------+\n";
    cout << "| " << left << setw(5) << "Titik" << " | " << setw(48) << "Terhubung ke (jarak km)"
         << " |\n";
    cout << "+-------+--------------------------------------------------+\n";

    int jumlahSisi = 0;
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        string isi;
        for (int j = 0; j < (int)graf[i].size(); j++) {
            isi += to_string(graf[i][j].tujuan) + " (" + to_string(graf[i][j].jarak) + " km)";
            if (j + 1 < (int)graf[i].size()) isi += ", ";
            jumlahSisi++;
        }
        cout << "| " << left << setw(5) << i << " | " << setw(48) << isi << " |\n";
    }
    cout << "+-------+--------------------------------------------------+\n";
    cout << "Jumlah titik : " << JUMLAH_TITIK << ", jumlah jalur : " << jumlahSisi / 2 << "\n";
}

inline void menuTraversalWisata(const vector<PaketWisata>& data) {
    (void)data;
    vector<vector<Sisi>> graf = getGrafWisata();
    int pilih;

    do {
        cout << "\n===== FITUR 5: REKOMENDASI URUTAN KUNJUNGAN WISATA =====\n";
        cout << "1. Telusuri dengan BFS (lokasi terdekat per tahap)\n";
        cout << "2. Telusuri dengan DFS (eksplorasi rute mendalam)\n";
        cout << "3. Tampilkan BFS dan DFS sekaligus\n";
        cout << "4. Lihat daftar jalur antartitik wisata\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih: ";
        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilih = -1;
        }

        switch (pilih) {
            case 1:
                cetakTraversal(bfsTraversal(graf, 0), "BFS");
                break;
            case 2:
                cetakTraversal(dfsTraversal(graf, 0), "DFS");
                break;
            case 3:
                cetakTraversal(bfsTraversal(graf, 0), "BFS");
                cetakTraversal(dfsTraversal(graf, 0), "DFS");
                break;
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

#endif
