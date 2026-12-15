// Zadanie 26: Pary (etap I, 2020/2021)
// Element ma parę, gdy istnieje element o innej wartości w [A-K, A+K].
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    sort(a.begin(), a.end());
    vector<long long> w;          // unikalne wartości
    vector<int> licz;             // krotności
    for (long long x : a) {
        if (w.empty() || w.back() != x) { w.push_back(x); licz.push_back(0); }
        licz.back()++;
    }
    long long wynik = 0;
    for (size_t i = 0; i < w.size(); i++) {
        bool ma = (i > 0 && w[i] - w[i - 1] <= k) || (i + 1 < w.size() && w[i + 1] - w[i] <= k);
        if (ma) wynik += licz[i];
    }
    printf("%lld\n", wynik);
    return 0;
}
