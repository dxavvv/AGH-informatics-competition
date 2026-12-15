// Zadanie 57: Ring (etap III, 2020/2021)
// Dla każdego przesunięcia o i pierwszego kroku p < n budujemy t[(o+i*p) mod n]
// i bierzemy najmniejszy leksykograficznie napis.
#include <bits/stdc++.h>
using namespace std;

bool pierwsza(int p) {
    if (p < 2) return false;
    for (int d = 2; d * d <= p; d++) if (p % d == 0) return false;
    return true;
}

int main() {
    string s; cin >> s;
    int n = s.size();
    string best;
    bool jest = false;
    for (int p = 2; p < n; p++) {
        if (!pierwsza(p)) continue;
        for (int o = 0; o < n; o++) {
            string t(n, ' ');
            for (int i = 0; i < n; i++) t[i] = s[(o + (long long)i * p) % n];
            if (!jest || t < best) { best = t; jest = true; }
        }
    }
    cout << best << "\n";
}
