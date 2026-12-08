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

// deklarasi awal (fungsi graf didefinisikan di bagian Orang 3)
void dijkstra(int src, vector<int> &dist, vector<int> &par);
vector<int> bangunRute(int tujuan, const vector<int> &par);
string strRute(const vector<int> &r);

// ======================= UTILITAS =======================
string formatRp(long long x) {
    string s = to_string(x), r;
    int c = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        r += s[i];
        if (++c % 3 == 0 && i > 0) r += '.';
    }
    reverse(r.begin(), r.end());
    return "Rp " + r;
}

string lower(string s) {
    for (auto &c : s) c = tolower((unsigned char)c);
    return s;
}

string bacaLine(const string &prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

long long bacaAngka(const string &prompt, long long def = -1) {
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

// ======================= DATA =======================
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

//  HASH TABLE (chaining) 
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
    vector<T *> semua() {  // urut berdasarkan bucket
        vector<T *> r;
        for (int i = 0; i < UKURAN; i++)
            for (auto &p : tabel[i]) r.push_back(&p.second);
        return r;
    }
};

HashTable<Paket> tabelPaket;
HashTable<Transaksi> tabelTransaksi;
vector<int> idPaketUrut;  // urutan input awal (array)
vector<int> manifest;     // daftar muatan kurir (array)
int nextTrxId = 5001;

// GRAF 
struct Edge { int u, v, w; };
vector<Edge> daftarEdge = {
    {0, 1, 4}, {0, 2, 6}, {0, 3, 5}, {1, 4, 7}, {1, 5, 3}, {2, 3, 2},
    {2, 6, 8}, {3, 5, 6}, {3, 6, 4}, {4, 7, 5}, {4, 8, 9}, {5, 7, 4},
    {5, 9, 10}, {6, 9, 3}, {7, 8, 2}, {8, 9, 6}};
vector<pair<int, int>> adj[JUMLAH_KOTA];

void bangunGraf() {
    for (auto &e : daftarEdge) {
        adj[e.u].push_back({e.v, e.w});
        adj[e.v].push_back({e.u, e.w});
    }
    for (int i = 0; i < JUMLAH_KOTA; i++) sort(adj[i].begin(), adj[i].end());
}

void isiDataAwal() {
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

vector<Paket> ambilSemuaPaket() {
    vector<Paket> r;
    for (int id : idPaketUrut) r.push_back(*tabelPaket.find(id));
    return r;
}

void cetakHeader() {
    cout << left << setw(6) << "ID" << setw(30) << "Nama Barang" << setw(12)
         << "Kategori" << setw(14) << "Biaya Dasar" << "Status\n";
    cout << string(72, '-') << "\n";
}
void cetakPaket(const Paket &p) {
    cout << left << setw(6) << p.id << setw(30) << p.nama << setw(12)
         << p.kategori << setw(14) << formatRp(p.biaya)
         << (p.terkirim ? "Terkirim" : "Gudang") << "\n";
}
void cetakDaftar(const vector<Paket> &v) {
    cetakHeader();
    for (auto &p : v) cetakPaket(p);
    cout << "Total: " << v.size() << " paket\n";
}

// 1. SORTING (Merge Sort) 
template <typename Cmp>
void mergeSort(vector<Paket> &a, int l, int r, Cmp lebihKecil) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSort(a, l, m, lebihKecil);
    mergeSort(a, m + 1, r, lebihKecil);
    vector<Paket> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r)
        tmp.push_back(lebihKecil(a[j], a[i]) ? a[j++] : a[i++]);  // stabil
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = l; k <= r; k++) a[k] = tmp[k - l];
}

void menuSorting() {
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

//  2. HASH SEARCH 
void cariById() {
    int id = (int)bacaAngka("\nMasukkan ID Paket / No. Resi: ");
    Paket *p = tabelPaket.find(id);
    if (!p) { cout << "Paket dengan ID " << id << " tidak ditemukan.\n"; return; }
    cout << "\nDetail Paket (ditemukan via Hash Table, bucket " << id % 31 << ")\n";
    cout << "  ID          : " << p->id << "\n  Nama Barang : " << p->nama
         << "\n  Kategori    : " << p->kategori << "\n  Biaya Dasar : "
         << formatRp(p->biaya) << "\n  Status      : "
         << (p->terkirim ? "Sudah dikirim" : "Di gudang") << "\n";
}

//  3. SEARCHING (Linear & Binary) 
void cariNamaKategori() {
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

void cariRentangBiaya() {
    cout << "\n=== CARI RENTANG BIAYA (Binary Search) ===\n";
    long long lo = bacaAngka("Biaya minimum (Rp): ");
    long long hi = bacaAngka("Biaya maksimum (Rp): ");
    if (lo > hi) swap(lo, hi);
    vector<Paket> v = ambilSemuaPaket();
    mergeSort(v, 0, v.size() - 1, [](const Paket &a, const Paket &b) { return a.biaya < b.biaya; });
    int n = v.size();
    // lower bound: indeks pertama dengan biaya >= lo
    int l = 0, r = n;
    while (l < r) { int m = (l + r) / 2; if (v[m].biaya >= lo) r = m; else l = m + 1; }
    int awal = l;
    // upper bound: indeks pertama dengan biaya > hi
    l = awal; r = n;
    while (l < r) { int m = (l + r) / 2; if (v[m].biaya > hi) r = m; else l = m + 1; }
    int akhir = l;
    if (awal >= akhir) { cout << "Tidak ada paket pada rentang tersebut.\n"; return; }
    vector<Paket> hasil(v.begin() + awal, v.begin() + akhir);
    cetakDaftar(hasil);
}

void menuSearching() {
    cout << "\n1. Cari berdasarkan nama barang / kategori (Linear Search)\n"
            "2. Cari berdasarkan rentang biaya (Binary Search)\n";
    int p = (int)bacaAngka("Pilih: ");
    if (p == 1) cariNamaKategori();
    else if (p == 2) cariRentangBiaya();
    else cout << "Pilihan tidak valid.\n";
}

//  4. MANIFEST & TRANSAKSI 
void tambahKeManifest() {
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

void hapusDariManifest() {
    int id = (int)bacaAngka("\nID paket yang dihapus dari muatan: ");
    auto it = find(manifest.begin(), manifest.end(), id);
    if (it == manifest.end()) { cout << "Paket tidak ada di manifest.\n"; return; }
    manifest.erase(it);
    cout << "Paket " << id << " dihapus dari manifest.\n";
}

void lihatManifest() {
    if (manifest.empty()) { cout << "\nManifest kosong.\n"; return; }
    vector<Paket> v;
    long long total = 0;
    for (int id : manifest) { v.push_back(*tabelPaket.find(id)); total += v.back().biaya; }
    cout << "\n=== MANIFEST KURIR ===\n";
    cetakDaftar(v);
    cout << "Subtotal biaya dasar: " << formatRp(total) << "\n";
}

void prosesPengiriman() {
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

void lihatRiwayat() {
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

void menuManifest() {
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

// 5. BFS & DFS
void bfs(int start) {
    vector<bool> vis(JUMLAH_KOTA, false);
    queue<int> q;
    q.push(start); vis[start] = true;
    cout << "BFS : ";
    bool pertama = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << (pertama ? "" : " -> ") << u; pertama = false;
        for (auto [v, w] : adj[u])
            if (!vis[v]) { vis[v] = true; q.push(v); }
    }
    cout << "\n";
}

void dfsRek(int u, vector<bool> &vis, bool &pertama) {
    vis[u] = true;
    cout << (pertama ? "" : " -> ") << u; pertama = false;
    for (auto [v, w] : adj[u])
        if (!vis[v]) dfsRek(v, vis, pertama);
}

void simulasiTraversal() {
    cout << "\n=== SIMULASI PENELUSURAN JARINGAN CABANG (dari Gudang Pusat 0) ===\n";
    bfs(0);
    vector<bool> vis(JUMLAH_KOTA, false);
    bool pertama = true;
    cout << "DFS : ";
    dfsRek(0, vis, pertama);
    cout << "\n(Tetangga dikunjungi berurutan dari nomor kota terkecil)\n";
}

//  SHORTEST PATH (Dijkstra) 
void dijkstra(int src, vector<int> &dist, vector<int> &par) {
    dist.assign(JUMLAH_KOTA, INT_MAX);
    par.assign(JUMLAH_KOTA, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u])
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                par[v] = u;
                pq.push({dist[v], v});
            }
    }
}

vector<int> bangunRute(int tujuan, const vector<int> &par) {
    vector<int> r;
    for (int v = tujuan; v != -1; v = par[v]) r.push_back(v);
    reverse(r.begin(), r.end());
    return r;
}

string strRute(const vector<int> &r) {
    string s;
    for (size_t i = 0; i < r.size(); i++) s += (i ? " -> " : "") + to_string(r[i]);
    return s;
}

// 6. SHORTEST PATH 
void hitungRuteTerpendek() {
    int tujuan = (int)bacaAngka("\nKota tujuan (1-9): ");
    if (tujuan < 1 || tujuan >= JUMLAH_KOTA) { cout << "Kota tidak valid.\n"; return; }
    vector<int> dist, par;
    dijkstra(0, dist, par);
    auto rute = bangunRute(tujuan, par);
    cout << "\nRute terpendek : " << strRute(rute) << "\n"
         << "Jarak total    : " << dist[tujuan] << " km\n"
         << "Tarif          : " << formatRp(TARIF_PER_KM) << "/km\n"
         << "Ongkos kirim   : " << formatRp((long long)dist[tujuan] * TARIF_PER_KM) << "\n";
}

//  7. MST (Kruskal) 
int induk[JUMLAH_KOTA];
int cari(int x) { return induk[x] == x ? x : induk[x] = cari(induk[x]); }

void jalurDistribusiUtama() {
    vector<Edge> e = daftarEdge;
    sort(e.begin(), e.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });
    for (int i = 0; i < JUMLAH_KOTA; i++) induk[i] = i;
    int total = 0;
    cout << "\n=== JALUR DISTRIBUSI UTAMA (Minimum Spanning Tree - Kruskal) ===\n";
    int no = 1;
    for (auto &ed : e) {
        int a = cari(ed.u), b = cari(ed.v);
        if (a == b) continue;
        induk[a] = b;
        total += ed.w;
        cout << setw(2) << no++ << ". " << ed.u << " - " << ed.v << "  (" << ed.w << " km)\n";
    }
    cout << "Total jarak jalur    : " << total << " km\n"
         << "Biaya operasional    : " << formatRp((long long)total * TARIF_PER_KM) << "\n";
}

//  MAIN 
int main() {
    bangunGraf();
    isiDataAwal();
    while (true) {
        cout << 
                "      FASTTRACK LOGISTICS - ADMIN GUDANG\n"
               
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
