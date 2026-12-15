// Zadanie 10: Square flips (etap I, 2024/2025)
// Zachłannie od lewej; stan odwróceń w tablicy różnicowej (parzystość).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    vector<int> koniec(n + 1, 0);
    int aktywne = 0, kroki = 0;
    for (int i = 0; i < n; i++) {
        aktywne ^= koniec[i];
        if (((s[i] == 'b') ^ aktywne) == 1) {  // klocek wciąż czarny
            if (i + k > n) { cout << -1 << "\n"; return 0; }
            kroki++;
            aktywne ^= 1;
            koniec[i + k] ^= 1;
        }
    }
    cout << kroki << "\n";
    return 0;
}
