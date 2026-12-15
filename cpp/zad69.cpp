// Zadanie 69: Podział na liczby pierwsze (etap III, 2017/2018)
// dp po (koniec kawałka, wartość kawałka) -> liczba podziałów; kolejny kawałek ma większą wartość.
// Kawałki: zapisy binarne liczb pierwszych bez zer wiodących, długość <= 32.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;

bool pierwsza(ull n) {
    if (n < 2) return false;
    for (ull d = 2; d * d <= n; d++) if (n % d == 0) return false;  // n < 2^32 -> do 65536 kroków
    return true;
}

int main() {
    string s; cin >> s;
    int n = s.size();
    vector<vector<pair<int, ull>>> kaw(n);
    for (int i = 0; i < n; i++) {
        if (s[i] != '1') continue;
        ull v = 0;
        for (int l = 1; l <= 32 && i + l <= n; l++) {
            v = v * 2 + (s[i + l - 1] - '0');
            if (pierwsza(v)) kaw[i].push_back({l, v});
        }
    }
    vector<map<ull, ll>> dp(n + 1);
    for (auto [l, v] : kaw[0]) dp[l][v] += 1;
    ll wynik = 0;
    for (int e = 1; e <= n; e++) {
        for (auto [v, ile] : dp[e]) {
            if (e == n) { wynik += ile; continue; }
            for (auto [l, w] : kaw[e]) if (w > v) dp[e + l][w] += ile;
        }
    }
    cout << wynik << "\n";
}
