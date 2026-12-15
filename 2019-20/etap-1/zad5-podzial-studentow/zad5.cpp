// Zadanie 34: Podział studentów (etap I, 2019/2020)
// Podzbiór N/2 elementów o sumie S/2: dp[k] = bitset osiągalnych sum.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    int s = 0;
    for (int& x : w) { cin >> x; s += x; }
    if (n % 2 || s % 2) { cout << "NIE\n"; return 0; }
    int k = n / 2;
    vector<bitset<60001>> dp(k + 1);
    dp[0][0] = 1;
    for (int x : w)
        for (int j = k - 1; j >= 0; j--) dp[j + 1] |= dp[j] << x;
    cout << (dp[k][s / 2] ? "TAK" : "NIE") << "\n";
    return 0;
}
