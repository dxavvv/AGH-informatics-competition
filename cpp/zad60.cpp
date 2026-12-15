// Zadanie 60: Super palindromy pierwsze (etap III, 2018/2019)
// Budujemy od środka: rdzenie 2,3,5,7 (dł. 1) i 11 (dł. 2), potem dokładamy cyfrę d po obu stronach
// i zostawiamy liczby pierwsze (Miller–Rabin z __int128).
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

ull mulmod(ull a, ull b, ull m) { return (unsigned __int128)a * b % m; }
ull powmod(ull a, ull e, ull m) { ull r = 1; a %= m; while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; } return r; }

bool pierwsza(ull n) {
    if (n < 2) return false;
    for (ull p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) { if (n % p == 0) return n == p; }
    ull d = n - 1; int s = 0;
    while (d % 2 == 0) { d /= 2; s++; }
    for (ull a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        ull x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int i = 0; i < s - 1 && !ok; i++) { x = mulmod(x, x, n); if (x == n - 1) ok = true; }
        if (!ok) return false;
    }
    return true;
}

int main() {
    ull gran; cin >> gran;
    vector<pair<ull, int>> w = {{2, 1}, {3, 1}, {5, 1}, {7, 1}, {11, 2}};
    long long licznik = 0;
    while (!w.empty()) {
        vector<pair<ull, int>> nowa;
        for (auto [x, l] : w) {
            if (x < gran) licznik++;
            ull p10 = 1;
            for (int i = 0; i < l + 1; i++) p10 *= 10;
            for (ull d = 1; d <= 9; d++) {
                ull y = d * p10 + 10 * x + d;
                if (y < gran && pierwsza(y)) nowa.push_back({y, l + 2});
            }
        }
        w = nowa;
    }
    cout << licznik << "\n";
}
