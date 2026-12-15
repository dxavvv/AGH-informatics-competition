// Zadanie 58: The OR Game (etap III, 2020/2021)
// Użyteczne elementy: podmaski G. Wynik = min po bitach G z liczby użytecznych
// elementów zawierających dany bit (ich usunięcie psuje ten bit).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; long long g; cin >> n >> g;
    vector<long long> u;
    for (int i = 0; i < n; i++) { long long x; cin >> x; if ((x & ~g) == 0) u.push_back(x); }
    int best = INT_MAX;
    for (int b = 0; b < 40; b++) {
        if (!(g >> b & 1)) continue;
        int c = 0;
        for (long long x : u) if (x >> b & 1) c++;
        best = min(best, c);
    }
    cout << best << "\n";
}
