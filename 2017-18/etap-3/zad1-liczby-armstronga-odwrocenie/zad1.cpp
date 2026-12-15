// Zadanie 65: Liczby Armstronga – odwrócenie (etap III, 2017/2018)
// N = liczba cyfr n. Przeglądamy multizbiory N cyfr (rekurencja), sumujemy N-te potęgi;
// dla pasujących bierzemy cyfry malejąco (największa liczba).
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int k;
ull n, pot[10], best = 0;
bool jest = false;
vector<int> cyf;

void rek(int d, int zostalo, ull suma) {
    if (suma > n) return;
    if (d < 0) {
        if (zostalo == 0 && suma == n && cyf.size() && cyf[0] != 0) {
            ull v = 0;
            for (int c : cyf) v = v * 10 + c;
            if (!jest || v > best) { best = v; jest = true; }
        }
        return;
    }
    // ile razy cyfra d (od 9 w dół, stąd malejąco)
    for (int c = zostalo; c >= 0; c--) {
        for (int i = 0; i < c; i++) cyf.push_back(d);
        rek(d - 1, zostalo - c, suma + c * pot[d]);
        for (int i = 0; i < c; i++) cyf.pop_back();
    }
}

int main() {
    cin >> n;
    k = to_string(n).size();
    for (int d = 0; d < 10; d++) { pot[d] = 1; for (int i = 0; i < k; i++) pot[d] *= d; }
    rek(9, k, 0);
    cout << (jest ? (long long)best : -1LL) << "\n";
}
