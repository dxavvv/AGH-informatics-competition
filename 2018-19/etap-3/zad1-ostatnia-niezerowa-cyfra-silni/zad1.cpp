// Zadanie 59: Ostatnia niezerowa cyfra silni (etap III, 2018/2019)
// n! = 10^b * m; m mod 5 = H(n) * 3^b, H(n) = (-1)^(n/5) (n mod 5)! H(n/5); m parzyste dla n>=2.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n; cin >> n;
    if (n < 2) { cout << 1 << "\n"; return 0; }
    int sil[5] = {1, 1, 2, 6, 24};
    long long h = 1, k = n, b = 0;
    while (k) {
        h = h * sil[k % 5] % 5;
        if ((k / 5) % 2) h = (5 - h) % 5;
        k /= 5;
    }
    k = n;
    while (k) { k /= 5; b += k; }
    long long r = h;
    for (int i = 0; i < b % 4; i++) r = r * 3 % 5;  // 3 ma rząd 4 mod 5
    cout << (r % 2 == 0 ? r : r + 5) << "\n";
}
