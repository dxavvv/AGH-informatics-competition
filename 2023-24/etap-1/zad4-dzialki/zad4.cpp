// Zadanie 16: Działki (etap I, 2023/2024)
// Maksymalna suma cen bez sąsiadujących działek (DP).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long bierz = 0, pomin = 0;
    for (int i = 0; i < n; i++) {
        long long c;
        cin >> c;
        long long nb = pomin + c;
        pomin = max(bierz, pomin);
        bierz = nb;
    }
    cout << max(bierz, pomin) << "\n";
    return 0;
}
