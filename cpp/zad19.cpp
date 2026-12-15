// Zadanie 19: Liczba wymierna (etap I, 2022/2023)
// "Ładne" rozwinięcie dziesiętne L/M metodą dzielenia pisemnego.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long l, m;
    cin >> l >> m;
    long long r = l % m;
    string wynik = to_string(l / m);
    if (r == 0) { cout << wynik << "\n"; return 0; }
    vector<int> widziane(m, -1);  // reszta -> pozycja
    string cyfry;
    while (r && widziane[r] < 0) {
        widziane[r] = cyfry.size();
        r *= 10;
        cyfry += char('0' + r / m);
        r %= m;
    }
    wynik += ".";
    if (r == 0) wynik += cyfry;
    else wynik += cyfry.substr(0, widziane[r]) + "(" + cyfry.substr(widziane[r]) + ")";
    cout << wynik << "\n";
    return 0;
}
