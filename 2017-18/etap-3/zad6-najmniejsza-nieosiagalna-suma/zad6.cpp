// Zadanie 70: Najmniejsza nieosiągalna suma (etap III, 2017/2018)
// Po posortowaniu: jeśli x <= cur, osiągalne są 1..cur+x-1; inaczej cur jest wynikiem.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    vector<long long> s(n);
    for (auto &x : s) cin >> x;
    sort(s.begin(), s.end());
    long long cur = 1;
    for (long long x : s) { if (x > cur) break; cur += x; }
    cout << cur << "\n";
}
