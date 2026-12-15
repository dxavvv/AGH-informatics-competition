// Zadanie 38: Przesuwanka (etap III, 2025/2026)
// BFS po układach osiągalnych w <= K ruchach; wynik: największa pierwsza suma
// czterech środkowych klocków (pola 5,6,9,10), brak -> 0.
#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef array<int, 16> T;

ull kod(const T& t) { ull k = 0; for (int x : t) k = k * 16 + x; return k; }

int main() {
    int k;
    cin >> k;
    T start;
    for (int& x : start) cin >> x;
    set<int> pierwsze = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53};
    auto ocen = [&](const T& t) {
        int s = t[5] + t[6] + t[9] + t[10];
        return pierwsze.count(s) ? s : 0;
    };
    unordered_set<ull> odw = {kod(start)};
    vector<T> warstwa = {start};
    int najlepsza = ocen(start);
    for (int ruch = 0; ruch < k; ruch++) {
        vector<T> nowa;
        for (const T& st : warstwa) {
            int z = find(st.begin(), st.end(), 0) - st.begin();
            int r = z / 4, c = z % 4;
            int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr > 3 || nc < 0 || nc > 3) continue;
                T t = st;
                swap(t[z], t[nr * 4 + nc]);
                if (odw.insert(kod(t)).second) { nowa.push_back(t); najlepsza = max(najlepsza, ocen(t)); }
            }
        }
        warstwa = nowa;
    }
    cout << najlepsza << "\n";
    return 0;
}
