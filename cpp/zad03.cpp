// Zadanie 03: Binary sequences (etap I, 2026/2027)
// Układamy zapisy binarne liczb z przesunięciami tak, by na żadnej pozycji
// nie było więcej niż jednej jedynki. Minimalna długość tablicy lub BRAK (>64).
#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const int MAKS = 64;

struct Ciag { int x, d; ull m; };  // liczba, długość zapisu, maska jedynek

vector<Ciag> c;
int dlugosc;
set<tuple<int, ull, int>> porazki;  // zapamiętane nieudane stany

// Czy da się ułożyć ciągi i, i+1, ... w tablicy długości `dlugosc`.
bool szukaj(int i, ull zajete, int start) {
    if (i == (int)c.size()) return true;
    auto klucz = make_tuple(i, zajete, start);
    if (porazki.count(klucz)) return false;
    // Identyczne liczby układamy w rosnących przesunięciach (bez symetrii).
    int od = (i > 0 && c[i - 1].x == c[i].x) ? start : 0;
    for (int p = od; p + c[i].d <= dlugosc; p++) {
        ull m = c[i].m << p;
        if (!(zajete & m) && szukaj(i + 1, zajete | m, p + 1)) return true;
    }
    porazki.insert(klucz);
    return false;
}

int main() {
    int n;
    cin >> n;
    int jedynki = 0, maxd = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        Ciag t{x, 0, 0};
        // i-ty znak zapisu binarnego (od najstarszego bitu) <-> bit i maski
        for (int b = 7; b >= 0; b--)
            if ((x >> b) & 1) {
                if (t.d == 0) t.d = b + 1;
                t.m |= 1ULL << (t.d - 1 - b);
            }
        jedynki += __builtin_popcountll(t.m);
        maxd = max(maxd, t.d);
        c.push_back(t);
    }
    if (jedynki > MAKS) { cout << "BRAK\n"; return 0; }
    // Najpierw ciągi z największą liczbą jedynek.
    sort(c.begin(), c.end(), [](const Ciag& a, const Ciag& b) {
        int pa = __builtin_popcountll(a.m), pb = __builtin_popcountll(b.m);
        if (pa != pb) return pa > pb;
        if (a.d != b.d) return a.d > b.d;
        return a.x < b.x;
    });
    for (dlugosc = max(jedynki, maxd); dlugosc <= MAKS; dlugosc++) {
        porazki.clear();
        if (szukaj(0, 0, 0)) { cout << dlugosc << "\n"; return 0; }
    }
    cout << "BRAK\n";
    return 0;
}
