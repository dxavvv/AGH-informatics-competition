// Zadanie 25: Połowienie elementów (etap I, 2020/2021)
// Zachłannie dzielimy największy element (kopiec maksimum).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);
    priority_queue<long long> kopiec;
    long long suma = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        scanf("%lld", &x);
        kopiec.push(x);
        suma += x;
    }
    while (k-- > 0 && kopiec.top() > 0) {
        long long x = kopiec.top();
        kopiec.pop();
        suma -= x - x / 2;
        kopiec.push(x / 2);
    }
    printf("%lld\n", suma);
    return 0;
}
