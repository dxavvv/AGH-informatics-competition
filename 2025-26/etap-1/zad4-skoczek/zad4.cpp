// Zadanie 08: Skoczek (etap I, 2025/2026)
// BFS po stanach (pole, energia); skok i->j kosztuje j-i energii.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> c(n);
    for (int& x : c) cin >> x;
    int E = 9 * n + 1;  // energia nie przekroczy sumy napojów
    vector<vector<int>> odl(n, vector<int>(E + 1, -1));
    queue<pair<int, int>> q;
    odl[0][c[0]] = 0;
    q.push({0, c[0]});
    while (!q.empty()) {
        auto [i, e] = q.front();
        q.pop();
        if (i == n - 1) { cout << odl[i][e] << "\n"; return 0; }
        for (int j = i + 1; j < n && j - i <= e; j++) {
            int ne = e - (j - i) + c[j];
            if (odl[j][ne] < 0) { odl[j][ne] = odl[i][e] + 1; q.push({j, ne}); }
        }
    }
    cout << "BRAK\n";
    return 0;
}
