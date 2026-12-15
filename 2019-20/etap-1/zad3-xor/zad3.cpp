// Zadanie 32: XOR (etap I, 2019/2020)
// x[i] = S xor a[i]; bity niezależne: dla każdego bitu wybieramy bit S
// minimalizujący liczbę jedynek, z dopasowaniem parzystości przez nieznane elementy.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> znane;
    int nieznane = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        if (x == -1) nieznane++;
        else znane.push_back(x);
    }
    long long suma = 0;
    for (int b = 0; b < 30; b++) {
        long long najlepsza = -1;
        for (int s = 0; s < 2; s++) {
            long long jedynki = 0;
            for (long long v : znane) jedynki += ((v >> b) & 1) ^ s;
            int t = jedynki % 2;
            long long koszt;
            if (nieznane) koszt = jedynki + (s ^ t);
            else if (t == s) koszt = jedynki;
            else continue;
            if (najlepsza < 0 || koszt < najlepsza) najlepsza = koszt;
        }
        if (najlepsza < 0) { cout << -1 << "\n"; return 0; }
        suma += najlepsza << b;
    }
    cout << suma << "\n";
    return 0;
}
