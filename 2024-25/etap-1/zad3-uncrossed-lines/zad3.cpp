// Zadanie 11: Uncrossed lines (etap I, 2024/2025)
// Najdłuższy wspólny podciąg (LCS), DP O(n1*n2).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n1, n2;
    cin >> n1 >> n2;
    vector<int> a(n1), b(n2);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    vector<vector<int>> dp(n1 + 1, vector<int>(n2 + 1, 0));
    for (int i = 1; i <= n1; i++)
        for (int j = 1; j <= n2; j++)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1
                                              : max(dp[i - 1][j], dp[i][j - 1]);
    cout << dp[n1][n2] << "\n";
    return 0;
}
