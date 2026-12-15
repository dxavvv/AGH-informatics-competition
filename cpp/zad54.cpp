// Zadanie 54: Last Digit (etap III, 2020/2021)
// Szukamy X: X + X/10 + X/100 + ... = S. Funkcja jest ściśle rosnąca -> wyszukiwanie binarne.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

ull g(ull x) { ull s = 0; while (x) { s += x; x /= 10; } return s; }

int main() {
    ull s; cin >> s;
    ull lo = 1, hi = s;
    while (lo < hi) {
        ull mid = lo + (hi - lo) / 2;
        if (g(mid) >= s) hi = mid; else lo = mid + 1;
    }
    if (g(lo) == s) cout << lo << "\n"; else cout << -1 << "\n";
}
