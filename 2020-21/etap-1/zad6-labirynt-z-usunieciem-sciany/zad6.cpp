// Zadanie 29: Labirynt z usunięciem ściany (etap I, 2020/2021)
// Liczymy ściany sąsiadujące zarówno z regionem startu (S), jak i regionem celu (T).
#include <bits/stdc++.h>
using namespace std;

int R, C;
vector<string> g;

vector<vector<char>> region(int r0, int c0) {
    vector<vector<char>> odw(R, vector<char>(C, 0));
    queue<pair<int, int>> q;
    odw[r0][c0] = 1;
    q.push({r0, c0});
    int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            int a = r + dx[k], b = c + dy[k];
            if (a >= 0 && a < R && b >= 0 && b < C && g[a][b] == '.' && !odw[a][b]) {
                odw[a][b] = 1;
                q.push({a, b});
            }
        }
    }
    return odw;
}

int main() {
    cin >> R >> C;
    g.resize(R);
    for (auto& s : g) cin >> s;
    auto S = region(0, 0), T = region(R - 1, C - 1);
    int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
    int wynik = 0;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (g[r][c] != '#') continue;
            bool s = false, t = false;
            for (int k = 0; k < 4; k++) {
                int a = r + dx[k], b = c + dy[k];
                if (a < 0 || a >= R || b < 0 || b >= C) continue;
                s |= S[a][b];
                t |= T[a][b];
            }
            if (s && t) wynik++;
        }
    cout << wynik << "\n";
    return 0;
}
