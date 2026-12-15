// Zadanie 63: Kolejne jedynki (etap III, 2018/2019)
// Najmniejsze m >= n z k kolejnymi jedynkami w zapisie binarnym.
// Dla każdej pozycji p: ustawiamy bity p..p+k-1, zerujemy niższe; bierzemy minimum >= n.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

bool ma_serie(ull n, int k) {
    int c = 0;
    for (int b = 0; b < 63; b++) { c = (n >> b & 1) ? c + 1 : 0; if (c >= k) return true; }
    return false;
}

int main() {
    ull n; int k; cin >> n >> k;
    if (ma_serie(n, k)) { cout << n << "\n"; return 0; }
    ull maska = (1ULL << k) - 1, best = ULLONG_MAX;
    for (int p = 0; p + k <= 62; p++) {
        ull kand = ((n | (maska << p)) >> p) << p;
        if (kand >= n) best = min(best, kand);
    }
    cout << best << "\n";
}
