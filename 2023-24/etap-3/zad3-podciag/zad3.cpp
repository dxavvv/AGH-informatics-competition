// Zadanie 46: Podciąg (etap III, 2023/2024)
// Fragment długości K (1<K<N), między elementami naprzemiennie + i *; szukamy
// wyrażenia będącego liczbą pierwszą o największym stosunku wartość/K (remis ->
// pierwszy od lewej). Wersja C++ obsługuje wartości mieszczące się w 63 bitach
// (przy przepełnieniu wyrażenie jest pomijane); Python działa na dowolnie dużych.
#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef unsigned __int128 U;

ull potega(ull a, ull e, ull m) {
    ull w = 1;
    a %= m;
    while (e) { if (e & 1) w = (U)w * a % m; a = (U)a * a % m; e >>= 1; }
    return w;
}

bool pierwsza(ull n) {
    if (n < 2) return false;
    static const ull B[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (ull p : B) if (n % p == 0) return n == p;
    ull d = n - 1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; s++; }
    for (ull a : B) {
        ull x = potega(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int i = 0; i < s - 1 && !ok; i++) { x = (U)x * x % n; if (x == n - 1) ok = true; }
        if (!ok) return false;
    }
    return true;
}

// wartość wyrażenia; false przy przepełnieniu
bool wartosc(const vector<ull>& a, int st, int k, bool plus_pierwszy, ull& wynik) {
    ull suma = 0, iloczyn = a[st];
    for (int j = 0; j + 1 < k; j++) {
        bool mnoz = plus_pierwszy ? (j % 2 == 1) : (j % 2 == 0);
        if (mnoz) { if (__builtin_mul_overflow(iloczyn, a[st + j + 1], &iloczyn)) return false; }
        else { if (__builtin_add_overflow(suma, iloczyn, &suma)) return false; iloczyn = a[st + j + 1]; }
    }
    return !__builtin_add_overflow(suma, iloczyn, &wynik);
}

int main() {
    int n;
    cin >> n;
    vector<ull> a(n);
    for (auto& x : a) cin >> x;
    bool jest = false;
    ull bw = 0;
    int bk = 0, bs = 0;
    bool bp = false;
    for (int st = 0; st < n; st++)
        for (int k = 2; k < n && st + k <= n; k++)
            for (int p = 1; p >= 0; p--) {
                ull w;
                if (!wartosc(a, st, k, p, w)) continue;
                // w/k > bw/bk ?
                if (jest && (U)w * bk <= (U)bw * k) continue;
                if (pierwsza(w)) { jest = true; bw = w; bk = k; bs = st; bp = p; }
            }
    if (!jest) { cout << "BRAK\n"; return 0; }
    string s = to_string(a[bs]);
    for (int j = 0; j + 1 < bk; j++) {
        bool mnoz = bp ? (j % 2 == 1) : (j % 2 == 0);
        s += mnoz ? '*' : '+';
        s += to_string(a[bs + j + 1]);
    }
    cout << s << "\n";
    return 0;
}
