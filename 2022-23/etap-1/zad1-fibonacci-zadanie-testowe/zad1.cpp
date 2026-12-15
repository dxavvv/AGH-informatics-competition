// Zadanie 18: Fibonacci (zadanie testowe, etap I, 2022/2023)
// Czy N (<= 10^20) jest iloczynem dwóch różnych (co do pozycji) wyrazów 1,1,2,3,5,...
#include <bits/stdc++.h>
using namespace std;

typedef unsigned __int128 U;

int main() {
    string s;
    cin >> s;
    U n = 0;
    for (char c : s) n = n * 10 + (c - '0');
    vector<U> f = {1, 1};
    while (f.back() <= n) f.push_back(f[f.size() - 1] + f[f.size() - 2]);
    bool ok = false;
    for (size_t i = 0; i < f.size() && !ok; i++)
        for (size_t j = i + 1; j < f.size() && !ok; j++)
            if (n % f[j] == 0 && n / f[j] == f[i]) ok = true;  // bez przepełnienia iloczynu
    cout << (ok ? "TAK" : "NIE") << "\n";
    return 0;
}
