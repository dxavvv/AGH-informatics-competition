// Zadanie 43: Woda (etap III, 2024/2025)
// Warstwy = liczba przelań (<= 8); dla każdego stanu najmniejszy łączny koszt (litry).
#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int n;
int c[6];

ull kod(const array<int, 6>& s) { ull k = 0; for (int i = 0; i < n; i++) k = k * 128 + s[i]; return k; }

int main() {
    cin >> n;
    for (int i = 0; i < n; i++) cin >> c[i];
    array<int, 6> start{};
    start[0] = c[0];
    unordered_map<ull, pair<array<int, 6>, int>> najlepsze;  // kod -> (stan, koszt)
    najlepsze[kod(start)] = {start, 0};
    for (int krok = 0; krok < 8; krok++) {
        auto nowe = najlepsze;
        for (auto& [k, sk] : najlepsze) {
            auto& [st, koszt] = sk;
            for (int i = 0; i < n; i++) {
                if (st[i] == 0) continue;
                for (int j = 0; j < n; j++) {
                    if (i == j) continue;
                    int ile = min(st[i], c[j] - st[j]);
                    if (ile <= 0) continue;
                    array<int, 6> t = st;
                    t[i] -= ile;
                    t[j] += ile;
                    ull kk = kod(t);
                    auto it = nowe.find(kk);
                    if (it == nowe.end() || koszt + ile < it->second.second) nowe[kk] = {t, koszt + ile};
                }
            }
        }
        najlepsze = move(nowe);
    }
    int wynik = INT_MAX;
    for (auto& [k, sk] : najlepsze)
        for (int i = 0; i < n; i++)
            if (sk.first[i] == 1) wynik = min(wynik, sk.second);
    if (wynik == INT_MAX) cout << "BRAK\n";
    else cout << wynik << "\n";
    return 0;
}
