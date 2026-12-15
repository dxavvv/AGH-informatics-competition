// Zadanie 41: Ciąg (etap III, 2024/2025)
// Podział ciągu liczb pierwszych na kawałki, których sumy tworzą rosnący ciąg
// geometryczny (>=3 wyrazy) o najmniejszym ilorazie. Po wyborze dwóch pierwszych
// kawałków reszta jest wyznaczona (sumy prefiksowe). Sumy do 10^20 -> __int128.
#include <bits/stdc++.h>
using namespace std;

typedef unsigned __int128 U;

string napis(U x) {
    if (x == 0) return "0";
    string s;
    while (x) { s += char('0' + (int)(x % 10)); x /= 10; }
    reverse(s.begin(), s.end());
    return s;
}

U nwd(U a, U b) { while (b) { U t = a % b; a = b; b = t; } return a; }

// porównanie a/b z c/d (wszystkie dodatnie) bez przepełnienia
int porownaj(U a, U b, U c, U d) {
    U qa = a / b, qc = c / d;
    if (qa != qc) return qa < qc ? -1 : 1;
    U ra = a % b, rc = c % d;
    if (ra == 0 && rc == 0) return 0;
    if (ra == 0) return -1;
    if (rc == 0) return 1;
    return porownaj(d, rc, b, ra);
}

int main() {
    int n;
    cin >> n;
    vector<U> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        U x = 0;
        for (char c : s) x = x * 10 + (c - '0');
        pref[i + 1] = pref[i] + x;
    }
    map<U, int> poz;
    for (int i = 0; i <= n; i++) poz[pref[i]] = i;
    bool jest = false;
    U b1 = 0, b2 = 0;
    for (int i = 1; i < n; i++)
        for (int j = i + 1; j <= n; j++) {
            U a1 = pref[i], a2 = pref[j] - pref[i];
            if (a2 <= a1) continue;
            U g = nwd(a1, a2), p = a2 / g, q = a1 / g;  // iloraz p/q
            int koniec = j, liczba = 2;
            U a = a2;
            bool ok = true;
            while (koniec < n) {
                if (a % q) { ok = false; break; }
                U x = a / q;
                if (x > (pref[n] - pref[koniec]) / p) { ok = false; break; }  // przekroczy koniec
                a = x * p;
                auto it = poz.find(pref[koniec] + a);
                if (it == poz.end()) { ok = false; break; }
                koniec = it->second;
                liczba++;
            }
            if (ok && koniec == n && liczba >= 3 &&
                (!jest || porownaj(a2, a1, b2, b1) < 0)) {
                jest = true; b1 = a1; b2 = a2;
            }
        }
    if (jest) cout << napis(b1) << " " << napis(b2) << "\n";
    else cout << "BRAK\n";
    return 0;
}
