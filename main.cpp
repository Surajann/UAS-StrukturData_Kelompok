#include "nusantara_data.h"
#include "sorting_paket.h"
#include "hash_paket.h"
#include "searching_paket.h"
#include "booking_riwayat.h"
#include "traversal_wisata.h"

int main() {
    vector<PaketWisata> dataPaket = getDataPaket();
    int pilih;

    do {
        cout << "\n=========================================\n";
        cout << "     NUSANTARA TOUR & TRAVEL\n";
        cout << "=========================================\n";
        cout << "1. Urutkan Paket Wisata (Sorting)\n";
        cout << "2. Cari Paket by ID (Hash)\n";
        cout << "3. Cari Paket by Nama/Harga (Search)\n";
        cout << "4. Keranjang Booking & Riwayat\n";
        cout << "5. Rekomendasi Kunjungan (BFS & DFS)\n";
        cout << "6. Rute Terpendek & Biaya\n";
        cout << "7. Jalur Shuttle Bus (MST)\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        if (!(cin >> pilih)) { cin.clear(); cin.ignore(10000, '\n'); pilih = -1; }

        switch (pilih) {
            case 1: menuSortingPaket(dataPaket); break;
            case 2: menuHashPaket(dataPaket); break;
            case 3: menuSearchingPaket(dataPaket); break;
            case 4: menuBookingDanRiwayat(dataPaket); break;
            case 5: menuTraversalWisata(dataPaket); break;
            // case 6: ... (Anggota 5)
            // case 7: ... (Anggota 5)
            case 6: case 7:
                cout << "Fitur ini belum diintegrasikan.\n"; break;
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);

    return 0;
}
