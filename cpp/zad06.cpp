// Zadanie 06: Palindrom (etap I, 2025/2026)
// Najdłuższy palindrom (>=5) występujący w tablicy dokładnie dwa razy.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> t(n);
    for (auto& s : t) cin >> s;
    int dr[4] = {0, 1, 1, 1}, dc[4] = {1, 0, 1, -1};
    map<string, int> licznik;
    auto ok = [&](int r, int c) { return r >= 0 && r < n && c >= 0 && c < n; };
    for (int k = 0; k < 4; k++)
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++)
                for (int dl = 1; dl <= 2; dl++) {
                    int r1 = r, c1 = c, r2 = r + dr[k] * (dl - 1), c2 = c + dc[k] * (dl - 1);
                    if (!ok(r2, c2) || t[r1][c1] != t[r2][c2]) continue;
                    string s = (dl == 1) ? string(1, t[r1][c1]) : string() + t[r1][c1] + t[r2][c2];
                    while (true) {
                        if ((int)s.size() >= 5) licznik[s]++;
                        r1 -= dr[k]; c1 -= dc[k]; r2 += dr[k]; c2 += dc[k];
                        if (!ok(r1, c1) || !ok(r2, c2) || t[r1][c1] != t[r2][c2]) break;
                        s = t[r1][c1] + s + t[r2][c2];
                    }
                }
    string best;
    for (auto& [s, x] : licznik)
        if (x == 2 && s.size() > best.size()) best = s;
    cout << best << "\n";
    return 0;
}
