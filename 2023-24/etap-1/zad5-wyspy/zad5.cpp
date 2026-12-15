// Zadanie 17: Wyspy (etap I, 2023/2024)
// Dijkstra po stanach (wyspa, ostatni koszt połączenia): kolejne połączenia
// muszą być różnych typów (8 samolot, 5 prom, 1 most).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, a, b;
    cin >> n >> a >> b;
    vector<vector<int>> m(n, vector<int>(n));
    for (auto& r : m) for (int& x : r) cin >> x;
    const int INF = 1e9;
    vector<array<int, 9>> dist(n);
    for (auto& d : dist) d.fill(INF);
    typedef tuple<int, int, int> T;  // koszt, wyspa, ostatni typ (0 = start)
    priority_queue<T, vector<T>, greater<T>> pq;
    dist[a][0] = 0;
    pq.push({0, a, 0});
    while (!pq.empty()) {
        auto [d, v, ost] = pq.top();
        pq.pop();
        if (d > dist[v][ost]) continue;
        if (v == b) { cout << d << "\n"; return 0; }
        for (int u = 0; u < n; u++) {
            int c = m[v][u];
            if (c && c != ost && d + c < dist[u][c]) {
                dist[u][c] = d + c;
                pq.push({d + c, u, c});
            }
        }
    }
    cout << -1 << "\n";
    return 0;
}
