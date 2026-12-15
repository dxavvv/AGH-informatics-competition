// Zadanie 21: Labirynt (etap I, 2022/2023)
// Ruchy G/P/D bez powrotów; w każdej kolumnie pionowy odcinek, potem krok w prawo.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> p(n);
    for (auto& s : p) cin >> s;
    const int MINUS = -1e9;
    vector<int> f(n, MINUS);
    f[0] = 0;
    for (int c = 0; c < n; c++) {
        vector<int> g(n, MINUS);
        for (int r = 0; r < n; r++) {
            if (f[r] == MINUS || p[r][c] != '.') continue;
            for (int k : {1, -1})
                for (int r2 = r; r2 >= 0 && r2 < n && p[r2][c] == '.'; r2 += k) {
                    int koszt = f[r] + abs(r2 - r);
                    if (c == n - 1) { if (r2 == n - 1) g[r2] = max(g[r2], koszt); }
                    else if (p[r2][c + 1] == '.') g[r2] = max(g[r2], koszt + 1);
                }
        }
        f = g;
    }
    if (f[n - 1] == MINUS) cout << "BRAK\n";
    else cout << f[n - 1] << "\n";
    return 0;
}
