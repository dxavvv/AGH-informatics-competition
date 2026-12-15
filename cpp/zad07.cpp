// Zadanie 07: Podział (etap I, 2025/2026)
// Dzielimy ciąg cyfr na >=2 kawałki będące liczbami pierwszymi o różnych cyfrach.
#include <bits/stdc++.h>
using namespace std;

bool pierwsza(long long n) {
    if (n < 2) return false;
    for (long long i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

int main() {
    string s;
    cin >> s;
    int n = s.size();
    const int INF = 1e9;
    vector<int> dp(n + 1, INF);
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        if (dp[i] == INF || s[i] == '0') continue;
        int widziane = 0;
        long long v = 0;
        for (int j = i; j < n && j < i + 10; j++) {
            int c = s[j] - '0';
            if (widziane >> c & 1) break;  // powtórzona cyfra w kawałku
            widziane |= 1 << c;
            v = v * 10 + c;
            if (i == 0 && j == n - 1) continue;  // min. dwa kawałki
            if (pierwsza(v)) dp[j + 1] = min(dp[j + 1], dp[i] + 1);
        }
    }
    if (dp[n] == INF) cout << "BRAK\n";
    else cout << dp[n] << "\n";
    return 0;
}
