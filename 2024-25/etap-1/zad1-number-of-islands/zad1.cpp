// Zadanie 09: Number of islands (etap I, 2024/2025)
// BFS od lądów na brzegu; liczymy lądy nieosiągalne z brzegu.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;
    vector<string> g(m);
    for (auto& s : g) cin >> s;
    vector<vector<char>> odw(m, vector<char>(n, 0));
    queue<pair<int, int>> q;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if ((i == 0 || i == m - 1 || j == 0 || j == n - 1) && g[i][j] == 'l') {
                odw[i][j] = 1;
                q.push({i, j});
            }
    int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            int a = i + dx[k], b = j + dy[k];
            if (a >= 0 && a < m && b >= 0 && b < n && g[a][b] == 'l' && !odw[a][b]) {
                odw[a][b] = 1;
                q.push({a, b});
            }
        }
    }
    int wynik = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (g[i][j] == 'l' && !odw[i][j]) wynik++;
    cout << wynik << "\n";
    return 0;
}
