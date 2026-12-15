// Zadanie 01: Fraction (etap I, 2026/2027)
// Szukamy najmniejszego ułamka A/B > L/M o dokładnie P cyfrach przed okresem
// i okresie o długości dokładnie Q.
#include <bits/stdc++.h>
using namespace std;

typedef __int128 LL;  // mianownik może sięgać ok. 10^20

LL pot10(int n) {
    LL w = 1;
    while (n--) w *= 10;
    return w;
}

LL nwd(LL a, LL b) {
    while (b) { LL t = a % b; a = b; b = t; }
    return a;
}

string napis(LL x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) { s += char('0' + (int)(x % 10)); x /= 10; }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    long long L, M;
    int P, Q;
    cin >> L >> M >> P >> Q;

    // Ułamek o preokresie P i okresie Q ma postać N / D.
    LL R = (Q > 0) ? pot10(Q) - 1 : 1;
    LL D = pot10(P) * R;
    LL N = (LL)L * D / M + 1;  // najmniejsze N z N/D > L/M

    for (;; N++) {
        // Preokres dokładnie P <=> N niepodzielne przez 10 (gdy P > 0).
        if (P > 0 && N % 10 == 0) continue;
        if (Q > 0) {
            LL B = R / nwd(N, R);   // mianownik części okresowej po skróceniu
            if (B == 1) continue;   // ułamek skończony, brak okresu
            bool ok = true;         // okres dokładnie Q (nie krótszy)
            for (int d = 1; d < Q && ok; d++)
                if (Q % d == 0 && (pot10(d) - 1) % B == 0) ok = false;
            if (!ok) continue;
        }
        break;
    }
    LL g = nwd(N, D);
    cout << napis(N / g) << " " << napis(D / g) << "\n";
    return 0;
}
