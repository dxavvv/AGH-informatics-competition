// Zadanie 42: Skok (etap III, 2024/2025)
// Zadanie o jajkach: f(m,e) = f(m-1,e) + f(m-1,e-1) + 1; szukamy min. m z f(m,N) >= H.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, n;
    cin >> h >> n;
    vector<long long> f(n + 1, 0);
    int m = 0;
    while (f[n] < h) {
        m++;
        for (int e = n; e >= 1; e--) f[e] = f[e] + f[e - 1] + 1;
    }
    cout << m << "\n";
    return 0;
}
