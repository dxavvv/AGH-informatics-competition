// Zadanie 36: Kwadrat magiczny (etap III, 2025/2026)
// Zamienione dwa pola: kandydaci to pola leżące na liniach o złej sumie;
// parę sprawdzamy w O(1) przez zmianę sum linii. Wynik: suma współrzędnych obu pól.
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<long long>> a;

vector<int> linie(int r, int c) {  // wiersze 0..n-1, kolumny n..2n-1, przekątne 2n, 2n+1
    vector<int> l = {r, n + c};
    if (r == c) l.push_back(2 * n);
    if (r + c == n - 1) l.push_back(2 * n + 1);
    return l;
}

int main() {
    cin >> n;
    a.assign(n, vector<long long>(n));
    long long calosc = 0;
    for (auto& w : a) for (auto& x : w) { cin >> x; calosc += x; }
    long long s = calosc / n;
    vector<long long> sumy(2 * n + 2, 0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            sumy[i] += a[i][j];
            sumy[n + j] += a[i][j];
            if (i == j) sumy[2 * n] += a[i][j];
            if (i + j == n - 1) sumy[2 * n + 1] += a[i][j];
        }
    set<int> zle;
    for (int i = 0; i < 2 * n + 2; i++) if (sumy[i] != s) zle.insert(i);
    if (zle.empty()) { cout << 0 << "\n"; return 0; }
    vector<pair<int, int>> kand;
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            for (int l : linie(r, c)) if (zle.count(l)) { kand.push_back({r, c}); break; }
    for (size_t x = 0; x < kand.size(); x++)
        for (size_t y = x + 1; y < kand.size(); y++) {
            auto [r1, c1] = kand[x];
            auto [r2, c2] = kand[y];
            long long delta = a[r2][c2] - a[r1][c1];
            if (delta == 0) continue;
            map<int, long long> zm;
            for (int l : linie(r1, c1)) zm[l] += delta;
            for (int l : linie(r2, c2)) zm[l] -= delta;
            bool ok = true;
            for (int l : zle) if (!zm.count(l)) { ok = false; break; }
            for (auto& [l, d] : zm) if (sumy[l] + d != s) { ok = false; break; }
            if (ok) { cout << r1 + c1 + r2 + c2 << "\n"; return 0; }
        }
    cout << -1 << "\n";
    return 0;
}
