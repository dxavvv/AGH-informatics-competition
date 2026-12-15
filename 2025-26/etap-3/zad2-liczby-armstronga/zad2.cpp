// Zadanie 37: Liczby Armstronga (etap III, 2025/2026)
// n jest zbliżona do liczby Armstronga, gdy suma S cyfr w potędze k (k = liczba cyfr)
// spełnia S/10 == n/10. Dla każdego multizbioru k cyfr liczymy S i sprawdzamy
// 10 liczb z tej samej dziesiątki co S.
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
ll gran;
int k;
ll pot[10][11];  // pot[cyfra][wykladnik]
vector<ll> znalezione;

ll f(ll n, int k) {
    ll s = 0;
    while (n) { s += pot[n % 10][k]; n /= 10; }
    return s;
}

int dlugosc(ll n) { int d = 0; while (n) { d++; n /= 10; } return d; }

void rek(int cyfra, int pozostalo, ll s) {  // multizbiory: cyfry niemalejące
    if (pozostalo == 0) {
        for (ll n = s / 10 * 10; n < s / 10 * 10 + 10; n++)
            if (n >= 1 && n < gran && dlugosc(n) == k && f(n, k) / 10 == n / 10)
                znalezione.push_back(n);
        return;
    }
    for (int c = cyfra; c <= 9; c++) rek(c, pozostalo - 1, s + pot[c][k]);
}

int main() {
    cin >> gran;
    for (int c = 0; c < 10; c++) {
        pot[c][0] = 1;
        for (int e = 1; e <= 10; e++) pot[c][e] = pot[c][e - 1] * c;
    }
    int maxd = (gran > 1) ? dlugosc(gran - 1) : 0;
    for (k = 1; k <= maxd; k++) rek(0, k, 0);
    sort(znalezione.begin(), znalezione.end());
    znalezione.erase(unique(znalezione.begin(), znalezione.end()), znalezione.end());
    cout << znalezione.size() << "\n";
    return 0;
}
