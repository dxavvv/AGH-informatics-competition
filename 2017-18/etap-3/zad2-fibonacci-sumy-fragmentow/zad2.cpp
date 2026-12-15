// Zadanie 66: Fibonacci – sumy fragmentów (etap III, 2017/2018)
// f0=f1=1; szukamy najmniejszej liczby > N niebędącej sumą spójnego fragmentu ciągu.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll n; cin >> n;
    ll limit = 2 * n + 100;
    while (true) {
        vector<ll> f = {1, 1};
        while (f.back() <= limit) f.push_back(f[f.size() - 1] + f[f.size() - 2]);
        vector<char> ok(limit + 1, 0);
        for (size_t i = 0; i < f.size(); i++) {
            ll s = 0;
            for (size_t j = i; j < f.size(); j++) { s += f[j]; if (s > limit) break; ok[s] = 1; }
        }
        for (ll x = n + 1; x <= limit; x++) if (!ok[x]) { cout << x << "\n"; return 0; }
        limit *= 2;
    }
}
