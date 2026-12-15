// Zadanie 35: Wieże (etap I, 2019/2020)
// DSU na wierszach i kolumnach; c = liczba spójnych składowych, wynik M + c - 2
// (M-c bić wewnątrz składowych, potem 2 ruchy na każde z c-1 połączeń).
#include <bits/stdc++.h>
using namespace std;

vector<int> rodzic;

int znajdz(int x) {
    while (rodzic[x] != x) { rodzic[x] = rodzic[rodzic[x]]; x = rodzic[x]; }
    return x;
}

int main() {
    int n;
    long long m;
    scanf("%d %lld", &n, &m);
    rodzic.resize(2 * n);
    iota(rodzic.begin(), rodzic.end(), 0);
    vector<char> uzyty(2 * n, 0);
    for (long long i = 0; i < m; i++) {
        int r, c;
        scanf("%d %d", &r, &c);
        uzyty[r] = uzyty[n + c] = 1;
        int a = znajdz(r), b = znajdz(n + c);
        if (a != b) rodzic[a] = b;
    }
    set<int> korzenie;  // składowe = składowe używanych wierszy/kolumn
    for (int i = 0; i < 2 * n; i++) if (uzyty[i]) korzenie.insert(znajdz(i));
    printf("%lld\n", m + (long long)korzenie.size() - 2);
    return 0;
}
