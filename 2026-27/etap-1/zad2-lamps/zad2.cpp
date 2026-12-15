// Zadanie 02: Lamps (etap I, 2026/2027)
// Wyłączamy latarnie (maks. dwie kolejne), maksymalizując oszczędność mocy.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    const long long NEG = LLONG_MIN / 4;
    // dp[j] = maks. oszczędność, gdy na końcu jest j kolejnych wyłączonych lamp.
    long long dp[3] = {0, NEG, NEG};
    for (int i = 0; i < n; i++) {
        int uszkodzone;
        cin >> uszkodzone;
        long long moc = 256 - uszkodzone;
        long long nowe[3];
        nowe[0] = max(dp[0], max(dp[1], dp[2]));  // lampa włączona
        nowe[1] = dp[0] + moc;                    // wyłączona po włączonej
        nowe[2] = dp[1] + moc;                    // druga wyłączona z rzędu
        copy(nowe, nowe + 3, dp);
    }
    cout << max(dp[0], max(dp[1], dp[2])) << "\n";
    return 0;
}
