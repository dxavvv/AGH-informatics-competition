// Zadanie 51: Przedziały (etap III, 2022/2023)
// Przedział zawierający najwięcej innych: sortujemy malejąco po a (grupy równych a)
// i drzewem Fenwicka po b liczymy dodane przedziały z b_j <= b_i.
#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int Y;
vector<int> fen;

void dodaj(int i) { for (i++; i <= Y + 1; i += i & -i) fen[i]++; }
int suma(int i) { int s = 0; for (i++; i > 0; i -= i & -i) s += fen[i]; return s; }

int main() {
    int X;
    cin >> X >> Y;
    vector<pair<int, int>> p(X);
    ull st = 6;
    for (int i = 0; i < X; i++) {
        int a, b;
        do {
            st = (st * 134775813ULL + 1) % 4294967296ULL;
            a = st % Y;
            st = (st * 134775813ULL + 1) % 4294967296ULL;
            b = st % Y;
        } while (b >= a);   // zgodnie z treścią: powtarzaj, dopóki (b>=a)
        p[i] = {a, b};
    }
    fen.assign(Y + 2, 0);
    sort(p.begin(), p.end(), [](auto& x, auto& y) { return x.first > y.first; });
    int najlepszy = 0;
    for (int i = 0; i < X;) {
        int j = i;
        while (j < X && p[j].first == p[i].first) { dodaj(p[j].second); j++; }
        for (int t = i; t < j; t++) najlepszy = max(najlepszy, suma(p[t].second) - 1);
        i = j;
    }
    cout << najlepszy << "\n";
    return 0;
}
