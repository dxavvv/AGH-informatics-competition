// Zadanie 05: Algebraf (etap I, 2025/2026)
// Litery -> różne cyfry 1-9; przeszukiwanie z nawrotami wszystkich przypisań.
#include <bits/stdc++.h>
using namespace std;

int k;                        // liczba liter (A..k-te)
vector<vector<long long>> w;  // współczynniki równań: suma w[e][l]*cyfra[l] = 0
int cyfra[10], ile = 0;
string rozw;

void dfs(int i, int uzyte) {
    if (ile > 1) return;
    if (i == k) {
        for (auto& r : w) {
            long long s = 0;
            for (int l = 0; l < k; l++) s += r[l] * cyfra[l];
            if (s != 0) return;
        }
        ile++;
        rozw.clear();
        for (int l = 0; l < k; l++) rozw += char('0' + cyfra[l]);
        return;
    }
    for (int d = 1; d <= 9; d++)
        if (!(uzyte >> d & 1)) { cyfra[i] = d; dfs(i + 1, uzyte | 1 << d); }
}

int main() {
    int n;
    cin >> n;
    vector<string> r(n);
    for (auto& s : r) cin >> s;
    for (auto& s : r) for (char c : s) if (isalpha(c)) k = max(k, c - 'A' + 1);
    for (auto& s : r) {
        size_t p = s.find('+'), q = s.find('=');
        string slowa[3] = {s.substr(0, p), s.substr(p + 1, q - p - 1), s.substr(q + 1)};
        vector<long long> t(k, 0);
        for (int z = 0; z < 3; z++) {
            long long mn = 1, znak = (z == 2) ? -1 : 1;
            for (int i = (int)slowa[z].size() - 1; i >= 0; i--, mn *= 10)
                t[slowa[z][i] - 'A'] += znak * mn;
        }
        w.push_back(t);
    }
    dfs(0, 0);
    cout << (ile == 1 ? rozw : "BRAK") << "\n";
    return 0;
}
