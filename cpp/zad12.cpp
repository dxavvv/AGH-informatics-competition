// Zadanie 12: Maximal dot product (etap I, 2024/2025)
// dp[i][j] = maks. iloczyn skalarny niepustych równolicznych podciągów a[:i], b[:j].
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n1, n2;
    cin >> n1 >> n2;
    vector<long long> a(n1), b(n2);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    const long long NEG = LLONG_MIN / 4;
    vector<vector<long long>> dp(n1 + 1, vector<long long>(n2 + 1, NEG));
    for (int i = 1; i <= n1; i++)
        for (int j = 1; j <= n2; j++)
            dp[i][j] = max({dp[i - 1][j], dp[i][j - 1],
                            a[i - 1] * b[j - 1] + max(0LL, dp[i - 1][j - 1])});
    cout << dp[n1][n2] << "\n";
    return 0;
}
