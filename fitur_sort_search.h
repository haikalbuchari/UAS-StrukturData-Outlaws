#pragma once
#include "fitur_hash.h"

// FITUR 1: URUTKAN DAFTAR PAKET (Merge Sort)
template <typename Cmp>
void mergeSort(vector<Paket> &a, int l, int r, Cmp lebihKecil) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSort(a, l, m, lebihKecil);
    mergeSort(a, m + 1, r, lebihKecil);
    vector<Paket> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r)
        tmp.push_back(lebihKecil(a[j], a[i]) ? a[j++] : a[i++]);
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = l; k <= r; k++) a[k] = tmp[k - l];
}

inline void menuSorting() {
    cout << "\n=== URUTKAN DAFTAR PAKET ===\n"
            "1. Kategori (A-Z), lalu biaya termurah\n"
            "2. Kategori (Z-A), lalu biaya termurah\n"
            "3. Biaya termurah -> termahal\n"
            "4. Biaya termahal -> termurah\n";
    int p = (int)bacaAngka("Pilih: ");
    vector<Paket> v = ambilSemuaPaket();
    int n = v.size();
    switch (p) {
        case 1: mergeSort(v, 0, n - 1, [](const Paket &a, const Paket &b) {
                    if (a.kategori != b.kategori) return a.kategori < b.kategori;
                    return a.biaya < b.biaya; }); break;
        case 2: mergeSort(v, 0, n - 1, [](const Paket &a, const Paket &b) {
                    if (a.kategori != b.kategori) return a.kategori > b.kategori;
                    return a.biaya < b.biaya; }); break;
        case 3: mergeSort(v, 0, n - 1, [](const Paket &a, const Paket &b) { return a.biaya < b.biaya; }); break;
        case 4: mergeSort(v, 0, n - 1, [](const Paket &a, const Paket &b) { return a.biaya > b.biaya; }); break;
        default: cout << "Pilihan tidak valid.\n"; return;
    }
    cetakDaftar(v);
}

// FITUR 3: PENCARIAN NAMA / KATEGORI / BIAYA (Linear & Binary Search)
inline void cariNamaKategori() {
    cout << "\n=== CARI NAMA BARANG / KATEGORI (Linear Search) ===\n";
    string kw = lower(bacaLine("Kata kunci (nama barang atau kategori): "));
    vector<Paket> hasil;
    for (auto &p : ambilSemuaPaket())
        if (lower(p.nama).find(kw) != string::npos ||
            lower(p.kategori).find(kw) != string::npos)
            hasil.push_back(p);
    if (hasil.empty()) cout << "Tidak ada paket yang cocok.\n";
    else cetakDaftar(hasil);
}

inline void cariRentangBiaya() {
    cout << "\n=== CARI RENTANG BIAYA (Binary Search) ===\n";
    long long lo = bacaAngka("Biaya minimum (Rp): ");
    long long hi = bacaAngka("Biaya maksimum (Rp): ");
    if (lo > hi) swap(lo, hi);
    vector<Paket> v = ambilSemuaPaket();
    mergeSort(v, 0, (int)v.size() - 1, [](const Paket &a, const Paket &b) { return a.biaya < b.biaya; });
    int n = v.size();
    int l = 0, r = n;
    while (l < r) { int m = (l + r) / 2; if (v[m].biaya >= lo) r = m; else l = m + 1; }
    int awal = l;
    l = awal; r = n;
    while (l < r) { int m = (l + r) / 2; if (v[m].biaya > hi) r = m; else l = m + 1; }
    int akhir = l;
    if (awal >= akhir) { cout << "Tidak ada paket pada rentang tersebut.\n"; return; }
    vector<Paket> hasil(v.begin() + awal, v.begin() + akhir);
    cetakDaftar(hasil);
}

inline void menuSearching() {
    cout << "\n1. Cari berdasarkan nama barang / kategori (Linear Search)\n"
            "2. Cari berdasarkan rentang biaya (Binary Search)\n";
    int p = (int)bacaAngka("Pilih: ");
    if (p == 1) cariNamaKategori();
    else if (p == 2) cariRentangBiaya();
    else cout << "Pilihan tidak valid.\n";
}
