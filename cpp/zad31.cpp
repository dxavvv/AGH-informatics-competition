// Zadanie 31: Ukryte liczby pierwsze (etap I, 2019/2020)
// Z każdego wiersza jedna cyfra; liczymy różne liczby pierwsze (zera wiodące dozwolone).
#include <bits/stdc++.h>
using namespace std;

int R, C;
vector<string> m;
vector<char> pierwsza, juz;
int wynik = 0;

void rek(int w, int wartosc) {
    if (w == R) {
        if (pierwsza[wartosc] && !juz[wartosc]) { juz[wartosc] = 1; wynik++; }
        return;
    }
    for (char c : m[w]) rek(w + 1, wartosc * 10 + (c - '0'));
}

int main() {
    cin >> R >> C;
    m.resize(R);
    for (auto& s : m) cin >> s;
    int gran = 1;
    for (int i = 0; i < R; i++) gran *= 10;
    pierwsza.assign(gran, 1);
    juz.assign(gran, 0);
    pierwsza[0] = 0;
    if (gran > 1) pierwsza[1] = 0;
    for (long long i = 2; i * i < gran; i++)
        if (pierwsza[i]) for (long long j = i * i; j < gran; j += i) pierwsza[j] = 0;
    rek(0, 0);
    cout << wynik << "\n";
    return 0;
}
