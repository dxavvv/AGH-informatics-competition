// Zadanie 68: Skoki po czynnikach pierwszych (etap III, 2017/2018)
// Z i skaczemy o k do przodu, gdzie k | T[i] pierwsze i k < T[i]. BFS, czynniki z sita SPF.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; scanf("%d", &n);
    vector<int> t(n);
    int m = 2;
    for (auto &x : t) { scanf("%d", &x); m = max(m, x + 1); }
    vector<int> spf(m);
    iota(spf.begin(), spf.end(), 0);
    for (int i = 2; (long long)i * i < m; i++)
        if (spf[i] == i) for (int j = i * i; j < m; j += i) if (spf[j] == j) spf[j] = i;
    vector<int> dist(n, -1);
    dist[0] = 0;
    queue<int> q; q.push(0);
    while (!q.empty()) {
        int i = q.front(); q.pop();
        if (i == n - 1) break;
        int x = t[i];
        while (x > 1) {
            int p = spf[x];
            while (x % p == 0) x /= p;
            if (p < t[i] && i + p < n && dist[i + p] < 0) { dist[i + p] = dist[i] + 1; q.push(i + p); }
        }
    }
    printf("%d\n", dist[n - 1]);
}
