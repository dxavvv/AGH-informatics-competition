// Zadanie 33: Król i pionki (etap I, 2019/2020)
// Najkrótsza droga króla (0,0) -> wszystkie pionki -> (N-1,N-1); odległość
// Czebyszewa. Dla M <= 18 dokładnie (Held-Karp), dla większego M heurystyka
// (najbliższy sąsiad + 2-opt) – wynik może być nieoptymalny (problem NP-trudny).
#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> P;

int odl(P a, P b) { return max(abs(a.first - b.first), abs(a.second - b.second)); }

int main() {
    int n, m;
    cin >> n >> m;
    set<P> zb;
    for (int i = 0; i < m; i++) { int w, k; cin >> w >> k; zb.insert({w, k}); }
    vector<P> p(zb.begin(), zb.end());
    m = p.size();
    P start{0, 0}, koniec{n - 1, n - 1};
    if (m == 0) { cout << odl(start, koniec) << "\n"; return 0; }
    if (m <= 18) {
        const int INF = 1e9;
        vector<vector<int>> dp(1 << m, vector<int>(m, INF));
        for (int i = 0; i < m; i++) dp[1 << i][i] = odl(start, p[i]);
        for (int mask = 1; mask < (1 << m); mask++)
            for (int i = 0; i < m; i++) {
                int v = dp[mask][i];
                if (v == INF) continue;
                for (int j = 0; j < m; j++)
                    if (!(mask >> j & 1)) {
                        int& t = dp[mask | 1 << j][j];
                        t = min(t, v + odl(p[i], p[j]));
                    }
            }
        int best = INF;
        for (int i = 0; i < m; i++) best = min(best, dp[(1 << m) - 1][i] + odl(p[i], koniec));
        cout << best << "\n";
        return 0;
    }
    vector<P> trasa = {start}, reszta = p;
    while (!reszta.empty()) {
        int bi = 0;
        for (int i = 1; i < (int)reszta.size(); i++)
            if (odl(trasa.back(), reszta[i]) < odl(trasa.back(), reszta[bi])) bi = i;
        trasa.push_back(reszta[bi]);
        reszta.erase(reszta.begin() + bi);
    }
    trasa.push_back(koniec);
    bool poprawa = true;
    while (poprawa) {
        poprawa = false;
        for (int i = 1; i + 1 < (int)trasa.size(); i++)
            for (int j = i + 1; j + 1 < (int)trasa.size(); j++) {
                int przed = odl(trasa[i - 1], trasa[i]) + odl(trasa[j], trasa[j + 1]);
                int po = odl(trasa[i - 1], trasa[j]) + odl(trasa[i], trasa[j + 1]);
                if (po < przed) { reverse(trasa.begin() + i, trasa.begin() + j + 1); poprawa = true; }
            }
    }
    int suma = 0;
    for (size_t i = 0; i + 1 < trasa.size(); i++) suma += odl(trasa[i], trasa[i + 1]);
    cout << suma << "\n";
    return 0;
}
