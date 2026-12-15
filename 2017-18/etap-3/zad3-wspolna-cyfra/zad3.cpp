// Zadanie 67: Wspólna cyfra (etap III, 2017/2018)
// Dla każdej cyfry d: najdłuższa seria kolejnych liczb zawierających d; wynik = max.
// Wejście: N, potem N liczb.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    int cur[10] = {0}, best = 0;
    for (int i = 0; i < n; i++) {
        string x; cin >> x;
        bool ma[10] = {false};
        for (char c : x) ma[c - '0'] = true;
        for (int d = 0; d < 10; d++) {
            cur[d] = ma[d] ? cur[d] + 1 : 0;
            best = max(best, cur[d]);
        }
    }
    cout << best << "\n";
}
