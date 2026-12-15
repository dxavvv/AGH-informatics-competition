// Zadanie 30: Odcinki (etap I, 2019/2020)
// Układamy oryginały jeden za drugim; cięcie potrzebne w każdym punkcie j*DL
// (j=1..N), który nie jest granicą oryginału: (j*DL) mod AL != 0.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, dl, al;
    cin >> n >> dl >> al;
    int ciecia = 0;
    for (long long j = 1; j <= n; j++)
        if (j * dl % al != 0) ciecia++;
    cout << ciecia << "\n";
    return 0;
}
