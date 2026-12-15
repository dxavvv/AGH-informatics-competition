// Zadanie 40: Bieg (etap III, 2024/2025)
// Dijkstra po stanach (wieś, czy napój wypity); czas w dziesiątych minuty.
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int v, e, s, t;
    cin >> v >> e >> s >> t;
    vector<vector<pair<int, int>>> g(v);
    for (int i = 0; i < e; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        g[a].push_back({b, w});
        g[b].push_back({a, w});
    }
    const ll INF = LLONG_MAX / 4;
    vector<array<ll, 2>> dist(v, {INF, INF});
    priority_queue<tuple<ll, int, int>, vector<tuple<ll, int, int>>, greater<>> pq;
    int f0 = (s % 7 == 0);
    dist[s][f0] = 0;
    pq.push({0, s, f0});
    while (!pq.empty()) {
        auto [d, x, f] = pq.top();
        pq.pop();
        if (d > dist[x][f]) continue;
        for (auto [y, w] : g[x]) {
            int nf = f || (y % 7 == 0);
            ll nd = d + (f ? w : 10LL * w);
            if (nd < dist[y][nf]) { dist[y][nf] = nd; pq.push({nd, y, nf}); }
        }
    }
    ll wynik = min(dist[t][0], dist[t][1]);
    printf("%lld.%lld\n", wynik / 10, wynik % 10);
    return 0;
}
