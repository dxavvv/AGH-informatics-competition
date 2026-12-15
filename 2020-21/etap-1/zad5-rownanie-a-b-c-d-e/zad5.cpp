// Zadanie 28: Równanie A+B+C+D=E z iloczynami liczb pierwszych (etap I, 2020/2021)
// q[i] = p[i]*p[i+D]. Tylko q[0] jest parzyste, a E musi być nieparzyste, więc
// wśród A..D liczba wyrazów q[0] jest nieparzysta: 3 (i jedno q[d]) lub 1 (A=q0).
// Dla A=q0: q[b]+q[c]+q[d] = q[e]-q0 (b<=c<=d), łączenie po c ze słownikiem sum.
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n, d;
    cin >> n >> d;
    const int G = 100000;
    vector<char> sito(G + 1, 1);
    vector<int> p;
    for (int i = 2; i <= G; i++) {
        if (!sito[i]) continue;
        p.push_back(i);
        for (ll j = (ll)i * i; j <= G; j += i) sito[j] = 0;
    }
    vector<ll> q(n);
    for (int i = 0; i < n; i++) q[i] = (ll)p[i] * p[i + d];
    ll q0 = q[0], wynik = 0;
    set<ll> zbior(q.begin(), q.end());
    for (ll x : q) if (zbior.count(3 * q0 + x)) wynik++;
    unordered_map<ll, int> y;
    y.reserve(1 << 22);
    for (int c = n - 1; c >= 1; c--) {
        int od = upper_bound(q.begin(), q.end(), q0 + q[c]) - q.begin();
        int dok = upper_bound(q.begin(), q.end(), 3 * q[c] + q0) - q.begin();
        for (int e = od; e < dok; e++) y[q[e] - q0 - q[c]]++;
        for (int b = 1; b <= c; b++) {
            auto it = y.find(q[b] + q[c]);
            if (it != y.end()) wynik += it->second;
        }
    }
    cout << wynik << "\n";
    return 0;
}
