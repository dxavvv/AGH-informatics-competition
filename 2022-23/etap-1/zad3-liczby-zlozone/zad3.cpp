// Zadanie 20: Liczby złożone (etap I, 2022/2023)
// Liczby binarne z A zerami i B jedynkami (najstarszy bit = 1), liczymy złożone.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    int dl = a + b;
    int maks = 1 << dl;
    vector<char> pierwsza(maks, 1);
    pierwsza[0] = pierwsza[1] = 0;
    for (long long i = 2; i * i < maks; i++)
        if (pierwsza[i]) for (long long j = i * i; j < maks; j += i) pierwsza[j] = 0;
    int wynik = 0;
    for (int x = 1 << (dl - 1); x < maks; x++)  // najstarszy bit = 1
        if (__builtin_popcount(x) == b && x > 1 && !pierwsza[x]) wynik++;
    cout << wynik << "\n";
    return 0;
}
