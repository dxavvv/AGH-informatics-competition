// Zadanie 44: Ciąg arytmetyczny (etap III, 2023/2024)
// Odtwarzamy usunięte wyrazy ciągu arytmetycznego o największej różnicy d
// = NWD ułamków różnic: gcd(p/q, r/s) = gcd(p,r) / lcm(q,s). Liczby w __int128.
#include <bits/stdc++.h>
using namespace std;

typedef __int128 LL;

LL nwd(LL a, LL b) { if (a < 0) a = -a; if (b < 0) b = -b; while (b) { LL t = a % b; a = b; b = t; } return a; }

string napis(LL x) {
    if (x == 0) return "0";
    string s;
    bool ujemna = x < 0;
    if (ujemna) x = -x;
    while (x) { s += char('0' + (int)(x % 10)); x /= 10; }
    if (ujemna) s += '-';
    reverse(s.begin(), s.end());
    return s;
}

struct Ulamek {
    LL p, q;  // q > 0, nieskracalny
    Ulamek(LL p_ = 0, LL q_ = 1) {
        LL g = nwd(p_, q_);
        if (g == 0) g = 1;
        p = p_ / g; q = q_ / g;
        if (q < 0) { p = -p; q = -q; }
    }
};
Ulamek operator+(Ulamek a, Ulamek b) { return Ulamek(a.p * b.q + b.p * a.q, a.q * b.q); }
Ulamek operator-(Ulamek a, Ulamek b) { return Ulamek(a.p * b.q - b.p * a.q, a.q * b.q); }

int main() {
    int n;
    cin >> n;
    vector<Ulamek> a(n);
    for (auto& x : a) { long long l, m; cin >> l >> m; x = Ulamek(l, m); }
    vector<Ulamek> roznice;
    Ulamek g(0, 1);
    bool jest = false;
    for (int i = 0; i + 1 < n; i++) {
        Ulamek r = a[i + 1] - a[i];
        roznice.push_back(r);
        if (r.p == 0) continue;
        Ulamek ar(r.p < 0 ? -r.p : r.p, r.q);
        if (!jest) { g = ar; jest = true; }
        else {
            LL licznik = nwd(g.p, ar.p);
            LL mian = g.q / nwd(g.q, ar.q) * ar.q;  // lcm
            g = Ulamek(licznik, mian);
        }
    }
    vector<Ulamek> wynik;
    if (jest)
        for (int i = 0; i + 1 < n; i++) {
            Ulamek r = roznice[i];
            if (r.p == 0) continue;
            LL ar_p = r.p < 0 ? -r.p : r.p;
            LL k = (ar_p * g.q) / (r.q * g.p) - 1;  // |r| / g - 1 wstawionych
            Ulamek krok = r.p > 0 ? g : Ulamek(-g.p, g.q);
            for (LL j = 1; j <= k; j++) wynik.push_back(a[i] + Ulamek(krok.p * j, krok.q));
        }
    cout << wynik.size() << "\n";
    for (auto& x : wynik) cout << napis(x.p) << " " << napis(x.q) << "\n";
    return 0;
}
