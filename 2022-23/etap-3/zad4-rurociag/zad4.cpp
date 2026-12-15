// Zadanie 52: Rurociąg (etap III, 2022/2023)
// Minimalna liczba rur o sumie S: plecak, dp[s] = min liczba rur.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> l(n);
    int suma = 0;
    for (int& x : l) { cin >> x; suma += x; }
    int s;
    cin >> s;
    if (s > suma) { cout << "BRAK\n"; return 0; }
    const int INF = 1e9;
    vector<int> dp(s + 1, INF);
    dp[0] = 0;
    for (int x : l)
        for (int v = s; v >= x; v--) dp[v] = min(dp[v], dp[v - x] + 1);
    if (dp[s] == INF) cout << "BRAK\n";
    else cout << dp[s] << "\n";
    return 0;
}
