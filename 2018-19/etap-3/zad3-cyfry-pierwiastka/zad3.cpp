// Zadanie 61: Cyfry pierwiastka (etap III, 2018/2019)
// Liczymy isqrt(m * 10^(2n)) na liczbach wielocyfrowych (metoda cyfra po cyfrze, dzielenie
// "szkolne"), by uniknąć bibliotek wielkich liczb; sumujemy ostatnie n cyfr.
#include <bits/stdc++.h>
using namespace std;

// Pierwiastek całkowity cyfra po cyfrze: pary cyfr liczby m*10^(2n) (wielkie liczby jako wektory).
typedef vector<int> Big;  // cyfry little-endian

Big mul_small(Big a, int k) {
    long long c = 0;
    for (auto &x : a) { long long v = (long long)x * k + c; x = v % 10; c = v / 10; }
    while (c) { a.push_back(c % 10); c /= 10; }
    return a;
}
void trim(Big &a) { while (a.size() > 1 && a.back() == 0) a.pop_back(); }
int cmp(Big a, Big b) {
    trim(a); trim(b);
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (int i = (int)a.size() - 1; i >= 0; i--) if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    return 0;
}
Big sub(Big a, const Big &b) {
    int c = 0;
    for (size_t i = 0; i < a.size(); i++) {
        int v = a[i] - c - (i < b.size() ? b[i] : 0);
        c = v < 0; if (c) v += 10;
        a[i] = v;
    }
    trim(a); return a;
}

int main() {
    long long m; int n; cin >> m >> n;
    string t = to_string(m);
    if (t.size() % 2) t = "0" + t;
    t += string(2 * n, '0');
    Big r = {0}, p = {0};  // reszta, dotychczasowy pierwiastek
    string wynik;
    for (size_t i = 0; i < t.size(); i += 2) {
        // r = r*100 + dwie cyfry
        Big nr = mul_small(r, 100);
        int dwie = (t[i] - '0') * 10 + (t[i + 1] - '0');
        Big dd; int tmp = dwie; do { dd.push_back(tmp % 10); tmp /= 10; } while (tmp);
        // dodawanie
        int c = 0; Big s;
        for (size_t j = 0; j < max(nr.size(), dd.size()) || c; j++) {
            int v = c + (j < nr.size() ? nr[j] : 0) + (j < dd.size() ? dd[j] : 0);
            s.push_back(v % 10); c = v / 10;
        }
        r = s;
        // szukamy największej cyfry x: (20p + x) * x <= r
        Big p20 = mul_small(p, 20);
        int x = 0;
        for (int cand = 9; cand >= 0; cand--) {
            Big y = p20;  // 20p + cand
            int cc = cand;
            for (size_t j = 0; j < y.size() && cc; j++) { int v = y[j] + cc; y[j] = v % 10; cc = v / 10; }
            while (cc) { y.push_back(cc % 10); cc /= 10; }
            y = mul_small(y, cand);
            if (cmp(y, r) <= 0) { x = cand; r = sub(r, y); break; }
        }
        // p = p*10 + x
        p.insert(p.begin(), x); trim(p);
        wynik += char('0' + x);
    }
    string cyfry = wynik.substr(wynik.size() - n);
    int suma = 0;
    for (char ch : cyfry) suma += ch - '0';
    cout << suma << "\n";
}
