// Zadanie 45: Ogród z lustrami (etap III, 2023/2024)
// Dla każdego lustra (do zabrania) śledzimy promień od wejścia do przodu i od wyjścia
// wstecz; lustro stawiamy w komórce na torze promienia tak, by trafił w stan, z którego
// dochodzi się do wyjścia. Kandydata weryfikujemy pełną symulacją. Pierwszy przebieg
// z przycinaniem, drugi (awaryjny) bez.
#include <bits/stdc++.h>
using namespace std;

int n;
int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};  // 0 góra, 1 prawo, 2 dół, 3 lewo
int uk[4] = {1, 0, 3, 2};   // '/'
int wk[4] = {3, 2, 1, 0};   // '\'
vector<string> g;

int odb(char m, int d) { return m == '/' ? uk[d] : wk[d]; }

// stany wchodzenia w komórki; zwraca pozycję i kierunek po opuszczeniu planszy
array<int, 3> sledz(int r, int c, int d, vector<array<int, 3>>* st) {
    while (r >= 0 && r < n && c >= 0 && c < n) {
        if (st) st->push_back({r, c, d});
        if (g[r][c] != '.') d = odb(g[r][c], d);
        r += dr[d];
        c += dc[d];
    }
    return {r, c, d};
}

bool dziala() { return sledz(0, 0, 2, nullptr) == array<int, 3>{n, n - 1, 2}; }

int main() {
    cin >> n;
    g.resize(n);
    for (auto& s : g) cin >> s;
    vector<pair<int, int>> lustra;
    for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) if (g[r][c] != '.') lustra.push_back({r, c});
    for (int pruning = 1; pruning >= 0; pruning--) {
        for (auto [mr, mc] : lustra) {
            char mch = g[mr][mc];
            g[mr][mc] = '.';
            vector<array<int, 3>> przod, wstecz;
            sledz(0, 0, 2, &przod);
            set<array<int, 3>> dobre;
            if (pruning) {
                sledz(n - 1, n - 1, 0, &wstecz);
                for (auto [r, c, din] : wstecz) {
                    int dout = (g[r][c] != '.') ? odb(g[r][c], din) : din;
                    dobre.insert({r, c, (dout + 2) % 4});
                }
            }
            for (auto [r, c, d] : przod) {
                if (g[r][c] != '.' || (r == mr && c == mc)) continue;
                for (char o : {'/', '\\'}) {
                    if (pruning) {
                        int nd = odb(o, d), nr = r + dr[nd], nc = c + dc[nd];
                        if (!dobre.count({nr, nc, nd}) && !(nr == n && nc == n - 1 && nd == 2)) continue;
                    }
                    g[r][c] = o;
                    bool ok = dziala();
                    g[r][c] = '.';
                    if (ok) {
                        cout << mr << " " << mc << "\n" << r << " " << c << "\n";
                        return 0;
                    }
                }
            }
            g[mr][mc] = mch;
        }
    }
    cout << "BRAK\n";
    return 0;
}
