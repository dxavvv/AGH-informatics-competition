// Zadanie 14: Zgodny sąsiad (etap I, 2023/2024)
// Zgodność = ten sam zbiór dzielników pierwszych (maska bitowa; 0 -> kod -1).
#include <bits/stdc++.h>
using namespace std;

int kod(int x) {
    if (x == 0) return -1;
    int m = 0, bit = 0;
    for (int p = 2; p <= 100; p++) {
        bool pier = true;
        for (int d = 2; d * d <= p; d++) if (p % d == 0) pier = false;
        if (!pier) continue;
        if (x % p == 0) m |= 1 << bit;
        bit++;
    }
    return m;
}

int main() {
    int n, a;
    cin >> n >> a;
    vector<int> t((size_t)n * n);
    for (auto& x : t) { x = kod(a); a = (3 * a) % 53; }
    int wynik = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int c = t[i * n + j];
            if ((j > 0 && t[i * n + j - 1] == c) || (j < n - 1 && t[i * n + j + 1] == c) ||
                (i > 0 && t[(i - 1) * n + j] == c) || (i < n - 1 && t[(i + 1) * n + j] == c))
                wynik++;
        }
    cout << wynik << "\n";
    return 0;
}
