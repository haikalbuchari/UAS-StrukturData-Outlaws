#pragma once
#include <algorithm>
#include <climits>
#include <iomanip>
#include <iostream>
#include <list>
#include <queue>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

const int TARIF_PER_KM = 4000;
const int JUMLAH_KOTA = 10;

void dijkstra(int src, vector<int> &dist, vector<int> &par);
vector<int> bangunRute(int tujuan, const vector<int> &par);
string strRute(const vector<int> &r);

inline string formatRp(long long x) {
    string s = to_string(x), r;
    int c = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        r += s[i];
        if (++c % 3 == 0 && i > 0) r += '.';
    }
    reverse(r.begin(), r.end());
    return "Rp " + r;
}

inline string lower(string s) {
    for (auto &c : s) c = tolower((unsigned char)c);
    return s;
}

inline string bacaLine(const string &prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

inline long long bacaAngka(const string &prompt, long long def = -1) {
    while (true) {
        string s = bacaLine(prompt);
        if (s.empty() && def != -1) return def;
        try {
            size_t pos;
            long long v = stoll(s, &pos);
            if (pos == s.size()) return v;
        } catch (...) {}
        cout << "  Input tidak valid, masukkan angka.\n";
    }
}

struct Paket {
    int id;
    string nama, kategori;
    long long biaya;
    bool terkirim = false;
};

struct Transaksi {
    int id;
    vector<Paket> daftarPaket;
    int tujuan;
    int jarak;
    long long biayaPaket, ongkirRute, total;
    vector<int> rute;
};

template <typename T>
class HashTable {
    static const int UKURAN = 31;
    list<pair<int, T>> tabel[UKURAN];
    int jumlah = 0;
    int hashFn(int key) const { return key % UKURAN; }

   public:
    void insert(int key, const T &val) {
        auto &b = tabel[hashFn(key)];
        for (auto &p : b)
            if (p.first == key) { p.second = val; return; }
        b.push_back({key, val});
        jumlah++;
    }
    T *find(int key) {
        for (auto &p : tabel[hashFn(key)])
            if (p.first == key) return &p.second;
        return nullptr;
    }
    int size() const { return jumlah; }
    vector<T *> semua() {
        vector<T *> r;
        for (int i = 0; i < UKURAN; i++)
            for (auto &p : tabel[i]) r.push_back(&p.second);
        return r;
    }
};

HashTable<Paket> tabelPaket;
HashTable<Transaksi> tabelTransaksi;
vector<int> idPaketUrut;
vector<int> manifest;
int nextTrxId = 5001;

inline void isiDataAwal() {
    struct D { int id; const char *n, *k; long long b; };
    D data[] = {
        {101, "Laptop Kerja 14 Inch", "Elektronik", 45000},
        {102, "Monitor LED 24 Inch", "Elektronik", 65000},
        {103, "Keyboard Mechanical", "Elektronik", 25000},
        {104, "Powerbank 20.000 mAh", "Elektronik", 20000},
        {105, "Printer Inkjet", "Elektronik", 75000},
        {106, "Berkas Kontrak Kerja", "Dokumen", 15000},
        {107, "Ijazah & Transkrip", "Dokumen", 18000},
        {108, "Sertifikat Tanah", "Dokumen", 22000},
        {109, "Buku Katalog Produk", "Dokumen", 12000},
        {110, "Dokumen Pajak Tahunan", "Dokumen", 16000},
        {111, "Jaket Denim Tebal", "Pakaian", 28000},
        {112, "Sepatu Lari Olahraga", "Pakaian", 32000},
        {113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000},
        {114, "Tas Ransel Gunung", "Pakaian", 40000},
        {115, "Kaos Polos (1 Lusin)", "Pakaian", 35000},
        {116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000},
        {117, "Kue Kering Lebaran", "Makanan", 30000},
        {118, "Madu Hutan Murni", "Makanan", 26000},
        {119, "Keripik Pisang Cokelat", "Makanan", 14000},
        {120, "Rendang Kemasan Vakum", "Makanan", 28000}};
    for (auto &d : data) {
        Paket p{d.id, d.n, d.k, d.b, false};
        tabelPaket.insert(p.id, p);
        idPaketUrut.push_back(p.id);
    }
}

inline vector<Paket> ambilSemuaPaket() {
    vector<Paket> r;
    for (int id : idPaketUrut) r.push_back(*tabelPaket.find(id));
    return r;
}

inline void cetakHeader() {
    cout << left << setw(6) << "ID" << setw(30) << "Nama Barang" << setw(12)
         << "Kategori" << setw(14) << "Biaya Dasar" << "Status\n";
    cout << string(72, '-') << "\n";
}
inline void cetakPaket(const Paket &p) {
    cout << left << setw(6) << p.id << setw(30) << p.nama << setw(12)
         << p.kategori << setw(14) << formatRp(p.biaya)
         << (p.terkirim ? "Terkirim" : "Gudang") << "\n";
}
inline void cetakDaftar(const vector<Paket> &v) {
    cetakHeader();
    for (auto &p : v) cetakPaket(p);
    cout << "Total: " << v.size() << " paket\n";
}

// FITUR 2: PENCARIAN BERDASARKAN ID (Hash Table)
inline void cariById() {
    int id = (int)bacaAngka("\nMasukkan ID Paket / No. Resi: ");
    Paket *p = tabelPaket.find(id);
    if (!p) { cout << "Paket dengan ID " << id << " tidak ditemukan.\n"; return; }
    cout << "\nDetail Paket (ditemukan via Hash Table, bucket " << id % 31 << ")\n";
    cout << "  ID          : " << p->id << "\n  Nama Barang : " << p->nama
         << "\n  Kategori    : " << p->kategori << "\n  Biaya Dasar : "
         << formatRp(p->biaya) << "\n  Status      : "
         << (p->terkirim ? "Sudah dikirim" : "Di gudang") << "\n";
}

// FITUR 4: MANIFEST & RIWAYAT TRANSAKSI (Array & Hash)
inline void tambahKeManifest() {
    int id = (int)bacaAngka("\nID paket yang dimuat: ");
    Paket *p = tabelPaket.find(id);
    if (!p) { cout << "Paket tidak ditemukan.\n"; return; }
    if (p->terkirim) { cout << "Paket sudah pernah dikirim.\n"; return; }
    if (find(manifest.begin(), manifest.end(), id) != manifest.end()) {
        cout << "Paket sudah ada di manifest.\n"; return;
    }
    manifest.push_back(id);
    cout << "Paket " << id << " (" << p->nama << ") dimasukkan ke manifest.\n";
}

inline void hapusDariManifest() {
    int id = (int)bacaAngka("\nID paket yang dihapus dari muatan: ");
    auto it = find(manifest.begin(), manifest.end(), id);
    if (it == manifest.end()) { cout << "Paket tidak ada di manifest.\n"; return; }
    manifest.erase(it);
    cout << "Paket " << id << " dihapus dari manifest.\n";
}

inline void lihatManifest() {
    if (manifest.empty()) { cout << "\nManifest kosong.\n"; return; }
    vector<Paket> v;
    long long total = 0;
    for (int id : manifest) { v.push_back(*tabelPaket.find(id)); total += v.back().biaya; }
    cout << "\n=== MANIFEST KURIR ===\n";
    cetakDaftar(v);
    cout << "Subtotal biaya dasar: " << formatRp(total) << "\n";
}

inline void prosesPengiriman() {
    if (manifest.empty()) { cout << "\nManifest kosong, tidak ada yang diproses.\n"; return; }
    lihatManifest();
    int tujuan = (int)bacaAngka("Kota tujuan (1-9): ");
    if (tujuan < 1 || tujuan >= JUMLAH_KOTA) { cout << "Kota tujuan tidak valid.\n"; return; }
    vector<int> dist, par;
    dijkstra(0, dist, par);

    Transaksi t;
    t.id = nextTrxId++;
    t.tujuan = tujuan;
    t.jarak = dist[tujuan];
    t.rute = bangunRute(tujuan, par);
    t.biayaPaket = 0;
    for (int id : manifest) {
        Paket *p = tabelPaket.find(id);
        p->terkirim = true;
        t.daftarPaket.push_back(*p);
        t.biayaPaket += p->biaya;
    }
    t.ongkirRute = (long long)t.jarak * TARIF_PER_KM;
    t.total = t.biayaPaket + t.ongkirRute;
    tabelTransaksi.insert(t.id, t);
    manifest.clear();

    cout << "\nPengiriman berhasil diproses!\n"
         << "  ID Transaksi : TRX-" << t.id << "\n"
         << "  Rute         : " << strRute(t.rute) << "\n"
         << "  Jarak        : " << t.jarak << " km\n"
         << "  Biaya paket  : " << formatRp(t.biayaPaket) << "\n"
         << "  Ongkos rute  : " << formatRp(t.ongkirRute) << "\n"
         << "  TOTAL        : " << formatRp(t.total) << "\n";
}

inline void lihatRiwayat() {
    cout << "\n1. Detail berdasarkan ID Transaksi\n2. Daftar semua transaksi\n";
    int p = (int)bacaAngka("Pilih: ");
    if (p == 2) {
        auto semua = tabelTransaksi.semua();
        if (semua.empty()) { cout << "Belum ada transaksi.\n"; return; }
        sort(semua.begin(), semua.end(), [](Transaksi *a, Transaksi *b) { return a->id < b->id; });
        for (auto *t : semua)
            cout << "TRX-" << t->id << " | tujuan kota " << t->tujuan << " | "
                 << t->daftarPaket.size() << " paket | " << formatRp(t->total) << "\n";
        return;
    }
    if (p != 1) { cout << "Pilihan tidak valid.\n"; return; }
    int id = (int)bacaAngka("ID Transaksi (angka, mis. 5001): ");
    Transaksi *t = tabelTransaksi.find(id);
    if (!t) { cout << "Transaksi tidak ditemukan.\n"; return; }
    cout << "\n=== DETAIL TRX-" << t->id << " ===\n";
    cetakDaftar(t->daftarPaket);
    cout << "Rute   : " << strRute(t->rute) << " (" << t->jarak << " km)\n"
         << "Biaya paket : " << formatRp(t->biayaPaket) << "\n"
         << "Ongkos rute : " << formatRp(t->ongkirRute) << "\n"
         << "TOTAL       : " << formatRp(t->total) << "\n";
}

inline void menuManifest() {
    while (true) {
        cout << "\n=== MANIFEST & RIWAYAT TRANSAKSI ===\n"
                "1. Tambah paket ke manifest\n2. Hapus paket dari manifest\n"
                "3. Lihat manifest\n4. Proses pengiriman\n"
                "5. Riwayat transaksi\n0. Kembali\n";
        int p = (int)bacaAngka("Pilih: ");
        if (p == 0) return;
        switch (p) {
            case 1: tambahKeManifest(); break;
            case 2: hapusDariManifest(); break;
            case 3: lihatManifest(); break;
            case 4: prosesPengiriman(); break;
            case 5: lihatRiwayat(); break;
            default: cout << "Pilihan tidak valid.\n";
        }
    }
}
