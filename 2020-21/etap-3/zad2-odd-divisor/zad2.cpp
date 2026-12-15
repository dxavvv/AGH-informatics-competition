// Zadanie 55: Odd Divisor (etap III, 2020/2021)
// S(N) = (ceil(N/2))^2 + S(N/2), bo f(2y) = f(y), a suma nieparzystych 1..N to m^2.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int main() {
    ull n, suma = 0; cin >> n;
    while (n) { ull m = (n + 1) / 2; suma += m * m; n /= 2; }
    cout << suma << "\n";
}
