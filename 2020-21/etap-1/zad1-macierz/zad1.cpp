// Zadanie 24: Macierz – rotacje, zapytania, aktualizacje (etap I, 2020/2021)
// Pamiętamy łączną liczbę obrotów (w prawo) mod 4; zapytania tłumaczymy na
// współrzędne macierzy początkowej, aktualizacje dotyczą macierzy początkowej.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> a(n, vector<int>(n));
    for (auto& w : a) for (int& x : w) scanf("%d", &x);
    long long obroty = 0;
    while (m--) {
        char t;
        scanf(" %c", &t);
        if (t == 'A') {
            long long s;
            scanf("%lld", &s);
            obroty += s / 90;
        } else if (t == 'Q') {
            int r, c;
            scanf("%d %d", &r, &c);
            int k = ((obroty % 4) + 4) % 4;
            while (k--) { int nr = n - 1 - c, nc = r; r = nr; c = nc; }
            printf("%d\n", a[r][c]);
        } else {
            int r, c, v;
            scanf("%d %d %d", &r, &c, &v);
            a[r][c] = v;
        }
    }
    return 0;
}
