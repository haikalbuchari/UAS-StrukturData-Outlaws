#pragma once
#include "fitur_hash.h"

struct Edge { int u, v, w; };
vector<Edge> daftarEdge = {
    {0, 1, 4}, {0, 2, 6}, {0, 3, 5}, {1, 4, 7}, {1, 5, 3}, {2, 3, 2},
    {2, 6, 8}, {3, 5, 6}, {3, 6, 4}, {4, 7, 5}, {4, 8, 9}, {5, 7, 4},
    {5, 9, 10}, {6, 9, 3}, {7, 8, 2}, {8, 9, 6}};
vector<pair<int, int>> adj[JUMLAH_KOTA];

inline void bangunGraf() {
    for (auto &e : daftarEdge) {
        adj[e.u].push_back({e.v, e.w});
        adj[e.v].push_back({e.u, e.w});
    }
    for (int i = 0; i < JUMLAH_KOTA; i++) sort(adj[i].begin(), adj[i].end());
}

//  FITUR 5: PENELUSURAN JARINGAN CABANG (BFS & DFS)
inline void bfs(int start) {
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

inline void dfsRek(int u, vector<bool> &vis, bool &pertama) {
    vis[u] = true;
    cout << (pertama ? "" : " -> ") << u; pertama = false;
    for (auto [v, w] : adj[u])
        if (!vis[v]) dfsRek(v, vis, pertama);
}

inline void simulasiTraversal() {
    cout << "\n=== SIMULASI PENELUSURAN JARINGAN CABANG (dari Gudang Pusat 0) ===\n";
    bfs(0);
    vector<bool> vis(JUMLAH_KOTA, false);
    bool pertama = true;
    cout << "DFS : ";
    dfsRek(0, vis, pertama);
    cout << "\n(Tetangga dikunjungi berurutan dari nomor kota terkecil)\n";
}

// FITUR 6: RUTE TERPENDEK & ONGKOS KIRIM (Dijkstra)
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

inline void hitungRuteTerpendek() {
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

// FITUR 7: JALUR DISTRIBUSI UTAMA (MST - Kruskal)
int induk[JUMLAH_KOTA];
inline int cari(int x) { return induk[x] == x ? x : induk[x] = cari(induk[x]); }

inline void jalurDistribusiUtama() {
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
