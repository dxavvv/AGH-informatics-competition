// Zadanie 53: Przelot (etap III, 2022/2023)
// Planety przy osobliwościach łączy wierzchołek pomocniczy krawędziami o wadze 0;
// Dijkstra z A do B.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, e, s, a, b;
    cin >> n >> e >> s >> a >> b;
    vector<vector<pair<int, int>>> g(n + 1);
    for (int i = 0; i < e; i++) {
        int u, v, t;
        cin >> u >> v >> t;
        g[u].push_back({v, t});
        g[v].push_back({u, t});
    }
    for (int i = 0; i < s; i++) {
        int p;
        cin >> p;
        g[p].push_back({n, 0});
        g[n].push_back({p, 0});
    }
    const long long INF = LLONG_MAX / 4;
    vector<long long> dist(n + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dist[a] = 0;
    pq.push({0, a});
    while (!pq.empty()) {
        auto [d, x] = pq.top();
        pq.pop();
        if (d > dist[x]) continue;
        for (auto [y, t] : g[x])
            if (d + t < dist[y]) { dist[y] = d + t; pq.push({dist[y], y}); }
    }
    if (dist[b] >= INF) cout << "BRAK\n";
    else cout << dist[b] << "\n";
    return 0;
}
