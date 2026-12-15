// Zadanie 47: Prostokąty (etap III, 2023/2024)
// Maksymalna powierzchnia (b-a)*h nienakładających się przedziałów (styk dozwolony)
// przy koszcie <= K. DP: prostokąty po końcu b; dp[i][c].
#include <bits/stdc++.h>
using namespace std;

struct R { int a, b, h, w, id; };

int main() {
    int n, k;
    cin >> n >> k;
    vector<R> r(n);
    for (int i = 0; i < n; i++) { cin >> r[i].a >> r[i].b >> r[i].h >> r[i].w; r[i].id = i; }
    stable_sort(r.begin(), r.end(), [](const R& x, const R& y) { return x.b < y.b; });
    int suma_w = 0;
    for (auto& x : r) suma_w += x.w;
    int C = min(k, suma_w);
    vector<vector<int>> dp(n + 1, vector<int>(C + 1, 0));
    vector<int> poprz(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        // p = liczba prostokątów (z pierwszych i-1) o końcu <= a_i
        int p = 0;
        while (p < i - 1 && r[p].b <= r[i - 1].a) p++;
        poprz[i] = p;
        int pole = (r[i - 1].b - r[i - 1].a) * r[i - 1].h, w = r[i - 1].w;
        dp[i] = dp[i - 1];
        for (int c = w; c <= C; c++) dp[i][c] = max(dp[i][c], pole + dp[p][c - w]);
    }
    vector<int> wybrane;
    int i = n, c = C;
    while (i > 0) {
        if (dp[i][c] == dp[i - 1][c]) i--;
        else { wybrane.push_back(r[i - 1].id); c -= r[i - 1].w; i = poprz[i]; }
    }
    sort(wybrane.begin(), wybrane.end());
    cout << wybrane.size() << "\n";
    for (int x : wybrane) cout << x << "\n";
    return 0;
}
