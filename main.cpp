#include "fitur_graf.h"
#include "fitur_hash.h"
#include "fitur_sort_search.h"

int main() {
    bangunGraf();
    isiDataAwal();
    while (true) {
        cout << "\n      FASTTRACK LOGISTICS - ADMIN GUDANG\n"
                "1. Urutkan daftar paket (Sorting)\n"
                "2. Cari paket berdasarkan ID/Resi (Hash)\n"
                "3. Cari paket berdasarkan nama/kategori/biaya (Searching)\n"
                "4. Manifest pengiriman & riwayat transaksi\n"
                "5. Simulasi penelusuran jaringan cabang (BFS & DFS)\n"
                "6. Rute terpendek & ongkos kirim (Dijkstra)\n"
                "7. Perencanaan jalur distribusi utama (MST)\n"
                "8. Tampilkan semua paket\n"
                "0. Keluar\n";
        int p = (int)bacaAngka("Pilih menu: ");
        switch (p) {
            case 1: menuSorting(); break;
            case 2: cariById(); break;
            case 3: menuSearching(); break;
            case 4: menuManifest(); break;
            case 5: simulasiTraversal(); break;
            case 6: hitungRuteTerpendek(); break;
            case 7: jalurDistribusiUtama(); break;
            case 8: cetakDaftar(ambilSemuaPaket()); break;
            case 0: cout << "Terima kasih!\n"; return 0;
            default: cout << "Menu tidak valid.\n";
        }
    }
}
