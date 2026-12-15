// Zadanie 62: Kwadrat z największą liczbą punktów (etap III, 2018/2019)
// Sortujemy po x, przesuwamy okno x_j - x_i <= M. Punkt (x,y) pokrywa kwadraty z dolnym
// bokiem w [y-M, y]: dodajemy +1 na przedziale (po kompresji y) w drzewie przedziałowym.
#include <bits/stdc++.h>
using namespace std;

int sz;
vector<int> mx, ad;
void dodaj(int node, int nl, int nr, int l, int r, int v) {
    if (l > nr || r < nl) return;
    if (l <= nl && nr <= r) { mx[node] += v; ad[node] += v; return; }
    int mid = (nl + nr) / 2;
    dodaj(2 * node, nl, mid, l, r, v);
    dodaj(2 * node + 1, mid + 1, nr, l, r, v);
    mx[node] = max(mx[2 * node], mx[2 * node + 1]) + ad[node];
}

int main() {
    int n; long long m; scanf("%d %lld", &n, &m);
    vector<pair<long long, long long>> p(n);
    vector<long long> ys;
    for (auto &q : p) { scanf("%lld %lld", &q.first, &q.second); ys.push_back(q.second); }
    sort(p.begin(), p.end());
    sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
    sz = ys.size();
    mx.assign(4 * sz, 0); ad.assign(4 * sz, 0);
    vector<pair<int, int>> zak(n);
    for (int i = 0; i < n; i++) {
        zak[i].first = lower_bound(ys.begin(), ys.end(), p[i].second - m) - ys.begin();
        zak[i].second = lower_bound(ys.begin(), ys.end(), p[i].second) - ys.begin();
    }
    int wynik = 0, i = 0;
    for (int j = 0; j < n; j++) {
        dodaj(1, 0, sz - 1, zak[j].first, zak[j].second, 1);
        while (p[j].first - p[i].first > m) { dodaj(1, 0, sz - 1, zak[i].first, zak[i].second, -1); i++; }
        wynik = max(wynik, mx[1]);
    }
    printf("%d\n", wynik);
}
