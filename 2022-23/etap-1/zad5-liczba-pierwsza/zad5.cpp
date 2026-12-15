// Zadanie 22: Liczba pierwsza (etap I, 2022/2023)
// Najmniejsza liczba pierwsza o sumie cyfr N i cyfrach niemalejących
// (przeglądamy długości rosnąco; do 18 cyfr, by mieścić się w 64 bitach).
#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef unsigned __int128 U;

ull potega(ull a, ull e, ull m) {
    ull w = 1;
    a %= m;
    while (e) {
        if (e & 1) w = (U)w * a % m;
        a = (U)a * a % m;
        e >>= 1;
    }
    return w;
}

bool pierwsza(ull n) {  // deterministyczny Miller-Rabin dla ull
    if (n < 2) return false;
    for (ull p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0) return n == p;
    }
    ull d = n - 1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; s++; }
    for (ull a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        ull x = potega(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int i = 0; i < s - 1 && !ok; i++) {
            x = (U)x * x % n;
            if (x == n - 1) ok = true;
        }
        if (!ok) return false;
    }
    return true;
}

ull wynik = 0;

// Niemalejące ciągi cyfr: dl cyfr jeszcze do ustawienia, suma do uzyskania.
bool szukaj(int dl, int suma, int min_c, ull wartosc) {
    if (dl == 0) {
        if (suma == 0 && pierwsza(wartosc)) { wynik = wartosc; return true; }
        return false;
    }
    for (int c = min_c; c <= 9; c++) {
        if (c * dl > suma) break;
        if (suma - c > 9 * (dl - 1)) continue;
        if (szukaj(dl - 1, suma - c, c, wartosc * 10 + c)) return true;
    }
    return false;
}

int main() {
    int n;
    cin >> n;
    if (n % 3 == 0 && n != 3) { cout << "BRAK\n"; return 0; }
    for (int dl = (n + 8) / 9; dl <= 18; dl++)
        if (szukaj(dl, n, 1, 0)) { cout << wynik << "\n"; return 0; }
    cout << "BRAK\n";
    return 0;
}
