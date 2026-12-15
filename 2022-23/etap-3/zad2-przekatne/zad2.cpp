// Zadanie 50: Przekątne (etap III, 2022/2023)
// A1=A2=1, A_n = (A_{n-2} mod 10) + A_{n-1}; spirala zgodna z zegarem od lewego
// górnego rogu od wyrazu P; wynik: suma pól na przekątnych (środek raz).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, p;
    cin >> n >> p;
    vector<long long> a = {0, 1, 1};
    while ((int)a.size() < p + n * n) a.push_back(a[a.size() - 2] % 10 + a.back());
    vector<vector<long long>> t(n, vector<long long>(n, 0));
    int idx = p, gora = 0, dol = n - 1, lewo = 0, prawo = n - 1;
    while (gora <= dol && lewo <= prawo) {
        for (int c = lewo; c <= prawo; c++) t[gora][c] = a[idx++];
        gora++;
        for (int r = gora; r <= dol; r++) t[r][prawo] = a[idx++];
        prawo--;
        if (gora <= dol) { for (int c = prawo; c >= lewo; c--) t[dol][c] = a[idx++]; dol--; }
        if (lewo <= prawo) { for (int r = dol; r >= gora; r--) t[r][lewo] = a[idx++]; lewo++; }
    }
    long long suma = 0;
    for (int i = 0; i < n; i++) suma += t[i][i] + t[i][n - 1 - i];
    if (n % 2) suma -= t[n / 2][n / 2];
    cout << suma << "\n";
    return 0;
}
