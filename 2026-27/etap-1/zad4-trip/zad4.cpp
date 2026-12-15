// Zadanie 04: Trip (etap I, 2026/2027)
// Najkrótsza ścieżka z s do d o ściśle malejących wagach krawędzi.
#include <bits/stdc++.h>
using namespace std;

struct Kraw { int a, b, w; };

int main() {
    int v, e, s, d;
    cin >> v >> e >> s >> d;
    vector<Kraw> k(e);
    for (auto& x : k) cin >> x.a >> x.b >> x.w;
    // Od najcięższej do najlżejszej krawędzi.
    sort(k.begin(), k.end(), [](const Kraw& x, const Kraw& y) { return x.w > y.w; });

    const int INF = INT_MAX / 2;
    vector<int> dist(v, INF);
    dist[s] = 0;
    for (int i = 0; i < e;) {
        int j = i;
        while (j < e && k[j].w == k[i].w) j++;  // grupa równych wag
        vector<int> nowe = dist;                // równych wag nie wolno łączyć
        for (int t = i; t < j; t++) {
            nowe[k[t].b] = min(nowe[k[t].b], dist[k[t].a] + k[t].w);
            nowe[k[t].a] = min(nowe[k[t].a], dist[k[t].b] + k[t].w);
        }
        dist = nowe;
        i = j;
    }
    if (dist[d] >= INF) cout << "BRAK\n";
    else cout << dist[d] << "\n";
    return 0;
}
